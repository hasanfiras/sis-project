#!/bin/bash

set -euo pipefail

cd "$(dirname "$0")/.."

if [ -z "${SIS_DB_PASSWORD:-}" ]; then
    read -rsp "Enter database password: " SIS_DB_PASSWORD
    echo
fi

echo "Running application tests..."

OUTPUT=$(printf '2\n0\n' | docker run --rm -i \
    --network sis-project-net \
    -e SIS_DB_CONNECTION="host=sis-project-db port=5432 dbname=sis_db user=sis_user password=$SIS_DB_PASSWORD" \
    sis-project-app)

echo "$OUTPUT"

grep -q "Database connected successfully!" <<< "$OUTPUT"
grep -q "Student Information System" <<< "$OUTPUT"
grep -q "Students List" <<< "$OUTPUT"

echo "All application tests passed!"