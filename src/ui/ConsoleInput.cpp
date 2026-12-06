#include "ui/ConsoleInput.h"

#include <iostream>

#include "persistence/CsvUtils.h"
#include "util/StringUtils.h"

InputClosed::InputClosed() : InputClosed("Input was closed") {}

InputClosed::InputClosed(const std::string& message) : std::runtime_error(message) {}

ConsoleInput::ConsoleInput() : m_in(std::cin), m_out(std::cout) {}

ConsoleInput::ConsoleInput(std::istream& in, std::ostream& out) : m_in(in), m_out(out) {}

std::string ConsoleInput::readLine(const std::string& prompt) {
    m_out << prompt;
    m_out.flush();
    std::string line;
    if (!std::getline(m_in, line)) {
        throw InputClosed();
    }
    return util::trim(line);
}

std::string ConsoleInput::readOptionalText(const std::string& prompt) {
    while (true) {
        std::string text = readLine(prompt);
        if (csv::isSafeField(text)) {
            return text;
        }
        m_out << "The character ';' is not allowed. Please try again.\n";
    }
}

std::string ConsoleInput::readText(const std::string& prompt) {
    while (true) {
        std::string text = readOptionalText(prompt);
        if (!text.empty()) {
            return text;
        }
        m_out << "This field is required. Please try again.\n";
    }
}

std::string ConsoleInput::readMatching(const std::string& prompt,
                                       const std::function<bool(const std::string&)>& isValid,
                                       const std::string& errorMessage) {
    while (true) {
        std::string text = readLine(prompt);
        if (isValid(text)) {
            return text;
        }
        m_out << errorMessage << " Please try again.\n";
    }
}

int ConsoleInput::readInt(const std::string& prompt, int min, int max) {
    while (true) {
        std::string text = readLine(prompt);
        if (util::isDigits(text) && text.size() <= 9) {
            int value = util::parseInt(text);
            if (value >= min && value <= max) {
                return value;
            }
        }
        m_out << "Please enter a whole number from " << min << " to " << max << ".\n";
    }
}

double ConsoleInput::readPrice(const std::string& prompt) {
    while (true) {
        std::string text = readLine(prompt);
        if (isPriceText(text)) {
            double value = util::parseDouble(text);
            if (value > 0) {
                return value;
            }
        }
        m_out << "Please enter a positive price like 45 or 45.50.\n";
    }
}

Date ConsoleInput::readDate(const std::string& prompt) {
    while (true) {
        std::string text = readLine(prompt);
        try {
            return Date::parse(text);
        } catch (const std::invalid_argument&) {
            m_out << "Please enter a real date in the format YYYY-MM-DD.\n";
        }
    }
}

bool ConsoleInput::isPriceText(const std::string& text) {
    std::size_t dot = text.find('.');
    if (dot == std::string::npos) {
        return util::isDigits(text) && text.size() <= 7;
    }
    std::string whole = text.substr(0, dot);
    std::string cents = text.substr(dot + 1);
    return util::isDigits(whole) && whole.size() <= 7 && util::isDigits(cents) && cents.size() <= 2;
}
