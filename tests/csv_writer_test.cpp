#include <fstream>
#include <memory>
#include <sstream>
#include <chrono>
#include <gtest/gtest.h>
#include "ftiqa/csv.hpp"

class CSVWriterTest : public ::testing::Test {
protected:
    std::unique_ptr<CSVWriter> writer = std::make_unique<CSVWriter>();
    std::filesystem::path testRoot;

    void SetUp() override {
        testRoot = std::filesystem::temp_directory_path() /
            ("csv_writer_test_" + std::to_string(
                std::chrono::steady_clock::now().time_since_epoch().count()));
        std::filesystem::create_directories(testRoot);
    }

    void TearDown() override {
        std::error_code errorCode;
        std::filesystem::remove_all(testRoot, errorCode);
    }
};

TEST_F(CSVWriterTest, CreatesNestedParentAndCSVFile) {
    // Tests that missing nested parent directories are created and the CSV
    // writer can create its output file inside them.
    // Arrange: choose a path beneath directories that do not exist yet.
    const auto csvPath = testRoot / "one" / "two" / "data.csv";
    EXPECT_FALSE(std::filesystem::exists(csvPath.parent_path()));

    // Act: create the parent directories, then write one dataset row.
    EXPECT_NO_THROW(writer->createParentDirectory(csvPath.string()));
    writer->setFilename(csvPath.string());
    writer->setLineCount(0);
    writer->writeFFTDescriptorDataset({{1.25, 2.5}});

    // Assert: both the nested directory and CSV file now exist.
    EXPECT_TRUE(std::filesystem::is_directory(csvPath.parent_path()));
    EXPECT_TRUE(std::filesystem::is_regular_file(csvPath));
}

TEST_F(CSVWriterTest, ExistingParentDirectoryIsSuccess) {
    // Tests that an existing parent directory is treated as success.
    // Arrange: create the directory that will contain the CSV.
    const auto parent = testRoot / "existing";
    std::filesystem::create_directories(parent);

    // Act: ask the helper to prepare a CSV path under that directory.
    // Assert: the helper reports success.
    EXPECT_NO_THROW(writer->createParentDirectory((parent / "data.csv").string()));
}

TEST_F(CSVWriterTest, CreatesWritesAndRenamesTemporaryCSV) {
    const auto csvPath = testRoot / "atomic.csv";
    writer->setDelimiter(",");
    writer->setLineCount(0);

    EXPECT_NO_THROW(writer->createTemporaryCSV(csvPath.string()));
    EXPECT_TRUE(std::filesystem::is_regular_file(csvPath.string() + ".tmp"));
    writer->writeFFTDescriptorDataset({{1.0, 2.0}});
    EXPECT_NO_THROW(writer->renameTemporaryDescriptor(csvPath.string()));

    EXPECT_TRUE(std::filesystem::is_regular_file(csvPath));
    EXPECT_FALSE(std::filesystem::exists(csvPath.string() + ".tmp"));
}

TEST_F(CSVWriterTest, RemovesTemporaryCSV) {
    const auto csvPath = testRoot / "cleanup.csv";
    writer->createTemporaryCSV(csvPath.string());

    EXPECT_NO_THROW(writer->removeTemporaryDescriptor(csvPath.string()));
    EXPECT_FALSE(std::filesystem::exists(csvPath.string() + ".tmp"));
}

TEST_F(CSVWriterTest, ParentPathThatIsAFileReportsClearError) {
    // Tests that directory creation fails clearly when the intended parent
    // path is occupied by a regular file.
    // Arrange: create a file where a directory is needed and capture stderr.
    const auto parentFile = testRoot / "not_a_directory";
    std::ofstream(parentFile) << "file";
    const auto csvPath = parentFile / "data.csv";

    // Act: request a parent directory for a path beneath that file.
    testing::internal::CaptureStderr();
    try {
        writer->createParentDirectory(csvPath.string());
        FAIL() << "Expected directory creation to fail";
    } catch (const std::runtime_error& error) {
        EXPECT_NE(std::string(error.what()).find("parent"), std::string::npos);
    }
    const std::string stderrOutput = testing::internal::GetCapturedStderr();

    // Assert: the exception and stderr both identify the parent-path failure.
    EXPECT_NE(stderrOutput.find("parent"), std::string::npos);
}

TEST_F(CSVWriterTest, CannotOpenCSVReportsClearError) {
    // Tests that a CSV open failure is reported to both the caller and stderr.
    // Arrange: set the output beneath a regular file, where it cannot open.
    const auto parentFile = testRoot / "not_a_directory";
    std::ofstream(parentFile) << "file";
    writer->setFilename((parentFile / "data.csv").string());
    writer->setLineCount(0);

    // Act: attempt to write and capture the resulting error message.
    testing::internal::CaptureStderr();
    try {
        writer->writeFFTDescriptorDataset({{1.0}});
        FAIL() << "Expected CSV open to fail";
    } catch (const std::runtime_error& error) {
        EXPECT_NE(std::string(error.what()).find("open"), std::string::npos);
    }

    // Assert: both error channels mention that opening the CSV failed.
    const std::string stderrOutput = testing::internal::GetCapturedStderr();
    EXPECT_NE(stderrOutput.find("open"), std::string::npos);
}

TEST_F(CSVWriterTest, UnwritableDirectoryReportsFailureWhenPermissionsAreEnforced) {
    // Tests that filesystem write permissions are respected when the test
    // process is subject to them. Privileged processes may skip this case.
    // Arrange: remove owner write permission and configure the output path.
    const auto protectedDir = testRoot / "read_only";
    std::filesystem::create_directories(protectedDir);
    std::filesystem::permissions(protectedDir,
        std::filesystem::perms::owner_write,
        std::filesystem::perm_options::remove);
    writer->setFilename((protectedDir / "data.csv").string());
    writer->setLineCount(0);

    // Act: attempt the write, record whether it failed, and restore permissions.
    testing::internal::CaptureStderr();
    bool failed = false;
    try {
        writer->writeFFTDescriptorDataset({{1.0}});
    } catch (const std::runtime_error& error) {
        failed = true;
        EXPECT_NE(std::string(error.what()).find("open"), std::string::npos);
    }
    const std::string stderrOutput = testing::internal::GetCapturedStderr();
    std::filesystem::permissions(protectedDir,
        std::filesystem::perms::owner_write,
        std::filesystem::perm_options::add);

    if (!failed) {
        GTEST_SKIP() << "The test process can write to a read-only directory";
    }

    // Assert: the open failure is reported to the caller and stderr.
    EXPECT_NE(stderrOutput.find("open"), std::string::npos);
}

TEST_F(CSVWriterTest, WritesExpectedCSVContents) {
    // Tests that a successful dataset write produces the expected header and rows.
    // Arrange: configure a valid output path, line count, delimiter, and data.
    const auto csvPath = testRoot / "results.csv";
    writer->setFilename(csvPath.string());
    writer->setLineCount(0);
    writer->setDelimiter(",");

    // Act: write the dataset and read the complete output file.
    writer->writeFFTDescriptorDataset({{1.5, 2.25}, {3.0, 4.5}});

    std::ifstream input(csvPath);
    ASSERT_TRUE(input.is_open());
    std::stringstream contents;
    contents << input.rdbuf();

    // Assert: the header and both data rows match the expected CSV text.
    EXPECT_EQ(contents.str(), "0,1\n1.5,2.25\n3,4.5\n");
}
