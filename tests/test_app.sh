#!/bin/bash
set -euo pipefail

cd "$(dirname "$0")/.."

if [ -z "${SIS_DB_PASSWORD:-}" ] && [ -f .env ]; then
    set -a
    # shellcheck source=/dev/null
    source .env
    set +a
fi

if [ -z "${SIS_DB_PASSWORD:-}" ]; then
    read -rsp "Enter database password: " SIS_DB_PASSWORD
    echo
fi

TEST_LOGS=$(mktemp -d)
trap 'rm -rf "$TEST_LOGS"' EXIT

echo "Running application tests..."

OUTPUT=$(printf '2\n1\n20269999\nTest\nStudent\nwrongemail\nComputer Engineering\n9\n0\n' |
    docker run --rm -i \
        --network sis-project-net \
        --user "$(id -u):$(id -g)" \
        -v "$TEST_LOGS:/app/logs" \
        -e SIS_DB_CONNECTION="host=sis-project-db port=5432 dbname=sis_db user=sis_user password=$SIS_DB_PASSWORD" \
        sis-project-app 2>&1)

echo "$OUTPUT"

grep -q "Database connected successfully!" <<< "$OUTPUT"
echo "PASS: Database connection"

grep -q "Student Information System" <<< "$OUTPUT"
echo "PASS: Application menu"

grep -q "Students List" <<< "$OUTPUT"
echo "PASS: List students"

grep -q "Invalid email address!" <<< "$OUTPUT"
echo "PASS: Email validation"

grep -q "Invalid choice!" <<< "$OUTPUT"
echo "PASS: Invalid menu choice"

grep -q "Application started" "$TEST_LOGS/sis.log"
grep -q "Invalid menu choice" "$TEST_LOGS/sis.log"
grep -q "Application closed" "$TEST_LOGS/sis.log"
echo "PASS: Application logging"

echo "All 6 application checks passed!"
