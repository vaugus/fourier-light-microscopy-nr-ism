#include <cstdio>
#include <iostream>
#include <fstream>
#include <chrono>
#include <filesystem>
#include <gtest/gtest.h>
#include "ftiqa/validation.hpp"
#include "ftiqa/sample_function.hpp"

using namespace validation;

// Test fixture for Validation tests
class ValidationTest : public ::testing::Test {
protected:
    std::filesystem::path testRoot;
    std::string inputFile;
    void SetUp() override {
        testRoot = std::filesystem::temp_directory_path() /
            ("validation_test_" + std::to_string(
                std::chrono::steady_clock::now().time_since_epoch().count()));
        std::filesystem::create_directories(testRoot);
        inputFile = (testRoot / "data.txt").string();
        std::ofstream output(inputFile);
    }

    void TearDown() override {
        std::error_code errorCode;
        std::filesystem::remove_all(testRoot, errorCode);
    }
};

TEST_F(ValidationTest, ValidateStringArgumentAcceptsValidString) {
    EXPECT_NO_THROW(validateStringArgument(inputFile, "Dataset path"));
}

TEST_F(ValidationTest, ValidateStringArgumentThrowsExceptionOnEmptyString) {
    EXPECT_THROW(
        validateStringArgument("", "Dataset path"),
        std::invalid_argument
    );
}

TEST_F(ValidationTest, ValidateInputPathAcceptsValidFile) {
    EXPECT_NO_THROW(validateInputPath(inputFile));
}

TEST_F(ValidationTest, ValidateInputPathThrowsExceptionOnInvalidInputFile) {
    EXPECT_THROW(
        validateInputPath("/tmp"),
        std::invalid_argument
    );
}

TEST_F(ValidationTest, ValidateInputPathRejectsMissingFile) {
    EXPECT_THROW(validateInputPath((testRoot / "missing.txt").string()), std::invalid_argument);
}

TEST_F(ValidationTest, ValidateOutputFilenameRejectsPaths) {
    EXPECT_THROW(validateOutputFilename("../escaped.csv"), std::invalid_argument);
    EXPECT_THROW(validateOutputFilename("/tmp/escaped.csv"), std::invalid_argument);
    EXPECT_THROW(validateOutputFilename("."), std::invalid_argument);
    EXPECT_NO_THROW(validateOutputFilename("results.csv"));
}

TEST_F(ValidationTest, SampleFunctionDefaultsOutputNameFromDatasetStem) {
    Configuration::instance().setDefaultValues();
    SampleFunction function("images/list.txt", "output");
    EXPECT_EQ(function.getOutputFilename(), "list.csv");
}

TEST_F(ValidationTest, ValidateOutputPathAcceptsValidDirectory) {
    EXPECT_NO_THROW(validateOutputPath("/tmp"));
}

TEST_F(ValidationTest, ValidateOutputPathThrowsExceptionOnGivenFile) {
    EXPECT_THROW(
        validateOutputPath(inputFile),
        std::invalid_argument
    );
}
