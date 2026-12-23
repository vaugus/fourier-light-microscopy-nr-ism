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
        std::filesystem::path path(inputPath);
        if (!std::filesystem::exists(path) || !std::filesystem::is_regular_file(path)) {
            throw std::invalid_argument("Input path must be an existing regular file.");
        }
    }

    inline void validateOutputPath(const std::string& outputPath) {
        // Check if the output path is a directory or a file
        std::filesystem::path path(outputPath);
        if (std::filesystem::exists(path)) {
            if (std::filesystem::is_regular_file(path)) {
                throw std::invalid_argument("Output path must be a directory, not a file.");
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

    inline void validateOutputFilename(const std::string& filename) {
        const std::filesystem::path path(filename);
        if (path.filename() != path || filename == "." || filename == "..") {
            throw std::invalid_argument("Output filename must be a filename without directory components.");
        }
    }
}

#endif
