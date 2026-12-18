
#ifndef VALIDATION_HPP
#define VALIDATION_HPP

#include <string>
#include <regex>
#include <algorithm>
#include <cctype>

namespace validation {

inline bool validText(const std::string& value,
                      std::size_t maxLength) {
    return !value.empty() &&
           value.size() <= maxLength &&
           std::any_of(value.begin(), value.end(),
               [](unsigned char c) {
                   return !std::isspace(c);
               });
}

inline bool validStudentNumber(const std::string& number) {
    return !number.empty() &&
           number.size() <= 20 &&
           std::all_of(number.begin(), number.end(),
               [](unsigned char c) {
                   return std::isdigit(c);
               });
}

inline bool validName(const std::string& name) {
    return validText(name, 50);
}

inline bool validEmail(const std::string& email) {
    static const std::regex pattern(
        R"(^[A-Za-z0-9._%+-]+@[A-Za-z0-9.-]+\.[A-Za-z]{2,}$)"
    );

    return email.size() <= 100 &&
           std::regex_match(email, pattern);
}

inline bool validDepartment(const std::string& department) {
    return validText(department, 100);
}

}

#endif
