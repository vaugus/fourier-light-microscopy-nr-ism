#include <gtest/gtest.h>
#include "ftiqa/validation.hpp"

using namespace validation;

// Test fixture for Validation tests
class ValidationTest : public ::testing::Test { };

TEST_F(ValidationTest, AcceptsValidString) {
    EXPECT_NO_THROW(
        validateStringArgument("data/dataset.txt", "Dataset path")
    );
}

TEST_F(ValidationTest, ExplodesOnEmptyString) {
    EXPECT_THROW(
        validateStringArgument("", "Dataset path"),
        std::invalid_argument
    );
}
