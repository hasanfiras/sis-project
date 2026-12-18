#!/bin/bash

set -euo pipefail

DB_CONTAINER="sis-project-db"
NETWORK="sis-project-net"

echo "Stopping Student Information System..."

if docker container inspect "$DB_CONTAINER" >/dev/null 2>&1; then
    docker stop "$DB_CONTAINER"
    docker rm "$DB_CONTAINER"
fi

if docker network inspect "$NETWORK" >/dev/null 2>&1; then
    docker network rm "$NETWORK"
fi

echo "System stopped successfully."
echo "Database data preserved."