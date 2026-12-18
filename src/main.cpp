#include <iostream>
#include <cstdlib>
#include <string>
#include <pqxx/pqxx>

void addStudent(pqxx::connection& db) {
    std::string number, firstName, lastName, email, department;

    std::cout << "Student Number: ";
    std::getline(std::cin, number);

    std::cout << "First Name: ";
    std::getline(std::cin, firstName);

    std::cout << "Last Name: ";
    std::getline(std::cin, lastName);

    std::cout << "Email: ";
    std::getline(std::cin, email);

    std::cout << "Department: ";
    std::getline(std::cin, department);

    pqxx::work txn(db);

    txn.exec_params(
        "INSERT INTO students "
        "(student_number, first_name, last_name, email, department) "
        "VALUES ($1, $2, $3, $4, $5)",
        number, firstName, lastName, email, department
    );

    txn.commit();

    std::cout << "Student added successfully!\n";
}

void listStudents(pqxx::connection& db) {
    pqxx::work txn(db);

    auto students = txn.exec(
        "SELECT student_number, first_name, last_name, "
        "email, department FROM students ORDER BY id"
    );

    std::cout << "\n--- Students List ---\n";

    for (const auto& row : students) {
        std::cout
            << row[0].as<std::string>() << " | "
            << row[1].as<std::string>() << " "
            << row[2].as<std::string>() << " | "
            << row[3].as<std::string>() << " | "
            << row[4].as<std::string>() << '\n';
    }

    txn.commit();
}
void updateStudent(pqxx::connection& db) {
    std::string number, email, department;

    std::cout << "Student Number: ";
    std::getline(std::cin, number);

    std::cout << "New Email: ";
    std::getline(std::cin, email);

    std::cout << "New Department: ";
    std::getline(std::cin, department);

    pqxx::work txn(db);

    auto result = txn.exec_params(
        "UPDATE students SET email = $1, department = $2 "
        "WHERE student_number = $3",
        email, department, number
    );

    txn.commit();

    if (result.affected_rows() > 0) {
        std::cout << "Student updated successfully!\n";
    } else {
        std::cout << "Student not found!\n";
    }
}
void deleteStudent(pqxx::connection& db) {
    std::string number, confirm;

    std::cout << "Student Number: ";
    std::getline(std::cin, number);

    std::cout << "Confirm deletion (y/n): ";
    std::getline(std::cin, confirm);

    if (confirm != "y") {
        std::cout << "Deletion cancelled!\n";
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
    } else {
        std::cout << "Student not found!\n";
    }
}
int main() {
    try {
        const char* connection = std::getenv("SIS_DB_CONNECTION");

        if (!connection) {
            std::cerr << "Database configuration missing!\n";
            return 1;
        }

        pqxx::connection db(connection);

        std::cout << "Database connected successfully!\n";

        std::string choice;

        while (true) {
            std::cout << "\n=== Student Information System ===\n";
            std::cout << "1. Add Student\n";
            std::cout << "2. List Students\n";
            std::cout << "3. Update Student\n";
            std::cout << "4. Delete Student\n";
            std::cout << "0. Exit\n";
            std::cout << "Enter choice: ";

            if (!std::getline(std::cin, choice))
                break;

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
                    break;
                } else {
                    std::cout << "Invalid choice!\n";
                }
            } catch (const std::exception& e) {
                std::cerr << "Operation failed: " << e.what() << '\n';
            }
        }

    } catch (const std::exception& e) {
        std::cerr << "Database error: " << e.what() << '\n';
        return 1;
    }

    return 0;
}