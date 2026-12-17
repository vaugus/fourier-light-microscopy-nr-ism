#ifndef VALIDATION_HPP
#define VALIDATION_HPP

#include <algorithm>
#include <cctype>
#include <stdexcept>
#include <string>
#include <filesystem>

namespace validation {
    inline void validateStringArgument(const std::string& value, const std::string& argument_name) {
        const bool isEmptyOrWhitespace = std::all_of(value.begin(), value.end(), [](unsigned char c) { return std::isspace(c); });
        if (isEmptyOrWhitespace) {
            throw std::invalid_argument(argument_name + " must not be empty.");
        }
    }

    inline void validateInputPath(const std::string& inputPath) {
        // Check if the input path is a directory or a file
        std::filesystem::path path(inputPath);
        if (std::filesystem::exists(path)) {
            if (!std::filesystem::is_regular_file(path) || std::filesystem::is_directory(path)) {
                throw std::invalid_argument("Output path must be a valid file.");
            }
        }
    }

    inline void validateOutputPath(const std::string& outputPath) {
        // Check if the output path is a directory or a file
        std::filesystem::path path(outputPath);
        if (std::filesystem::exists(path)) {
            if (std::filesystem::is_regular_file(path)) {
                throw std::invalid_argument("Output path must be a valid directory, not a file.");
            }

            if (!std::filesystem::is_directory(path)) {
                throw std::invalid_argument("Output path must be a valid directory.");
            }
        }
    }

    inline void validateInput(const std::string& value) {
        validateStringArgument(value, "Dataset Path");
        validateInputPath(value);
    }

    inline void validateOutput(const std::string& value) {
        validateStringArgument(value, "Output Path");
        validateOutputPath(value);
    }
}

#endif