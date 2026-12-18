
# Student Information System (SIS)

![CI/CD Pipeline](https://github.com/hasanfiras/sis-project/actions/workflows/ci-cd.yml/badge.svg)

## 1. Project Overview

The Student Information System (SIS) is a command-line
application developed in C++ to manage student records.

The project demonstrates database integration, Docker
containerization, Bash scripting, automated testing,
version control, and CI/CD automation.

## 2. Project Features

- Add new students.
- List existing student records.
- Update student information.
- Delete student records.
- Store data in a PostgreSQL database.
- Preserve database data using Docker volumes.
- Create database backups.
- Manage containers using Bash scripts.
- Perform automated database and application tests.
- Publish Docker images to Docker Hub.

## 3. Technologies Used

| Technology | Purpose |
|------------|---------|
| C++17 | Application development |
| PostgreSQL 16 | Database management |
| libpqxx | C++ database connectivity |
| CMake | Build automation |
| Docker | Containerization |
| Bash | System automation |
| Git | Version control |
| GitHub | Source code management |
| GitHub Actions | CI/CD automation |
| Docker Hub | Container image distribution |

## 4. System Architecture

The system consists of three main components:

- C++ command-line application.
- PostgreSQL database container.
- Bash automation scripts.

The application communicates with PostgreSQL through
a dedicated Docker bridge network.

A persistent Docker volume preserves student records
when the database container is stopped or removed.

Container orchestration is implemented using native
Docker commands and Bash scripts.

## 5. Project Structure

```text
sis-project/
├── .github/
│   └── workflows/
│       └── ci-cd.yml
├── database/
│   └── schema.sql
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
│   └── test_crud.sql
├── .gitignore
├── CMakeLists.txt
├── Dockerfile
└── README.md
```

## 6. Requirements

- Linux or Windows Subsystem for Linux (WSL)
- Docker Engine
- Bash
- Git
- Internet connection for downloading Docker images

## 7. Installation

Clone the repository:

```bash
git clone https://github.com/hasanfiras/sis-project.git
cd sis-project
```

Make the scripts executable:

```bash
chmod +x scripts/*.sh tests/*.sh
```

## 8. Running the Application

Start the system:

```bash
./scripts/start.sh
```

Enter a database password when prompted.

For an existing database volume, use the password
that was used during its initial creation.

The application displays the following menu:

```text
=== Student Information System ===
1. Add Student
2. List Students
3. Update Student
4. Delete Student
0. Exit
```

Select an option to manage student records.

## 9. Automation Scripts

| Script | Description |
|--------|-------------|
| start.sh | Starts the database and application |
| stop.sh | Stops the system while preserving data |
| status.sh | Displays Docker resource information |
| reset.sh | Removes the database volume after confirmation |
| backup.sh | Creates a database backup |
| push.sh | Builds and publishes the Docker image |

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

Warning: Resetting the database permanently deletes
all student records after confirmation.

## 10. Database Design

The PostgreSQL database contains a students table.

| Column | Description |
|--------|-------------|
| id | Primary key |
| student_number | Unique student identifier |
| first_name | Student first name |
| last_name | Student last name |
| email | Unique email address |
| department | Academic department |
| created_at | Record creation timestamp |

The database schema is initialized using
database/schema.sql when a new database volume
is created.

## 11. Automated Testing

Start the system and select option 0 to exit
the application while keeping PostgreSQL running.

Run database CRUD tests:

```bash
docker exec -i sis-project-db psql \
    -v ON_ERROR_STOP=1 -U sis_user -d sis_db \
    < tests/test_crud.sql
```

The SQL tests verify Create, Read, Update, and
Delete operations.

Test changes are rolled back after execution.

Run application smoke tests:

```bash
./tests/test_app.sh
```

The application tests verify database connectivity,
menu output, and the student listing operation.

## 12. CI/CD Pipeline

GitHub Actions automates the following operations:

1. Checkout the source code.
2. Validate Bash script syntax.
3. Create a Docker network.
4. Start PostgreSQL.
5. Wait for database availability.
6. Build the application image.
7. Execute database CRUD tests.
8. Execute application smoke tests.
9. Clean up Docker resources.
10. Publish the image after successful tests
    on pushes to the main branch.

Docker Hub authentication uses encrypted GitHub
repository secrets.

## 13. Docker Hub

The application image is available at:

https://hub.docker.com/r/hasanfiras/sis-project

Download the image:

```bash
docker pull hasanfiras/sis-project:latest
```

The application requires a running PostgreSQL
database and a valid database connection string.

Authorized maintainers can publish an updated image:

```bash
docker login -u hasanfiras
./scripts/push.sh
```

## 14. Version Control Strategy

The project uses a feature-based Git workflow:

- main: Stable project version.
- develop: Development and integration branch.
- feature branches: Individual project components.

Changes are integrated using pull requests and
automated testing.

## 15. Security and Data Persistence

- Database credentials are supplied at runtime.
- Docker Hub tokens are stored as GitHub secrets.
- Database records are preserved using Docker volumes.
- Backup files are excluded from version control.
- Database reset requires explicit confirmation.

## 16. Conclusion

The Student Information System demonstrates the
integration of C++ programming, relational databases,
Linux automation, containerization, and CI/CD practices
in a functional software engineering project.
# sis-project
Student Information System using C++, PostgreSQL, Docker and Bash
