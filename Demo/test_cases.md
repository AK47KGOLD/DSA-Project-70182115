

\# Secure Online Voting System - Demonstration Test Cases



\## 1. Existing Database Records



The demonstration uses the following records from the supplied SQL database:



| Entity | ID |

|---|---|

| Admin | 2 |

| Election | 302 |

| Candidate | 201 |

| Candidate | 203 |



\## 2. Test Case 1 - Register a New Voter



\*\*Menu Option:\*\* 1 - Register New Voter



| Field | Test Input |

|---|---|

| CNIC | 35202-8888888-8 |

| First Name | Demo |

| Last Name | Voter |

| Date of Birth | 2000-01-15 |

| Email | demo.voter@example.com |

| Constituency | NA-128 Lahore |

| Admin ID | 2 |



\*\*Expected Result:\*\* Voter successfully registered after CNIC format, age, and administrator validation.



\## 3. Test Case 2 - Activate Election



\*\*Menu Option:\*\* 10 - Update Election Status



| Field | Test Input |

|---|---|

| Election ID | 302 |

| New Status | Active |

| Admin ID | 2 |



\*\*Expected Result:\*\* Election status changes from Upcoming to Active. The previous status is stored in the Stack.



\## 4. Test Case 3 - Enroll Voter



\*\*Menu Option:\*\* 5 - Enroll Voter in Election



| Field | Test Input |

|---|---|

| Voter CNIC | 35202-8888888-8 |

| Election ID | 302 |

| Admin ID | 2 |



\*\*Expected Result:\*\* Voter is successfully enrolled in Election 302.



\## 5. Test Case 4 - Cast Vote Using FIFO Queue



\*\*Menu Option:\*\* 8 - Enqueue Voter \& Cast Vote



| Field | Test Input |

|---|---|

| Voter CNIC | 35202-8888888-8 |

| Election ID | 302 |

| Candidate ID | 201 |

| Admin ID | 2 |



\*\*Expected Result:\*\* Voter enters the polling queue and the vote is recorded for Candidate 201.



\## 6. Test Case 5 - Display Election Leaderboard



\*\*Menu Option:\*\* 9 - Display Live Leaderboard



| Field | Test Input |

|---|---|

| Election ID | 302 |



\*\*Expected Result:\*\* Candidates are displayed in descending order of vote count using the Max-Heap implemented with `std::priority\_queue`.



\## 7. Test Case 6 - Undo Election Status Change



\*\*Menu Option:\*\* 10 - Update Election Status



| Field | Test Input |

|---|---|

| Election ID | 302 |

| New Status | Closed |

| Admin ID | 2 |



Next, select:



\*\*Menu Option:\*\* 11 - Undo Last Election Status Change



\*\*Expected Result:\*\* Election status is reverted from Closed to Active using the Stack (LIFO).



\## 8. Test Case 7 - Display Audit Logs



\*\*Menu Option:\*\* 12 - View Audit Logs



| Field | Test Input |

|---|---|

| Number of logs | 10 |



\*\*Expected Result:\*\* Audit log records are displayed using the custom Singly Linked List.



\## 9. Additional Verification



| Menu Option | Operation |

|---|---|

| 18 | Display all voters |

| 20 | Display all candidates |

| 21 | Display all elections |

| 22 | Display enrolled voters for Election 302 |

| 23 | Display all cast ballots |



\## Data Structures Demonstrated



1\. Hash Table - `unordered\_map`

2\. Hash Sets - `unordered\_set`

3\. Queue - FIFO polling queue

4\. Stack - LIFO undo operations

5\. Singly Linked List - Audit log management

6\. Max-Heap - `std::priority\_queue<CandidateScore>`



