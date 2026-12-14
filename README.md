
# Secure Online Voting & Election Management System

## Project Overview

The **Secure Online Voting & Election Management System** is a C++ and MySQL-based application designed to manage election activities, voter records, political parties, candidates, and voting operations.

The system provides administrative operations for managing elections, registering candidates and parties, enrolling eligible voters, processing votes, and displaying election information.

It uses different data structures to improve data management, searching, eligibility checking, polling queue management, and audit log handling.

## Technologies Used

- C++
- MySQL 8.0
- MySQL C API
- GCC Compiler (MSYS2 UCRT64)
- Visual Studio Code

## Data Structures Used

- **Unordered Map:** Used for efficient data storage and searching.
- **Unordered Set:** Used for maintaining unique records.
- **Queue (FIFO):** Used for managing voters waiting to cast their votes.
- **Stack (LIFO):** Used for tracking election status changes and undo operations.
- **Singly Linked List:** Used for maintaining audit logs.
- **Max-Heap:** Used for displaying the live election leaderboard.

## Main Features

### Voter Management
- Register new voters.
- Validate voter age (18+).
- Update voter details.
- Delete voter records.

### Political Party Management
- Add political parties.
- Display all registered parties.

### Candidate Management
- Register candidates with qualification details.
- Assign candidates to political parties.
- Update candidate information.
- Delete candidate records.

### Election Management
- Create new elections.
- Enroll eligible voters.
- Assign candidates to elections.
- Update election status.
- Undo the last election status change.

### Voting System
- Manage voters through a FIFO queue.
- Cast votes in an election.
- Prevent duplicate voting.
- Display cast ballots.

### Data Structure Operations
- Display live election results using a Max-Heap.
- Manage election status changes using a Stack.
- Maintain audit logs using a Singly Linked List.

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

1. Install MySQL Server.
2. Open MySQL Workbench or your preferred MySQL client.
3. Create the project database by importing the SQL file:

   `database/voting_system.sql`

4. Configure the database connection details in the project source code if required.

## Compilation and Execution

The project requires a configured C++ compiler and MySQL development libraries.

Compile and run the project using the appropriate compiler and MySQL library configuration for your system.

## Group Members

| No. | Name | Roll Number |
|---|---|---|
| 1 | Muhammad Abbas Khokhar | 70182115 |
| 2 | Usman Rahat | 70182151 |
| 3 | Musaif Khan | 70180606 |

## Demo

A demonstration video and sample test inputs will be added to this repository.

## GitHub Repository

[DSA-Project-70182115](https://github.com/AK47KGOLD/DSA-Project-70182115)
