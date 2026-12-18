
FROM ubuntu:24.04

RUN apt-get update && apt-get install -y \
    build-essential \
    cmake \
    pkg-config \
    libpqxx-dev \
    libpq-dev \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /app

COPY CMakeLists.txt .
COPY src/ ./src/
COPY include/ ./include/
COPY tests/ ./tests/

RUN cmake -S . -B build && \
    cmake --build build && \
    ctest --test-dir build --output-on-failure

CMD ["./build/sis"]
