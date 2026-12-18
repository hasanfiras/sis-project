#!/bin/bash
set -euo pipefail

cd "$(dirname "$0")/.."

IMAGE_NAME="hasanfiras/sis-project-app"
VERSION="v1.0"

echo "Building Docker image..."

docker build \
    -t "$IMAGE_NAME:$VERSION" \
    -t "$IMAGE_NAME:latest" .

echo "Publishing version $VERSION..."
docker push "$IMAGE_NAME:$VERSION"

echo "Publishing latest version..."
docker push "$IMAGE_NAME:latest"

echo "Docker images published successfully!"
