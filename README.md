# 📚 Library Management System (C++ + MySQL + Docker)

### 🧠 A modern CLI-based Library Management System implemented in **C++17**, powered by **MySQL 8.0** and containerized with **Docker Compose** for full portability and reproducibility.

---

## 🚀 Features

* 🔹 **Book Management** – Add, Delete, Update, and Search books by title, author, or ISBN.
* 🔹 **User Management** – Add and maintain registered users.
* 🔹 **Book Issue & Return** – Issue books to users and track returns.
* 🔹 **Availability Tracking** – Real-time status for issued and available books.
* 🔹 **Persistent Storage** – All data stored in **MySQL** (no local files).
* 🔹 **Auto Schema Initialization** – Automatically creates tables if they don’t exist.
* 🔹 **Dockerized Environment** – Runs seamlessly anywhere using Docker Compose.

---

## 🧱 System Architecture

```text
+-----------------------------------------------+
|                Docker Network (library_net)    |
|                                                |
|   +----------------+       +----------------+  |
|   | cpp-library    | <---> |   mysql-db     |  |
|   |  (C++ App)     |       | (MySQL Server) |  |
|   +----------------+       +----------------+  |
|        C++17 CLI                MySQL 8.0      |
+-----------------------------------------------+
```

---

## ⚙️ Tech Stack

| Layer            | Technology                                  |
| ---------------- | ------------------------------------------- |
| Language         | C++17                                       |
| Database         | MySQL 8.0                                   |
| Build System     | CMake                                       |
| Containerization | Docker, Docker Compose                      |
| Libraries        | MySQL Connector/C++ (`libmysqlcppconn-dev`) |

---

## 📂 Project Structure

```
LibraryManagement/
│
├── includes/               # Header files
│   ├── Book.h
│   ├── User.h
│   ├── Library.h
│   └── Database.h
│
├── src/                    # Implementation files
│   ├── Book.cpp
│   ├── User.cpp
│   ├── Library.cpp
│   ├── Database.cpp
│   └── main.cpp
│
├── CMakeLists.txt          # Build configuration
├── Dockerfile              # Multi-stage Docker build
├── docker-compose.yml      # Orchestration (App + DB)
└── README.md               # Project Documentation
```

---

## 🧰 Prerequisites

Make sure you have the following installed:

* [Docker Desktop](https://www.docker.com/products/docker-desktop/)
* [CMake ≥ 3.10](https://cmake.org/download/) *(for local builds, optional)*
* Git (to clone the repo)

---

## 🧪 Run the Application

### 🐳 **Step 1: Clone the Repository**

```bash
git clone https://github.com/sutarvaibhav649/Library-Managemen-System.git
cd LibraryManagment
```

### ⚙️ **Step 2: Start Containers**

```bash
docker-compose up --build
```

✅ This will:

* Build the C++ application image
* Start a MySQL 8.0 container
* Initialize database tables automatically
* Launch the CLI system

---

## 🖥️ Example Output

```
✅ Connected to MySQL database successfully!
🧱 Tables verified/created successfully.

=============================
📚 Library Management System (MySQL)
=============================
1. Add Book
2. Add User
3. Issue Book
4. Return Book
5. Search Book
6. Display All Books
7. Display All Users
8. Exit
-----------------------------
Enter your choice:
```

---

## 🧩 Environment Variables

All environment variables are defined in `docker-compose.yml`:

| Variable  | Description    | Default     |
| --------- | -------------- | ----------- |
| `DB_HOST` | MySQL Hostname | `mysql-db`  |
| `DB_USER` | MySQL Username | `vaibhav`   |
| `DB_PASS` | MySQL Password | `pass123`   |
| `DB_NAME` | Database Name  | `librarydb` |

---

## 🗄️ Database Schema

The app automatically creates the following tables:

### `books`

| Column    | Type         | Description       |
| --------- | ------------ | ----------------- |
| book_id   | INT          | Primary Key       |
| title     | VARCHAR(255) | Book title        |
| author    | VARCHAR(255) | Author name       |
| isbn      | VARCHAR(100) | Unique ISBN       |
| available | BOOLEAN      | Availability flag |

### `users`

| Column  | Type         | Description |
| ------- | ------------ | ----------- |
| user_id | INT          | Primary Key |
| name    | VARCHAR(255) | User name   |

### `issued_books`

| Column  | Type               | Description                 |
| ------- | ------------------ | --------------------------- |
| id      | INT AUTO_INCREMENT | Primary Key                 |
| user_id | INT                | Foreign key → users.user_id |
| book_id | INT                | Foreign key → books.book_id |

---

## 🧩 Example MySQL Verification

After starting the stack:

```bash
docker exec -it mysql-db mysql -u vaibhav -p
# Enter password: pass123

USE librarydb;
SHOW TABLES;
SELECT * FROM books;
```

---

## 🧰 Commands

| Task               | Command                                               |
| ------------------ | ----------------------------------------------------- |
| Build containers   | `docker-compose build`                                |
| Start all services | `docker-compose up`                                   |
| Stop all services  | `docker-compose down`                                 |
| Access MySQL shell | `docker exec -it mysql-db mysql -u vaibhav -p`        |
| Rebuild cleanly    | `docker-compose down -v && docker-compose up --build` |

---

## 🧩 Example Demo (CLI Actions)

```
> Add Book
Enter Book ID: 1
Enter Title: Clean Code
Enter Author: Robert C. Martin
Enter ISBN: 9780132350884
✅ Book added successfully to database!

> Display All Books
📖 Book ID: 1
📘 Title: Clean Code
✍️  Author: Robert C. Martin
🔢 ISBN: 9780132350884
📦 Availability: Available ✅
```

---

## 🧠 Future Enhancements

* [ ] Add **transaction management** (atomic issue/return)
* [ ] Implement **logging & audit trails**
* [ ] Add **REST API** interface using C++ web framework (e.g., Pistache/Drogon)
* [ ] Add **frontend (React)** for web interaction
* [ ] Integrate **unit tests** with GoogleTest (gtest)

---

## 🧑‍💻 Author

**Vaibhav Sutar**
🎓 Final Year CSE Student | 💻 Aspiring Java & C++ Developer
📧 Email: *sutar.vaibhav649@gmail.com*
🔗 [LinkedIn](https://www.linkedin.com/in/vaibhavsutar649) | [GitHub](https://github.com/sutarvaibhav649)

---

## 🏁 License

This project is licensed under the **MIT License** — feel free to use and modify it.

---

## 🧩 Keywords

`C++` · `MySQL` · `Docker` · `CMake` · `Library Management` · `Database System` · `CLI Application`

