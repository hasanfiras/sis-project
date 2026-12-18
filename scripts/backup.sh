#!/bin/bash

set -e

cd "$(dirname "$0")/.."

if [ -z "${SIS_DB_PASSWORD:-}" ]; then
    read -rsp "Database password: " SIS_DB_PASSWORD
    echo
fi

export SIS_DB_PASSWORD

mkdir -p backups

BACKUP_FILE="backups/sis_$(date +%Y%m%d_%H%M%S).sql"

docker compose exec -T db pg_dump -U sis_user -d sis_db > "$BACKUP_FILE"

echo "Backup created successfully: $BACKUP_FILE"