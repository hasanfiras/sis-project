#!/bin/bash

set -euo pipefail

echo "=== SIS System Status ==="

echo "Containers:"
docker ps -a --filter "name=^/sis-project-db$"

echo "Network:"
docker network ls --filter "name=^sis-project-net$"

echo "Database Volume:"
docker volume ls --filter "name=^sis-project_postgres_data$"

echo "Application Image:"
docker images sis-project-app