#include "util/StringUtils.h"
#include<cctype>

namespace util {
    std::string trim(const std::string& text) {
        const std::string whitespace = " \t\r\n";
        std::size_t first = text.find_first_not_of(whitespace);
        if(first == std::string::npos) {return "";}

        std::size_t last = text.find_last_not_of(whitespace);
        return text.substr(first, last - first + 1);
    }

    std::string toLower(std::string text) {
        for(char& c : text) {
            c = std::tolower(static_cast<unsigned char>(c));
        }
        return text;
    }

    bool isDigits(const std::string& text) {
        if(text.empty()) {return false;}
        for(char c : text) {
            if(!std::isdigit(static_cast<unsigned char>(c))) {return false;}
        }
        return true;
    }
}