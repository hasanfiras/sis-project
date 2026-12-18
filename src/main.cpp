
#include <iostream>
#include <cstdlib>
#include <string>
#include <map>
#include <set>
#include <stdexcept>
#include <pqxx/pqxx>
#include "validation.hpp"
#include "logger.hpp"

using Arguments = std::map<std::string, std::string>;

// Display available commands
void showHelp() {
    std::cout
        << "\nStudent Information System - CLI\n\n"
        << "Usage:\n"
        << "  sis\n"
        << "  sis list\n"
        << "  sis add --id NUMBER --name NAME "
        << "--surname SURNAME --dept DEPARTMENT --email EMAIL\n"
        << "  sis update --id NUMBER --email EMAIL "
        << "--dept DEPARTMENT\n"
        << "  sis delete --id NUMBER\n"
        << "  sis --help\n\n"
        << "Running without arguments opens the interactive menu.\n";
}

// Parse command-line arguments
Arguments parseArguments(int argc, char* argv[]) {
    Arguments args;

    for (int i = 2; i < argc; i += 2) {
        std::string key = argv[i];

        if (key.rfind("--", 0) != 0 || i + 1 >= argc) {
            throw std::invalid_argument(
                "Invalid argument format!"
            );
        }

        if (args.count(key)) {
            throw std::invalid_argument(
                "Duplicate argument: " + key
            );
        }

        std::string value = argv[i + 1];

        if (value.rfind("--", 0) == 0) {
            throw std::invalid_argument(
                "Missing value for " + key
            );
        }

        args[key] = value;
    }

    return args;
}

// Validate required and supported arguments
void checkArguments(
    const Arguments& args,
    const std::set<std::string>& required
) {
    for (const auto& key : required) {
        if (!args.count(key)) {
            throw std::invalid_argument(
                "Missing required argument: " + key
            );
        }
    }

    for (const auto& item : args) {
        if (!required.count(item.first)) {
            throw std::invalid_argument(
                "Unknown argument: " + item.first
            );
        }
    }
}

// Add student
bool addStudent(
    pqxx::connection& db,
    const std::string& number,
    const std::string& firstName,
    const std::string& lastName,
    const std::string& email,
    const std::string& department
) {
    if (!validation::validStudentNumber(number)) {
        std::cerr << "Invalid student number!\n";
        logger::warning("Add rejected: invalid student number");
        return false;
    }

    if (!validation::validName(firstName) ||
        !validation::validName(lastName)) {
        std::cerr << "Invalid student name!\n";
        logger::warning("Add rejected: invalid name");
        return false;
    }

    if (!validation::validEmail(email)) {
        std::cerr << "Invalid email address!\n";
        logger::warning("Add rejected: invalid email");
        return false;
    }

    if (!validation::validDepartment(department)) {
        std::cerr << "Invalid department!\n";
        logger::warning("Add rejected: invalid department");
        return false;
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

    return true;
}

// List students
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

// Update student
bool updateStudent(
    pqxx::connection& db,
    const std::string& number,
    const std::string& email,
    const std::string& department
) {
    if (!validation::validStudentNumber(number)) {
        std::cerr << "Invalid student number!\n";
        logger::warning("Update rejected: invalid student number");
        return false;
    }

    if (!validation::validEmail(email)) {
        std::cerr << "Invalid email address!\n";
        logger::warning("Update rejected: invalid email");
        return false;
    }

    if (!validation::validDepartment(department)) {
        std::cerr << "Invalid department!\n";
        logger::warning("Update rejected: invalid department");
        return false;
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
        return true;
    }

    std::cout << "Student not found!\n";
    logger::warning("Update failed: student not found");

    return false;
}

// Delete student
bool deleteStudent(
    pqxx::connection& db,
    const std::string& number
) {
    if (!validation::validStudentNumber(number)) {
        std::cerr << "Invalid student number!\n";
        logger::warning("Delete rejected: invalid student number");
        return false;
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
        return true;
    }

    std::cout << "Student not found!\n";
    logger::warning("Delete failed: student not found");

    return false;
}

// Interactive add
void interactiveAdd(pqxx::connection& db) {
    std::string number, firstName, lastName;
    std::string email, department;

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

    addStudent(
        db, number, firstName,
        lastName, email, department
    );
}

// Interactive update
void interactiveUpdate(pqxx::connection& db) {
    std::string number, email, department;

    std::cout << "Student Number: ";
    if (!std::getline(std::cin, number)) return;

    std::cout << "New Email: ";
    if (!std::getline(std::cin, email)) return;

    std::cout << "New Department: ";
    if (!std::getline(std::cin, department)) return;

    updateStudent(db, number, email, department);
}

// Interactive delete
void interactiveDelete(pqxx::connection& db) {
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

    deleteStudent(db, number);
}

// Interactive menu
void interactiveMenu(pqxx::connection& db) {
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
                interactiveAdd(db);
            } else if (choice == "2") {
                listStudents(db);
            } else if (choice == "3") {
                interactiveUpdate(db);
            } else if (choice == "4") {
                interactiveDelete(db);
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
}

// Validate direct CLI commands
void validateCommand(
    const std::string& command,
    const Arguments& args
) {
    if (command == "list") {
        checkArguments(args, {});
    } else if (command == "add") {
        checkArguments(args, {
            "--id", "--name", "--surname",
            "--email", "--dept"
        });
    } else if (command == "update") {
        checkArguments(args, {
            "--id", "--email", "--dept"
        });
    } else if (command == "delete") {
        checkArguments(args, {"--id"});
    } else {
        throw std::invalid_argument(
            "Unknown command: " + command
        );
    }
}

// Execute direct CLI command
int executeCommand(
    pqxx::connection& db,
    const std::string& command,
    const Arguments& args
) {
    if (command == "list") {
        listStudents(db);
        return 0;
    }

    if (command == "add") {
        return addStudent(
            db,
            args.at("--id"),
            args.at("--name"),
            args.at("--surname"),
            args.at("--email"),
            args.at("--dept")
        ) ? 0 : 1;
    }

    if (command == "update") {
        return updateStudent(
            db,
            args.at("--id"),
            args.at("--email"),
            args.at("--dept")
        ) ? 0 : 1;
    }

    if (command == "delete") {
        return deleteStudent(
            db,
            args.at("--id")
        ) ? 0 : 1;
    }

    return 1;
}

// Main program
int main(int argc, char* argv[]) {
    if (argc == 2 &&
        (std::string(argv[1]) == "--help" ||
         std::string(argv[1]) == "-h")) {
        showHelp();
        return 0;
    }

    logger::info("Application started");

    std::string command;
    Arguments args;

    if (argc > 1) {
        try {
            command = argv[1];
            args = parseArguments(argc, argv);
            validateCommand(command, args);

        } catch (const std::invalid_argument& error) {
            std::cerr << error.what() << '\n';
            logger::warning("Invalid command-line arguments");
            showHelp();
            return 1;
        }
    }

    int exitCode = 0;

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

        if (argc == 1) {
            interactiveMenu(db);
        } else {
            try {
                exitCode = executeCommand(db, command, args);

            } catch (const pqxx::unique_violation&) {
                std::cerr
                    << "Student number or email already exists!\n";
                logger::warning("Duplicate student number or email");
                exitCode = 1;

            } catch (const std::exception&) {
                std::cerr << "Database operation failed!\n";
                logger::error("Database operation failed");
                exitCode = 1;
            }
        }

    } catch (const std::exception&) {
        std::cerr << "Database connection failed!\n";
        logger::error("Database connection failed");
        return 1;
    }

    logger::info("Application closed");

    return exitCode;
}
