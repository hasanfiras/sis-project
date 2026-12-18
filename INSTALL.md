
# Installation Guide

## 1. System Requirements

- Ubuntu 22.04 or 24.04, or WSL2 on Windows
- Git
- Docker Engine or Docker Desktop with WSL integration
- Bash shell
- Internet connection

## 2. Verify Required Tools

```bash
git --version
docker --version
docker info
```

Make sure Docker is running before continuing.

## 3. Clone the Repository

```bash
git clone https://github.com/hasanfiras/sis-project.git
cd sis-project
```

## 4. Set Script Permissions

```bash
chmod +x scripts/*.sh tests/*.sh
```

## 5. Environment Configuration

Create a local environment file:

```bash
cp -n .env.example .env
chmod 600 .env
nano .env
```

Replace the default password with a strong database password.

Use the same password when restarting an existing database.

The .env file is excluded from Git and Docker build contexts to protect credentials.

## 6. Start the Application

```bash
./scripts/start.sh
```

The startup script:

- Loads environment variables.
- Creates a private Docker network.
- Creates a persistent database volume.
- Starts PostgreSQL 16.
- Checks database readiness.
- Builds the C++ application.
- Runs unit tests during the Docker build.
- Starts the application with persistent logging.

Docker Compose is not required.

## 7. Check System Status

```bash
./scripts/status.sh
```

## 8. Stop the System

```bash
./scripts/stop.sh
```

Student records remain stored in the persistent Docker volume.

## 9. Database Backup

While PostgreSQL is running:

```bash
./scripts/backup.sh
```

Backup files are stored in the backups directory.

## 10. Reset the System

```bash
./scripts/reset.sh
```

WARNING: Resetting the system permanently deletes stored student records.

Enter RESET only if you intend to remove the database data.

## 11. Application Logs

Application events are stored in:

```text
logs/sis.log
```

View the logs:

```bash
cat logs/sis.log
```

The application supports INFO, WARNING, and ERROR logging levels.

## 12. Automated Testing

Run C++ unit tests:

```bash
docker run --rm sis-project-app ./build/test_validation
```

Run database integration tests:

```bash
docker exec -i sis-project-db psql \
    -v ON_ERROR_STOP=1 \
    -U sis_user -d sis_db \
    < tests/test_crud.sql
```

Run application checks:

```bash
./tests/test_app.sh
```

The database container must be running before executing database and application integration tests.

The test suite includes:

- 12 C++ unit tests.
- 8 database integration tests.
- 6 application checks.

## 13. Bash Script Verification

Install ShellCheck:

```bash
sudo apt-get install -y shellcheck
```

Run the verification:

```bash
shellcheck scripts/*.sh tests/*.sh
```

## 14. Docker Hub Distribution

The CI/CD pipeline is configured to publish:

- hasanfiras/sis-project-app:v1.0
- hasanfiras/sis-project-app:latest

After successful publication, the image can be downloaded using:

```bash
docker pull hasanfiras/sis-project-app:v1.0
```

The application requires a configured PostgreSQL database connection.

## 15. Troubleshooting

- If Docker is unavailable, start Docker Engine or Docker Desktop.
- If permission is denied, check Docker access and script permissions.
- If the database connection fails, verify the environment configuration and container status.
- If the application fails to build, inspect the Docker build output.
- If logging fails, check permissions on the logs directory.

## 16. Project Links

GitHub:
https://github.com/hasanfiras/sis-project

Docker Hub:
https://hub.docker.com/r/hasanfiras/sis-project-app

