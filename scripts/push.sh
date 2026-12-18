#!/bin/bash

set -euo pipefail

cd "$(dirname "$0")/.."

IMAGE_NAME="hasanfiras/sis-project:latest"

echo "Building Docker image..."
docker build -t "$IMAGE_NAME" .

echo "Pushing Docker image to Docker Hub..."
docker push "$IMAGE_NAME"

echo "Docker image published successfully!"