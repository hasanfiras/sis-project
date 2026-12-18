
# Student Information System - User Manual

## 1. Introduction

The Student Information System (SIS) is a command-line application developed in C++ that manages student records using a PostgreSQL database.

The application runs inside Docker containers and provides an interactive menu for managing student information.

## 2. Starting the Application

Complete the environment configuration described in INSTALL.md.

From the project directory, execute:

```bash
./scripts/start.sh
```

Wait until the database connection is established and the main menu appears.

## 3. Main Menu

```text
1. Add Student
2. List Students
3. Update Student
4. Delete Student
0. Exit
```

Enter the number corresponding to the desired operation.

## 4. Add Student

Select option 1 to register a new student.

Example:

```text
Student Number: 20260001
First Name: Ali
Last Name: Ahmed
Email: student001@example.com
Department: Computer Engineering
```

After successful registration, the application displays:

```text
Student added successfully!
```

Student numbers and email addresses must be unique.

## 5. List Students

Select option 2 to display student records stored in the database.

The application displays student numbers, names, email addresses, and departments.

If the database contains no student records, the application displays:

```text
No students found!
```

## 6. Update Student

Select option 3 to modify an existing student record.

Enter the student number, new email address, and new department.

After a successful update:

```text
Student updated successfully!
```

If the student does not exist:

```text
Student not found!
```

## 7. Delete Student

Select option 4 to remove a student record.

Enter the student number and confirm the deletion by entering y or Y.

Any other confirmation input cancels the operation.

After successful deletion:

```text
Student deleted successfully!
```

Deletion permanently removes the selected student record.

## 8. Exit the Application

Select option 0 to exit the application safely.

```text
Goodbye!
```

Exiting the application does not delete student records or stop the database container.

## 9. Input Validation

The application validates student information before executing database operations.

Validation rules:

| Field | Requirement |
|---|---|
| Student Number | Numeric characters, maximum 20 |
| First Name | Non-empty, maximum 50 bytes |
| Last Name | Non-empty, maximum 50 bytes |
| Email | Basic valid email format, maximum 100 bytes |
| Department | Non-empty, maximum 100 bytes |

Empty names and departments containing only whitespace are rejected.

Invalid input is rejected without performing the requested database modification.

## 10. Error Handling

Common error messages include:

- Invalid student number!
- Invalid student name!
- Invalid email address!
- Invalid department!
- Student number or email already exists!
- Student not found!
- Invalid choice!
- Database connection failed!
- Database operation failed!

The application returns to the main menu after recoverable operation errors.

Database transactions help prevent incomplete modifications.

## 11. Application Logging

Application events are recorded in:

```text
logs/sis.log
```

View the logs using:

```bash
cat logs/sis.log
```

Logging levels:

- INFO: Successful operations and application events.
- WARNING: Invalid input and unsuccessful requests.
- ERROR: Database configuration and operation failures.

Each log entry includes a timestamp, logging level, and event description.

Log messages do not intentionally include student names, email addresses, or passwords.

Logs remain available after the application container exits.

## 12. System Management

### Check System Status

```bash
./scripts/status.sh
```

Displays Docker container, network, volume, and image information.

### Stop the System

```bash
./scripts/stop.sh
```

Stops and removes the database container and removes the project network while preserving stored data.

### Backup the Database

```bash
./scripts/backup.sh
```

Creates a database backup in the backups directory.

### Reset the System

```bash
./scripts/reset.sh
```

Enter RESET to confirm the operation.

WARNING: Resetting permanently deletes all stored student records.

## 13. Data Persistence

Student records are stored in PostgreSQL using a persistent Docker volume.

Records remain available after stopping and restarting the system unless the database volume is deleted.

Application logs are stored separately in a local directory.

## 14. Security Recommendations

- Use a strong database password.
- Protect the local .env file.
- Never publish passwords or access tokens.
- Create regular database backups.
- Verify student information before deleting records.
- Do not publish private student information or application logs.

## 15. Automated Testing

The project includes:

- 12 C++ unit tests.
- 8 database integration tests.
- 6 application checks.
- Bash script verification using ShellCheck.

GitHub Actions is configured to execute automated verification.

## 16. Project Information

Project: Student Information System

Course: System Programming

Technologies: C++17, PostgreSQL 16, libpqxx, Docker, Bash, CMake, Git and GitHub Actions.

GitHub Repository:
https://github.com/hasanfiras/sis-project

Docker Hub:
https://hub.docker.com/r/hasanfiras/sis-project-app
