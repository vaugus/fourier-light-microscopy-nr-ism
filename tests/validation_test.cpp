#include <cstdio>
#include <iostream>
#include <fstream>
#include <gtest/gtest.h>
#include "ftiqa/validation.hpp"

using namespace validation;

// Test fixture for Validation tests
class ValidationTest : public ::testing::Test {
protected:
    const std::string inputFile = "/tmp/data.txt";
    void SetUp() override {
        std::ofstream output(inputFile);
    }

    void TearDown() override {
        std::remove(inputFile.c_str());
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

TEST_F(ValidationTest, ValidateOutputPathAcceptsValidDirectory) {
    EXPECT_NO_THROW(validateOutputPath("/tmp"));
}

TEST_F(ValidationTest, ValidateOutputPathThrowsExceptionOnGivenFile) {
    EXPECT_THROW(
        validateOutputPath(inputFile),
        std::invalid_argument
    );
}
