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
TEST_ID="99$(date +%s)${RANDOM}"
TEST_EMAIL="cli-${TEST_ID}@example.com"
UPDATED_EMAIL="updated-${TEST_ID}@example.com"
CREATED=false

run_sis() {
    docker run --rm \
        --network sis-project-net \
        --user "$(id -u):$(id -g)" \
        -v "$TEST_LOGS:/app/logs" \
        -e SIS_DB_CONNECTION="host=sis-project-db port=5432 dbname=sis_db user=sis_user password=$SIS_DB_PASSWORD" \
        sis-project-app ./build/sis "$@"
}

cleanup() {
    if [ "$CREATED" = true ]; then
        run_sis delete --id "$TEST_ID" >/dev/null 2>&1 || \
            echo "WARNING: Test student cleanup failed!" >&2
    fi

    rm -rf "$TEST_LOGS"
}

trap cleanup EXIT

expect_failure() {
    local expected="$1"
    shift

    local output
    local status=0

    output=$(run_sis "$@" 2>&1) || status=$?

    if [ "$status" -ne 1 ]; then
        echo "FAIL: Expected exit code 1, got $status"
        exit 1
    fi

    grep -Fq -- "$expected" <<< "$output"
}

echo "Running direct CLI tests..."

# Test 1: Help command
OUTPUT=$(run_sis --help)
grep -Fq "Usage:" <<< "$OUTPUT"
echo "PASS: Help command"

# Test 2: Add student
OUTPUT=$(run_sis add \
    --id "$TEST_ID" \
    --name Test \
    --surname Student \
    --dept CSE \
    --email "$TEST_EMAIL")

CREATED=true
grep -Fq "Student added successfully!" <<< "$OUTPUT"
echo "PASS: Add student"

# Test 3: List students
OUTPUT=$(run_sis list)
grep -Fq "$TEST_ID | Test Student | $TEST_EMAIL | CSE" <<< "$OUTPUT"
echo "PASS: List students"

# Test 4: Update student
OUTPUT=$(run_sis update \
    --id "$TEST_ID" \
    --email "$UPDATED_EMAIL" \
    --dept Engineering)

grep -Fq "Student updated successfully!" <<< "$OUTPUT"

OUTPUT=$(run_sis list)
grep -Fq "$TEST_ID | Test Student | $UPDATED_EMAIL | Engineering" <<< "$OUTPUT"
echo "PASS: Update student"

# Test 5: Duplicate student
expect_failure "Student number or email already exists!" \
    add --id "$TEST_ID" \
    --name Test \
    --surname Student \
    --dept CSE \
    --email "$TEST_EMAIL"

echo "PASS: Duplicate student rejected"

# Test 6: Invalid email
expect_failure "Invalid email address!" \
    add --id "$TEST_ID" \
    --name Test \
    --surname Student \
    --dept CSE \
    --email wrongemail

echo "PASS: Invalid email rejected"

# Test 7: Unknown command
expect_failure "Unknown command:" unknown
echo "PASS: Unknown command rejected"

# Test 8: Missing arguments
expect_failure "Missing required argument:" \
    add --id "$TEST_ID"

echo "PASS: Missing arguments rejected"

# Test 9: Duplicate arguments
expect_failure "Duplicate argument:" \
    delete --id "$TEST_ID" --id "$TEST_ID"

echo "PASS: Duplicate arguments rejected"

# Test 10: Delete student
OUTPUT=$(run_sis delete --id "$TEST_ID")
grep -Fq "Student deleted successfully!" <<< "$OUTPUT"
CREATED=false

OUTPUT=$(run_sis list)

if grep -Fq "$TEST_ID |" <<< "$OUTPUT"; then
    echo "FAIL: Student still exists"
    exit 1
fi

echo "PASS: Delete student"

# Test 11: Student not found
expect_failure "Student not found!" \
    update --id "$TEST_ID" \
    --email "$UPDATED_EMAIL" \
    --dept CSE

echo "PASS: Student not found"

echo "All 11 direct CLI checks passed!"
