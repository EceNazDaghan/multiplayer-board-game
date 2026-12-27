#pragma once
#include <iosfwd>
#include <string>
namespace InputUtils {
    std::string trim(const std::string& text);
    bool validName(const std::string& name);
    bool parseInteger(const std::string& text, int low, int high, int& value);
    // false means EOF; malformed lines are consumed and retried.
    bool readInteger(std::istream& in, std::ostream& out, const std::string& prompt,
                     int low, int high, int& value);
}
