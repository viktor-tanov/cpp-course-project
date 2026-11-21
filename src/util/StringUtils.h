#pragma once
#include <string>

namespace util {
    std::string trim(const std::string& text);
    std::string toLower(std::string text);
    bool isDigits(const std::string& text);
}