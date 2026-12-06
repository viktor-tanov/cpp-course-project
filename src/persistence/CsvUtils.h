#pragma once
#include <string>
#include <vector>

namespace csv {

const char SEPARATOR = ';';

std::vector<std::string> split(const std::string& line);
std::string join(const std::vector<std::string>& fields);
bool isSafeField(const std::string& text);

}
