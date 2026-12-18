#!/bin/bash

set -e

cd "$(dirname "$0")/.."

echo "Starting Student Information System..."

if [ -z "${SIS_DB_PASSWORD:-}" ]; then
    read -rsp "Database password: " SIS_DB_PASSWORD
    echo
fi

export SIS_DB_PASSWORD

docker compose up -d db
docker compose run --rm --build app
