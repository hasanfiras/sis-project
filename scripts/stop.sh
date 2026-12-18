#!/bin/bash

set -e

cd "$(dirname "$0")/.."

if [ -z "${SIS_DB_PASSWORD:-}" ]; then
    read -rsp "Database password: " SIS_DB_PASSWORD
    echo
fi

export SIS_DB_PASSWORD

docker compose down

echo "Student Information System stopped successfully!"
