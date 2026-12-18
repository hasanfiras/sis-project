
#include <iostream>
#include <string>
#include "validation.hpp"

int passed = 0;
int failed = 0;

void check(bool condition, const std::string& name) {
    if (condition) {
        std::cout << "PASS: " << name << '\n';
        ++passed;
    } else {
        std::cerr << "FAIL: " << name << '\n';
        ++failed;
    }
}

int main() {
    using namespace validation;

    // Student number tests
    check(validStudentNumber("20260001"),
          "Valid student number");

    check(!validStudentNumber("ABC123"),
          "Reject non-numeric student number");

    check(!validStudentNumber(""),
          "Reject empty student number");

    check(!validStudentNumber(std::string(21, '1')),
          "Reject long student number");

    // Name tests
    check(validName("Hasan"),
          "Valid student name");

    check(!validName(""),
          "Reject empty name");

    check(!validName("   "),
          "Reject whitespace-only name");

    // Email tests
    check(validEmail("student@example.com"),
          "Valid email address");

    check(!validEmail("studentexample.com"),
          "Reject email without @");

    check(!validEmail("student@"),
          "Reject incomplete email");

    // Department tests
    check(validDepartment("Computer Engineering"),
          "Valid department");

    check(!validDepartment(""),
          "Reject empty department");

    std::cout << "\n=== Unit Test Results ===\n";
    std::cout << "Passed: " << passed << '\n';
    std::cout << "Failed: " << failed << '\n';
    std::cout << "Total: " << passed + failed << '\n';

    return failed == 0 ? 0 : 1;
}

