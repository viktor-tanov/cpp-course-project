#include "persistence/CsvUtils.h"

#include <stdexcept>

namespace csv {

std::vector<std::string> split(const std::string& line) {
    std::vector<std::string> fields;
    std::string current;
    for (char c : line) {
        if (c == SEPARATOR) {
            fields.push_back(current);
            current.clear();
        } else {
            current += c;
        }
    }
    fields.push_back(current);
    return fields;
}

std::string join(const std::vector<std::string>& fields) {
    std::string line;
    for (std::size_t i = 0; i < fields.size(); ++i) {
        if (!isSafeField(fields[i])) {
            throw std::invalid_argument("Text must not contain ';' or line breaks: " + fields[i]);
        }
        if (i > 0) {
            line += SEPARATOR;
        }
        line += fields[i];
    }
    return line;
}

bool isSafeField(const std::string& text) {
    return text.find_first_of(";\r\n") == std::string::npos;
}

}
