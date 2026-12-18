#!/bin/bash

set -euo pipefail

cd "$(dirname "$0")/.."

echo "Running application tests..."

OUTPUT=$(printf '2\n0\n' | docker compose run --rm -T app)

echo "$OUTPUT"

echo "$OUTPUT" | grep -q "Database connected successfully!"
echo "$OUTPUT" | grep -q "Student Information System"
echo "$OUTPUT" | grep -q "Students List"

echo "All application tests passed!"