#include <cstdio>
#include <iostream>
#include <fstream>
#include <gtest/gtest.h>
#include "ftiqa/csv.hpp"

// Test fixture for CSVWriter tests
class CSVWriterTest : public ::testing::Test {
protected:
    std::unique_ptr<CSVWriter> writer = std::make_unique<CSVWriter>();

    std::string outputPath = "/tmp/test_output_dir/";
    void SetUp() override {
    }

    void TearDown() override {
        std::filesystem::remove_all(std::filesystem::path(outputPath).parent_path());
    }
};

TEST_F(CSVWriterTest, CreateParentDirectoryCreatesDirectoryWhenNotExists) {
    // Call the method to create the parent directory
    bool created = writer->createParentDirectory(outputPath);

    // Verify that the parent directory was created
    EXPECT_TRUE(created);
    EXPECT_TRUE(std::filesystem::exists(std::filesystem::path(outputPath).parent_path()));
}
