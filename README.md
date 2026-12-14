# Secure Online Voting & Election Management System

## Project Overview

The Secure Online Voting & Election Management System is a C++ and MySQL-based application designed to manage election activities, voter records, political parties, candidates, and voting operations.

The system provides administrative operations for managing elections, registering candidates and parties, enrolling eligible voters, processing votes, and displaying election information.

It uses different data structures to improve data management, searching, eligibility checking, polling queue management, and audit log handling.

## Technologies Used

- **Programming Language:** C++
- **Database Management System:** MySQL 8.0
- **Database Connectivity:** MySQL C API
- **Compiler:** GCC (MSYS2 UCRT64)
- **IDE:** Visual Studio Code

## Data Structures Used

| Data Structure | Implementation | Purpose |
|---|---|---|
| Hash Table | `unordered_map` | Stores voter records using Voter ID as the key. |
| Hash Sets | `unordered_set` | Tracks administrators, parties, candidates, elections, eligibility, and voting records. |
| Queue | `queue` | Manages the polling queue using FIFO. |
| Stack | `stack` | Stores administrator undo actions using LIFO. |
| Singly Linked List | Custom linked list | Maintains in-memory audit log records. |

## Main Features

1. Administrator management.
2. Voter registration and validation.
3. Political party management.
4. Candidate registration and management.
5. Election creation and management.
6. Voter eligibility and election enrollment.
7. Polling queue management.
8. Vote casting and duplicate-voting checks.
9. Election information and voting records.
10. Audit log management.
11. Election results and vote counting.

## Project Structure

```text
DSA-Project/
│
├── main.cpp
├── libmysql.dll
├── libcrypto-3-x64.dll
├── libssl-3-x64.dll
│
├── Manager/
│   ├── VotingManager.cpp
│   └── VotingManager.h
│
├── Models/
│   ├── AuditLinkedList.cpp
│   └── Models.h
│
├── Validation/
│   ├── Validators.cpp
│   └── Validators.h
│
├── database/
│   └── voting_system.sql
│
└── README.md
```

## Database Setup

1. Install MySQL Server 8.0.
2. Open MySQL Workbench.
3. Connect to your MySQL Server.
4. Open `database/voting_system.sql`.
5. Execute the SQL script to create the database and its tables.
6. Ensure the database name is `online_voting_system`.

## Configuration

The application uses an environment variable to securely retrieve the MySQL password.

Before running the application, configure the following database details:

- Host: `127.0.0.1`
- Port: `3306`
- Username: `root` (or your MySQL username)
- Password: Stored in the `MYSQL_PASSWORD` environment variable
- Database: `online_voting_system`

**PowerShell:**

```powershell
$env:MYSQL_PASSWORD = Read-Host "Enter MySQL password"
```

**Command Prompt (CMD):**

```cmd
set "MYSQL_PASSWORD=YOUR_MYSQL_PASSWORD"
```

Run the application from the same terminal session in which the environment variable was configured.

Never hardcode or publish actual database passwords or private credentials.

## Compilation and Execution

The project can be compiled using GCC through MSYS2 UCRT64.

Run the following command from the project root directory:

```bash
g++ main.cpp Manager/VotingManager.cpp Models/AuditLinkedList.cpp Validation/Validators.cpp -IC:/msys64/ucrt64/include/mariadb -LC:/msys64/ucrt64/lib -lmariadb -o main.exe
```

Run the application:

```bash
.\main.exe
```

Make sure the MySQL Server is running and the required MySQL client DLL files are available beside the executable.

## Demo

Demo video: To be added.

Demonstration code and test cases: To be added.

## Group Members

| No. | Member Name | Roll Number |
|---|---|---|
| 1 | Muhammad Abbas Khokhar | 70182115 |
| 2 | Musaif Khan | 70180606 |
| 3 | Usman Rahat | 70182115 |

## Repository

GitHub Repository: To be added.
