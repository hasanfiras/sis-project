#!/bin/bash

set -euo pipefail

cd "$(dirname "$0")/.."

echo "WARNING: This will permanently delete all student data."

read -rp "Type RESET to confirm: " CONFIRM

if [ "$CONFIRM" != "RESET" ]; then
    echo "Reset cancelled."
    exit 0
fi

./scripts/stop.sh

if docker volume inspect sis-project_postgres_data >/dev/null 2>&1; then
    docker volume rm sis-project_postgres_data
fi

echo "System reset successfully."
echo "Run ./scripts/start.sh to initialize a fresh database."