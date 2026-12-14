
# Secure Online Voting & Election Management System

## Project Overview

The **Secure Online Voting & Election Management System** is a C++ and MySQL-based application designed to manage election activities, voter records, political parties, candidates, and voting operations.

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
| Singly Linked List | Custom `AuditLinkedList` | Maintains in-memory audit log records. |
| Max-Heap | `std::priority_queue<CandidateScore>` | Ranks candidates by total votes and displays the election leaderboard. |

## Main Features

### Administrator Management
- Add and manage administrator records.
- Manage administrator contact information.

### Voter Management
- Register new voters.
- Validate voter age (18+).
- Update voter information.
- Delete voter records.

### Political Party Management
- Register political parties.
- Display registered political parties.

### Candidate Management
- Register candidates with qualification details.
- Assign candidates to political parties.
- Update candidate information.
- Delete candidate records.

### Election Management
- Create new elections.
- Enroll eligible voters in elections.
- Assign candidates to elections.
- Update election status.
- Undo the last election status change.

### Voting System
- Manage voters through a FIFO polling queue.
- Cast votes in an election.
- Prevent duplicate voting.
- Display voting records and cast ballots.

### Election Results and Audit Logs
- Display election information.
- Count votes and display election results.
- Maintain audit logs using a Singly Linked List.
- Manage election status changes using a Stack.

## Project Structure

```text
DSA-Project-70182115/
│
├── database/
│   └── voting_system.sql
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
├── main.cpp
├── README.md
│
├── libmysql.dll
├── libcrypto-3-x64.dll
└── libssl-3-x64.dll
```

## Database Setup

1. Install MySQL Server 8.0.
2. Open MySQL Workbench.
3. Connect to your MySQL Server.
4. Open the `database/voting_system.sql` file.
5. Execute the SQL script to create the database and its tables.
6. Ensure the database name is `online_voting_system`.

## Database Configuration

The application retrieves the MySQL password through an environment variable instead of storing it directly in the source code.

### Database Connection Details

| Setting | Value |
|---|---|
| Host | `127.0.0.1` |
| Port | `3306` |
| Username | `root` (or your MySQL username) |
| Password | `MYSQL_PASSWORD` environment variable |
| Database | `online_voting_system` |

### Setting the MySQL Password in PowerShell

Run the following command before launching the application:

```powershell
$env:MYSQL_PASSWORD = Read-Host "Enter MySQL password"
```

### Setting the MySQL Password in Command Prompt (CMD)

```cmd
set "MYSQL_PASSWORD=YOUR_MYSQL_PASSWORD"
```

Run the application from the same terminal session in which the environment variable was configured.

**Security Note:** Never hardcode or publish actual database passwords or private credentials.

## Compilation and Execution

The project can be compiled using GCC through MSYS2 UCRT64.

Run the following command from the project root directory:

```bash
g++ main.cpp Manager/VotingManager.cpp Models/AuditLinkedList.cpp Validation/Validators.cpp -IC:/msys64/ucrt64/include/mariadb -LC:/msys64/ucrt64/lib -lmariadb -o main.exe
```

### Run the Application

```powershell
.\main.exe
```

**Requirements:**
- MySQL Server must be running.
- The database must be created using the provided SQL script.
- The MySQL password environment variable must be configured.
- Required MySQL client DLL files must be available beside the executable.

## Demo

- **Demonstration Video:** To be added.
- **Demonstration Code and Test Cases:** To be added.

## Group Members

| No. | Member Name | Roll Number |
|---|---|---|
| 1 | Muhammad Abbas Khokhar | 70182115 |
| 2 | Musaif Khan | 70180606 |
| 3 | Usman Rahat | 70182151 |

## GitHub Repository

[Secure Online Voting & Election Management System](https://github.com/AK47KGOLD/DSA-Project-70182115)
