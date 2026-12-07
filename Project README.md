# Student Fee Collection & Defaulter Report (C++ OOP Project)

**Project ID:** #74  
**Domain:** College Administration  
**Language:** C++ (Console Application)  

## Overview

The **Student Fee Collection & Defaulter Report** is a menu-driven C++ console application designed to simulate a college fee counter (Fee Desk). It manages student fee schedules, records instalment payments persistently in a text file (`fees.txt`), prints formatted payment receipts, and generates a detailed defaulter report with pending balances and late fines.

## Problem Statement

Create a fee desk program where a `FeeRecord` structure stores roll number, instalment number, amount paid, and payment date. Payments are appended to a file (`fees.txt`); a report reads the file, matches against fee schedules stored in an array, and lists defaulters with their pending amount and late fine.

## Key Features

- **Pre-loaded Fee Schedules:** Comes with 5 sample student schedules (`CS101`–`CS105`) for instant testing and demonstration.
- **Add New Student Schedules:** Register new students with duplicate roll number validation.
- **Persistent Payment Logging:** Appends every payment transaction to `fees.txt` using `ios::app` so previous records are never overwritten.
- **Formatted Payment Receipts:** Prints cleanly aligned receipts immediately after each payment using `<iomanip>`.
- **Automated Defaulter Report:** Reads all payment history from `fees.txt`, computes total amount paid per student across multiple instalments, and calculates pending fees, late fines, and grand totals.
- **Input Validation:** Handles invalid menu inputs and non-positive payment amounts gracefully.

## OOP & C++ Concepts Used

| Concept | Implementation in `fee_desk.cpp` |
| :--- | :--- |
| **Structures (`struct`)** | `FeeRecord` (payment entry) and `FeeSchedule` (student fee plan) |
| **Classes & Objects** | `FeeDesk` class instantiated as `desk` in `main()` |
| **Encapsulation** | Private data members (`schedules[]`, `studentCount`, `filename`) and helper methods |
| **Constructor** | `FeeDesk(const string& file = "fees.txt")` with default argument and sample data initialization |
| **Array of Objects** | `FeeSchedule schedules[MAX_STUDENTS]` and `FeeRecord records[MAX_RECORDS]` |
| **Function Overloading** | Two `printReceipt()` methods — basic receipt (1 parameter) and detailed receipt with student name & pending balance (3 parameters) |
| **File Handling** | `ofstream` (`ios::app`) for appending payments and `ifstream` for reading `fees.txt` |
| **I/O Formatting** | `<iomanip>` manipulators (`setw`, `left`, `right`, `fixed`, `setprecision`) |

## Project Files

- `fee_desk.cpp` — Complete C++ source code.
- `fees.txt` — Automatically created/updated when payments are recorded.
- `README.md` — Project documentation.

## How to Compile & Run

### Using g++ (Windows PowerShell)
```powershell
g++ fee_desk.cpp -o fee_desk
.\fee_desk.exe
```

### Using g++ (Linux / macOS / WSL)
```bash
g++ fee_desk.cpp -o fee_desk
./fee_desk
```

## Menu Options

```text
========================================
   STUDENT FEE COLLECTION DESK SYSTEM   
========================================
1. View Student Fee Schedules
2. Add New Student Schedule
3. Record Fee Payment (Append & Receipt)
4. View All Payment Records (fees.txt)
5. Generate Defaulter Report
6. Exit
----------------------------------------
```

## Sample `fees.txt` Format

Each line in `fees.txt` stores one payment record in the following space-separated format:

```text
CS101 1 20000.00 07-12-2026
CS101 2 15000.00 15-12-2026
CS102 1 50000.00 08-12-2026
```

## Author

- **Name:** [Your Name]
- **Roll Number:** [Your Roll Number]
- **Section:** G-K1