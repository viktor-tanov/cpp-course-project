#include "util/StringUtils.h"
#include<cctype>
#include<stdexcept>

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
            c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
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

    int parseInt(const std::string& text) {
        if (!isDigits(text) || text.size() > 9) {
            throw std::invalid_argument("'" + text + "' is not a valid whole number");
        }
        return std::stoi(text);
    }

    double parseDouble(const std::string& text) {
        std::size_t used = 0;
        double value = 0.0;
        try {
            value = std::stod(text, &used);
        } catch (const std::exception&) {
            used = 0;
        }
        if (used == 0 || used != text.size()) {
            throw std::invalid_argument("'" + text + "' is not a valid number");
        }
        return value;
    }
}
