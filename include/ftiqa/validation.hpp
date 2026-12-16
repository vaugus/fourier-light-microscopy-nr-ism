#ifndef VALIDATION_HPP
#define VALIDATION_HPP

#include <algorithm>
#include <cctype>
#include <stdexcept>
#include <string>

namespace validation {
    inline void validateStringArgument(const std::string& value, const std::string& argument_name) {

        const bool isEmptyOrWhitespace = std::all_of(value.begin(), value.end(), [](unsigned char c) { return std::isspace(c); });
        if (isEmptyOrWhitespace) {
            throw std::invalid_argument(argument_name + " must not be empty.");
        }
    }
}

#endif