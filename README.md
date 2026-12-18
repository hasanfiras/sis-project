
# Student Information System (SIS)

![CI/CD Pipeline](https://github.com/hasanfiras/sis-project/actions/workflows/ci.yml/badge.svg)

## 1. Project Overview

The Student Information System (SIS) is a C++ command-line application designed to manage student records using a PostgreSQL database.

This project was developed for the System Programming course and demonstrates database integration, Linux automation, containerization, software testing, version control, and CI/CD practices.

## 2. Project Features

- Create, read, update, and delete student records.
- PostgreSQL database integration using libpqxx.
- Database transaction management.
- Parameterized SQL queries.
- Student information validation.
- Exception handling and meaningful error messages.
- Persistent application logging.
- Docker-based application deployment.
- Private Docker bridge network.
- Persistent database storage.
- Database backup and reset operations.
- Environment-based database configuration.
- Automated unit and integration testing.
- Bash script verification using ShellCheck.
- GitHub Actions CI/CD automation.
- Docker Hub image distribution.

## 3. Technologies Used

| Technology | Purpose |
|---|---|
| C++17 | Application development |
| PostgreSQL 16 | Relational database |
| libpqxx | C++ database connectivity |
| CMake | Build automation |
| CTest | Unit test execution |
| Docker | Containerization |
| Bash | System automation |
| ShellCheck | Bash static analysis |
| Git | Version control |
| GitHub | Source code management |
| GitHub Actions | CI/CD automation |
| Docker Hub | Container image distribution |

## 4. System Architecture

```text
                  User
                    |
              C++ CLI Application
                    |
               Docker Network
                    |
             PostgreSQL Database
                    |
             Persistent Volume

Bash Scripts --> Docker Management

C++ Application --> Persistent Logs

GitHub Actions --> Tests --> Docker Hub
```

The application and PostgreSQL communicate through a dedicated Docker bridge network.

Student records are preserved using a named Docker volume.

Application logs are stored in a local directory mounted inside the application container.

Container management uses native Docker commands and Bash scripts without Docker Compose.

## 5. Project Structure

```text
sis-project/
├── .github/
│   └── workflows/
│       └── ci.yml
├── database/
│   └── schema.sql
├── include/
│   ├── logger.hpp
│   └── validation.hpp
├── scripts/
│   ├── start.sh
│   ├── stop.sh
│   ├── status.sh
│   ├── reset.sh
│   ├── backup.sh
│   └── push.sh
├── src/
│   └── main.cpp
├── tests/
│   ├── test_app.sh
│   ├── test_crud.sql
│   └── test_validation.cpp
├── .dockerignore
├── .env.example
├── .gitignore
├── CMakeLists.txt
├── Dockerfile
├── INSTALL.md
├── LICENSE
├── MANUAL.md
└── README.md
```

The logs and backups directories are generated during system operation and excluded from version control.

## 6. System Requirements

- Ubuntu Linux or WSL2 on Windows.
- Docker Engine or Docker Desktop.
- Git.
- Bash shell.
- Internet connection.

## 7. Installation

Clone the repository:

```bash
git clone https://github.com/hasanfiras/sis-project.git
cd sis-project
```

Set script permissions:

```bash
chmod +x scripts/*.sh tests/*.sh
```

Create the environment configuration:

```bash
cp -n .env.example .env
chmod 600 .env
nano .env
```

Replace the default database password with a strong password.

For detailed installation instructions, see [INSTALL.md](INSTALL.md).

## 8. Running the Application

Start the system:

```bash
./scripts/start.sh
```

The startup script prepares the Docker network, database volume, PostgreSQL container, and application image.

The application provides the following menu:

```text
=== Student Information System ===
1. Add Student
2. List Students
3. Update Student
4. Delete Student
0. Exit
```

For detailed usage instructions, see [MANUAL.md](MANUAL.md).

## 9. Automation Scripts

| Script | Description |
|---|---|
| start.sh | Configures and starts the system |
| stop.sh | Stops the system while preserving data |
| status.sh | Displays Docker resource information |
| reset.sh | Removes database data after confirmation |
| backup.sh | Creates a PostgreSQL backup |
| push.sh | Builds and publishes Docker images |

Check system status:

```bash
./scripts/status.sh
```

Create a database backup:

```bash
./scripts/backup.sh
```

Stop the system:

```bash
./scripts/stop.sh
```

Reset the database:

```bash
./scripts/reset.sh
```

WARNING: Resetting permanently deletes stored student records after confirmation.

## 10. Database Design

The PostgreSQL database contains a students table.

| Column | Description |
|---|---|
| id | Primary key |
| student_number | Unique student identifier |
| first_name | Student first name |
| last_name | Student last name |
| email | Unique email address |
| department | Academic department |
| created_at | Record creation timestamp |

The database schema is initialized using database/schema.sql when a new database volume is created.

Database modifications use transactions and parameterized SQL queries.

## 11. Input Validation

The validation module checks student information before database operations.

Validation includes:

- Numeric student numbers.
- Non-empty student names.
- Basic email format verification.
- Non-empty department names.
- Maximum field length checks.

The application also handles duplicate student numbers and email addresses.

Invalid input is rejected with meaningful error messages.

## 12. Application Logging

Application events are recorded in:

```text
logs/sis.log
```

The logging module supports:

- INFO
- WARNING
- ERROR

Each entry includes a timestamp and event description.

View application logs:

```bash
cat logs/sis.log
```

Logs are preserved after the application container exits.

## 13. Automated Testing

The project includes 26 automated test cases and application checks.

| Test Category | Count |
|---|---:|
| C++ Unit Tests | 12 |
| Database Integration Tests | 8 |
| Application Checks | 6 |
| Total | 26 |

All 26 checks passed during local verification.

### C++ Unit Tests

```bash
docker run --rm sis-project-app ./build/test_validation
```

These tests verify student number, name, email, and department validation.

Unit tests also run automatically during the Docker image build using CTest.

### Database Integration Tests

Start the system and exit the application using option 0 while keeping PostgreSQL running.

```bash
docker exec -i sis-project-db psql \
    -v ON_ERROR_STOP=1 \
    -U sis_user -d sis_db \
    < tests/test_crud.sql
```

The tests verify CRUD operations, uniqueness constraints, and required fields.

Test record changes are rolled back after execution.

### Application Checks

```bash
./tests/test_app.sh
```

The checks verify database connectivity, menu output, student listing, email validation, invalid menu handling, and logging.

### Bash Verification

```bash
shellcheck scripts/*.sh tests/*.sh
```

ShellCheck passed during local verification.

## 14. CI/CD Pipeline

The GitHub Actions workflow is configured to:

1. Check out the repository.
2. Install ShellCheck.
3. Verify Bash syntax.
4. Run ShellCheck.
5. Create a Docker network.
6. Start PostgreSQL.
7. Wait for database readiness.
8. Build the application image.
9. Execute C++ unit tests.
10. Execute database integration tests.
11. Execute application checks.
12. Clean up Docker resources.
13. Publish Docker images after successful tests on the main branch.

Docker Hub authentication uses GitHub repository secrets.

## 15. Docker Hub

Docker Hub repository:

https://hub.docker.com/r/hasanfiras/sis-project-app

The CI/CD pipeline is configured to publish two tags:

```text
hasanfiras/sis-project-app:v1.0
hasanfiras/sis-project-app:latest
```

After successful publication, download the application image:

```bash
docker pull hasanfiras/sis-project-app:v1.0
```

The application requires a running PostgreSQL database and a valid database connection string.

Authorized maintainers can publish the images using:

```bash
docker login -u hasanfiras
./scripts/push.sh
```

## 16. Version Control Strategy

The project follows a feature-based Git workflow:

- main: Stable project version.
- develop: Development and integration branch.
- feature branches: Individual project improvements.

Changes are integrated through pull requests and automated testing.

## 17. Security and Data Persistence

- Database credentials are supplied at runtime.
- The local .env file is excluded from version control.
- Sensitive files are excluded from Docker build contexts.
- Docker Hub credentials are stored as GitHub secrets.
- SQL queries use parameters.
- Database records are preserved using Docker volumes.
- Logs and backups are excluded from version control.
- Database reset requires explicit confirmation.

## 18. Documentation

- [Installation Guide](INSTALL.md)
- [User Manual](MANUAL.md)
- [License](LICENSE)

## 19. Conclusion

The Student Information System demonstrates the integration of C++ programming, relational databases, Linux automation, containerization, automated testing, and CI/CD practices in a functional software engineering project.

The project emphasizes reliable database operations, input validation, persistent storage, and automated deployment.

## Direct CLI Commands

The application supports both interactive and direct CLI modes.

Examples inside the configured application container:

    ./build/sis --help
    ./build/sis list
    ./build/sis add --id 1001 --name Ali --surname Ahmed --dept CSE --email ali@example.com
    ./build/sis update --id 1001 --email new@example.com --dept CSE
    ./build/sis delete --id 1001

Direct deletion does not request interactive confirmation.

Run the direct CLI integration tests with:

    bash tests/test_cli.sh

The project includes 37 automated checks across validation,
database integration, interactive application and direct CLI tests.
