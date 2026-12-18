#!/bin/bash

set -euo pipefail

cd "$(dirname "$0")/.."

if [ -z "${SIS_DB_PASSWORD:-}" ]; then
    read -rsp "Enter database password: " SIS_DB_PASSWORD
    echo
fi

export SIS_DB_PASSWORD

NETWORK="sis-project-net"
VOLUME="sis-project_postgres_data"
DB_CONTAINER="sis-project-db"
APP_IMAGE="sis-project-app"

docker network inspect "$NETWORK" >/dev/null 2>&1 ||
    docker network create "$NETWORK"

docker volume create "$VOLUME" >/dev/null

if ! docker container inspect "$DB_CONTAINER" >/dev/null 2>&1; then
    docker run -d \
        --name "$DB_CONTAINER" \
        --network "$NETWORK" \
        -e POSTGRES_USER=sis_user \
        -e POSTGRES_PASSWORD="$SIS_DB_PASSWORD" \
        -e POSTGRES_DB=sis_db \
        -v "$VOLUME:/var/lib/postgresql/data" \
        -v "$PWD/database/schema.sql:/docker-entrypoint-initdb.d/schema.sql:ro" \
        postgres:16
else
    docker start "$DB_CONTAINER"
fi

echo "Waiting for database..."

for i in {1..30}; do
    if docker exec "$DB_CONTAINER" pg_isready \
        -U sis_user -d sis_db >/dev/null 2>&1; then
        break
    fi
    sleep 2
done

docker exec "$DB_CONTAINER" pg_isready -U sis_user -d sis_db

echo "Building application..."

docker build -t "$APP_IMAGE" .

echo "Starting Student Information System..."

docker run --rm -it \
    --network "$NETWORK" \
    -e SIS_DB_CONNECTION="host=$DB_CONTAINER port=5432 dbname=sis_db user=sis_user password=$SIS_DB_PASSWORD" \
    "$APP_IMAGE"