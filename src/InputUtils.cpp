#include "InputUtils.h"
#include <cctype>
#include <iostream>
#include <sstream>

std::string InputUtils::trim(const std::string& text) {
    const auto first = text.find_first_not_of(" \t\r\n");
    if (first == std::string::npos) return "";
    return text.substr(first, text.find_last_not_of(" \t\r\n") - first + 1);
}
bool InputUtils::validName(const std::string& name) {
    if (name.empty() || name.size() > 80) return false;
    for (unsigned char ch : name) if (std::iscntrl(ch)) return false;
    return true; // UTF-8 bytes are accepted; the limit is 80 bytes, not glyphs.
}
bool InputUtils::parseInteger(const std::string& text, int low, int high, int& value) {
    std::istringstream input(text);
    int candidate;
    if (!(input >> candidate)) return false;
    input >> std::ws;
    if (!input.eof() || candidate < low || candidate > high) return false;
    value = candidate;
    return true;
}
bool InputUtils::readInteger(std::istream& in, std::ostream& out,
                             const std::string& prompt, int low, int high, int& value) {
    std::string line;
    while (out << prompt, std::getline(in, line)) {
        if (parseInteger(line, low, high, value)) return true;
        out << "Invalid input. Enter an integer from " << low << " to " << high << ".\n";
    }
    return false;
}
