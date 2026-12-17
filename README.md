# Student Information System (SIS)

A C++17 command-line Student Information System running inside Docker containers and backed by PostgreSQL (libpqxx). Container lifecycle, networking, persistent storage, and database readiness are orchestrated using Bash scripts without Docker Compose.

## Architecture

- Database Container (sis-postgres): Official postgres image using a named Docker volume (sis-pgdata) for data persistence.
- Application Container (sis-app): Multi-stage Ubuntu 24.04 Docker image compiling C++17 (sis_app and test_sis) with CMake and libpqxx.
- Private Network (sis-net): Isolated Docker bridge network for inter-container communication.
- Orchestration: Idempotent Bash scripts (scripts/start.sh, stop.sh, reset.sh, status.sh, push.sh) validated with shellcheck.

## Features

- Full student CRUD operations: add, list, get, update, delete
- Parameterized SQL queries (exec_params) to prevent SQL injection
- Transaction management (commit / rollback) with atomic operation verification
- Input validation (name, email format, department, GPA 0.00-4.00, positive ID)
- Timestamped file and console logging (INFO, WARNING, ERROR)
- 14 automated tests (10 unit tests + 4 PostgreSQL integration tests) via CTest
- GitHub Actions CI pipeline for build, shellcheck, unit tests, and PostgreSQL integration tests

## Quick Start

1. Copy the environment template and configure local credentials:

    cp .env.example .env

2. Start PostgreSQL, build the C++ image, and initialize the schema:

    ./scripts/start.sh

3. Run CLI commands via the ./sis wrapper:

    ./sis add Ali Yilmaz ali.yilmaz@example.com "Computer Engineering" 3.45
    ./sis list
    ./sis get 1
    ./sis update 1 Ali Yilmaz ali.y@example.com "Computer Engineering" 3.80
    ./sis delete 1

4. Run the full unit and integration test suite inside Docker:

    ./sis test

5. Check status or stop/reset the environment:

    ./scripts/status.sh
    ./scripts/stop.sh
    ./scripts/reset.sh

## Docker Hub Image

- Public Image: https://hub.docker.com/r/DOCKERHUB_USERNAME/sis-project-app (will be updated once Docker Hub image is pushed)
- Pull Command:

    docker pull DOCKERHUB_USERNAME/sis-project-app:v1.0

## Documentation

- [Installation Guide](INSTALL.md)
- [User Manual](MANUAL.md)
- [Project Wiki](https://github.com/Okiici/sis-project/wiki)

## License

This project is licensed under the terms of the [LICENSE](LICENSE) file.
