#pragma once
#include <exception>
#include <iostream>
#include <string>

namespace test {

inline int passed = 0;
inline int failed = 0;

inline void check(bool condition, const std::string& what, const char* file, int line) {
    if (condition) {
        ++passed;
        return;
    }
    ++failed;
    std::cout << "FAIL " << file << ":" << line << "  " << what << "\n";
}

template <typename Code>
void checkThrows(Code code, const std::string& what, const char* file, int line) {
    try {
        code();
    } catch (const std::exception&) {
        check(true, what, file, line);
        return;
    }
    check(false, what + "  (expected an exception)", file, line);
}

}

#define CHECK(expr) test::check((expr), #expr, __FILE__, __LINE__)
#define CHECK_THROWS(code) test::checkThrows([&] { code; }, #code, __FILE__, __LINE__)
