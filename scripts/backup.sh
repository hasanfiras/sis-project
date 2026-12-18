#!/bin/bash

set -euo pipefail

cd "$(dirname "$0")/.."

mkdir -p backups

BACKUP_FILE="backups/sis_$(date +%Y%m%d_%H%M%S).sql"

echo "Creating database backup..."

docker exec sis-project-db \
    pg_dump -U sis_user -d sis_db > "$BACKUP_FILE"

echo "Backup created successfully:"
echo "$BACKUP_FILE"