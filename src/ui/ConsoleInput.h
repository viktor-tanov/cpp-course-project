#pragma once
#include <functional>
#include <istream>
#include <ostream>
#include <stdexcept>
#include <string>

#include "model/Date.h"

class InputClosed : public std::runtime_error {
public:
    InputClosed();
    explicit InputClosed(const std::string& message);
};

class ConsoleInput {
public:
    ConsoleInput();
    ConsoleInput(std::istream& in, std::ostream& out);

    std::string readText(const std::string& prompt);
    std::string readOptionalText(const std::string& prompt);
    std::string readMatching(const std::string& prompt, const std::function<bool(const std::string&)>& isValid,
                             const std::string& errorMessage);
    int readInt(const std::string& prompt, int min, int max);
    double readPrice(const std::string& prompt);
    Date readDate(const std::string& prompt);

    static bool isPriceText(const std::string& text);

private:
    std::string readLine(const std::string& prompt);

    std::istream& m_in;
    std::ostream& m_out;
};
