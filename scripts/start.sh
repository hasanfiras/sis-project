#!/bin/bash
set -euo pipefail

cd "$(dirname "$0")/.."

# Load environment variables
if [ -f .env ]; then
    set -a
    # shellcheck source=/dev/null
    source .env
    set +a
fi

if [ -z "${SIS_DB_PASSWORD:-}" ]; then
    read -rsp "Enter database password: " SIS_DB_PASSWORD
    echo
fi

export SIS_DB_PASSWORD

NETWORK="sis-project-net"
VOLUME="sis-project_postgres_data"
DB_CONTAINER="sis-project-db"
APP_IMAGE="sis-project-app"

DB_CREATED=false
NETWORK_CREATED=false

# Cleanup on startup failure
cleanup() {
    local exit_code=$?

    if [ "$exit_code" -ne 0 ]; then
        echo "Startup failed. Cleaning up..."

        if [ "$DB_CREATED" = true ]; then
            docker rm -f "$DB_CONTAINER" >/dev/null 2>&1 || true
        fi

        if [ "$NETWORK_CREATED" = true ]; then
            docker network rm "$NETWORK" >/dev/null 2>&1 || true
        fi
    fi
}

trap cleanup EXIT

# Create logs directory
mkdir -p logs

# Create private network
if ! docker network inspect "$NETWORK" >/dev/null 2>&1; then
    docker network create "$NETWORK"
    NETWORK_CREATED=true
fi

# Create persistent database volume
docker volume create "$VOLUME" >/dev/null

# Start PostgreSQL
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

    DB_CREATED=true
else
    docker start "$DB_CONTAINER"
fi

# Wait for PostgreSQL
echo "Waiting for database..."

for _ in {1..30}; do
    if docker exec "$DB_CONTAINER" pg_isready \
        -h 127.0.0.1 -U sis_user -d sis_db >/dev/null 2>&1; then
        break
    fi

    sleep 2
done

docker exec "$DB_CONTAINER" pg_isready \
    -h 127.0.0.1 -U sis_user -d sis_db

# Build application
echo "Building application..."
docker build -t "$APP_IMAGE" .

# Start application with persistent logs
echo "Starting Student Information System..."

docker run --rm -it \
    --network "$NETWORK" \
    --user "$(id -u):$(id -g)" \
    -v "$PWD/logs:/app/logs" \
    -e SIS_DB_CONNECTION="host=$DB_CONTAINER port=5432 dbname=sis_db user=sis_user password=$SIS_DB_PASSWORD" \
    "$APP_IMAGE"
