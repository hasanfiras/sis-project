
#include <iostream>
#include <cstdlib>
#include <string>
#include <pqxx/pqxx>
#include "validation.hpp"
#include "logger.hpp"

// Add Student
void addStudent(pqxx::connection& db) {
    std::string number, firstName, lastName, email, department;

    std::cout << "Student Number: ";
    if (!std::getline(std::cin, number)) return;

    std::cout << "First Name: ";
    if (!std::getline(std::cin, firstName)) return;

    std::cout << "Last Name: ";
    if (!std::getline(std::cin, lastName)) return;

    std::cout << "Email: ";
    if (!std::getline(std::cin, email)) return;

    std::cout << "Department: ";
    if (!std::getline(std::cin, department)) return;

    if (!validation::validStudentNumber(number)) {
        std::cerr << "Invalid student number!\n";
        logger::warning("Add rejected: invalid student number");
        return;
    }

    if (!validation::validName(firstName) ||
        !validation::validName(lastName)) {
        std::cerr << "Invalid student name!\n";
        logger::warning("Add rejected: invalid name");
        return;
    }

    if (!validation::validEmail(email)) {
        std::cerr << "Invalid email address!\n";
        logger::warning("Add rejected: invalid email");
        return;
    }

    if (!validation::validDepartment(department)) {
        std::cerr << "Invalid department!\n";
        logger::warning("Add rejected: invalid department");
        return;
    }

    pqxx::work txn(db);

    txn.exec_params(
        "INSERT INTO students "
        "(student_number, first_name, last_name, email, department) "
        "VALUES ($1, $2, $3, $4, $5)",
        number, firstName, lastName, email, department
    );

    txn.commit();

    std::cout << "Student added successfully!\n";
    logger::info("Student added successfully");
}

// List Students
void listStudents(pqxx::connection& db) {
    pqxx::work txn(db);

    auto students = txn.exec(
        "SELECT student_number, first_name, last_name, "
        "email, department FROM students ORDER BY id"
    );

    std::cout << "\n--- Students List ---\n";

    if (students.empty()) {
        std::cout << "No students found!\n";
    }

    for (const auto& row : students) {
        std::cout
            << row[0].as<std::string>() << " | "
            << row[1].as<std::string>() << " "
            << row[2].as<std::string>() << " | "
            << row[3].as<std::string>() << " | "
            << row[4].as<std::string>() << '\n';
    }

    txn.commit();

    logger::info("Students listed successfully");
}

// Update Student
void updateStudent(pqxx::connection& db) {
    std::string number, email, department;

    std::cout << "Student Number: ";
    if (!std::getline(std::cin, number)) return;

    std::cout << "New Email: ";
    if (!std::getline(std::cin, email)) return;

    std::cout << "New Department: ";
    if (!std::getline(std::cin, department)) return;

    if (!validation::validStudentNumber(number)) {
        std::cerr << "Invalid student number!\n";
        logger::warning("Update rejected: invalid student number");
        return;
    }

    if (!validation::validEmail(email)) {
        std::cerr << "Invalid email address!\n";
        logger::warning("Update rejected: invalid email");
        return;
    }

    if (!validation::validDepartment(department)) {
        std::cerr << "Invalid department!\n";
        logger::warning("Update rejected: invalid department");
        return;
    }

    pqxx::work txn(db);

    auto result = txn.exec_params(
        "UPDATE students SET email = $1, department = $2 "
        "WHERE student_number = $3",
        email, department, number
    );

    txn.commit();

    if (result.affected_rows() > 0) {
        std::cout << "Student updated successfully!\n";
        logger::info("Student updated successfully");
    } else {
        std::cout << "Student not found!\n";
        logger::warning("Update failed: student not found");
    }
}

// Delete Student
void deleteStudent(pqxx::connection& db) {
    std::string number, confirm;

    std::cout << "Student Number: ";
    if (!std::getline(std::cin, number)) return;

    if (!validation::validStudentNumber(number)) {
        std::cerr << "Invalid student number!\n";
        logger::warning("Delete rejected: invalid student number");
        return;
    }

    std::cout << "Confirm deletion (y/n): ";
    if (!std::getline(std::cin, confirm)) return;

    if (confirm != "y" && confirm != "Y") {
        std::cout << "Deletion cancelled!\n";
        logger::info("Student deletion cancelled");
        return;
    }

    pqxx::work txn(db);

    auto result = txn.exec_params(
        "DELETE FROM students WHERE student_number = $1",
        number
    );

    txn.commit();

    if (result.affected_rows() > 0) {
        std::cout << "Student deleted successfully!\n";
        logger::info("Student deleted successfully");
    } else {
        std::cout << "Student not found!\n";
        logger::warning("Delete failed: student not found");
    }
}

// Main Program
int main() {
    logger::info("Application started");

    try {
        const char* connection =
            std::getenv("SIS_DB_CONNECTION");

        if (!connection || *connection == '\0') {
            std::cerr << "Database configuration missing!\n";
            logger::error("Database configuration missing");
            return 1;
        }

        pqxx::connection db(connection);

        std::cout << "Database connected successfully!\n";
        logger::info("Database connected successfully");

        std::string choice;

        while (true) {
            std::cout << "\n=== Student Information System ===\n";
            std::cout << "1. Add Student\n";
            std::cout << "2. List Students\n";
            std::cout << "3. Update Student\n";
            std::cout << "4. Delete Student\n";
            std::cout << "0. Exit\n";
            std::cout << "Enter choice: ";

            if (!std::getline(std::cin, choice)) {
                break;
            }

            try {
                if (choice == "1") {
                    addStudent(db);
                } else if (choice == "2") {
                    listStudents(db);
                } else if (choice == "3") {
                    updateStudent(db);
                } else if (choice == "4") {
                    deleteStudent(db);
                } else if (choice == "0") {
                    std::cout << "Goodbye!\n";
                    break;
                } else {
                    std::cout << "Invalid choice!\n";
                    logger::warning("Invalid menu choice");
                }

            } catch (const pqxx::unique_violation&) {
                std::cerr
                    << "Student number or email already exists!\n";
                logger::warning("Duplicate student number or email");

            } catch (const std::exception&) {
                std::cerr << "Database operation failed!\n";
                logger::error("Database operation failed");
            }
        }

    } catch (const std::exception&) {
        std::cerr << "Database connection failed!\n";
        logger::error("Database connection failed");
        return 1;
    }

    logger::info("Application closed");

    return 0;
}
