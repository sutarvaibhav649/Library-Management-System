# ---------- Stage 1: Build ----------
FROM ubuntu:22.04 AS build

RUN apt-get update && \
    apt-get install -y g++ cmake make libmysqlcppconn-dev mysql-client

WORKDIR /app
COPY . .

RUN cmake -S . -B build && cmake --build build

# ---------- Stage 2: Runtime ----------
FROM ubuntu:22.04

RUN apt-get update && \
    apt-get install -y libmysqlcppconn-dev

WORKDIR /app
COPY --from=build /app/build/LibrarySystem /app/LibrarySystem

CMD ["./LibrarySystem"]
