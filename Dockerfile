# ---------- Stage 1: Build ----------
FROM ubuntu:22.04 AS build

RUN apt-get update && apt-get install -y g++ cmake make

WORKDIR /app

# Copy only essential files first (for layer caching)
COPY CMakeLists.txt .
COPY src/ ./src/
COPY includes/ ./includes/

# Create a clean build directory inside container
RUN cmake -S . -B /app/build && cmake --build /app/build

# ---------- Stage 2: Runtime ----------
FROM ubuntu:22.04
WORKDIR /app

# Copy binary from build stage
COPY --from=build /app/build/LibrarySystem /app/LibrarySystem

# Default command
CMD ["./LibrarySystem"]
