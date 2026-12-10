# Employee Management System (C)

A modular, lightweight, and 100% offline **Employee Management System (EMS)** built entirely in the **C programming language**. Designed for small businesses, local offices, and early-stage organizations, it replaces slow paper registers and unlinked spreadsheets with structured text-file persistence (`admin.txt` and `employees.txt`), role-based access control, attendance tracking, and automated payroll calculations—with zero external database dependencies.

---

## Table of Contents

- [Overview & Purpose](#overview--purpose)
- [Key Features](#key-features)
- [System Architecture & Project Structure](#system-architecture--project-structure)
- [File Storage Format](#file-storage-format)
- [System Requirements](#system-requirements)
- [How to Compile & Run](#how-to-compile--run)
- [Core Algorithms](#core-algorithms)
- [Testing Summary](#testing-summary)
- [Sample Test Data](#sample-test-data)
- [Future Enhancements](#future-enhancements)
- [References](#references)

---

## Overview & Purpose

Many small offices still rely on paper notebooks or basic spreadsheets to manage employee records, attendance, and salaries. This leads to duplicate IDs, manual payroll calculation errors, slow record lookups, and a lack of privacy between administrators and staff. Meanwhile, commercial HRMS platforms (such as Zoho People, BambooHR, and Odoo HR) require monthly subscriptions, continuous internet access, and heavy database servers.

This C-based Employee Management System bridges that gap by providing a fast, free, offline desktop console application capable of managing up to **100 employee profiles** with separate **Admin** and **Employee** panels.

---

## Key Features

### Authentication & Security
- **First-Time Admin Setup:** Prompts for an initial admin password and a backup recovery password on first launch.
- **Masked Password Input:** Uses `getch()` to hide passwords with `*` characters and supports Backspace editing.
- **3-Attempt Lockout & Recovery:** Locks login after 3 failed attempts; Admins can reset via a backup password, and Employees can recover access by answering 3 security questions (Father's Name, Mother's Name, Previous Company).
- **Dynamic Role Switching:** Seamlessly switch between the Admin Panel, Employee Panel, and Employee Sign Up without restarting the program.

### Admin Panel
- View all employees in a clean vertical card layout (prevents column breakage on long names).
- Search employees by **Employee ID** or **Full Name**.
- Selective single-field or full-record updates (including Basic Salary).
- Delete employee records with array compaction and immediate ID release.
- Mark daily attendance (**Present / Absent**, capped at 30 days/month) and one-click **New Month Reset**.
- Generate attendance-adjusted **Salary Slips**.
- Issue percentage-based **Salary Raises**.
- **Sort by Salary** in descending order (highest to lowest) using Bubble Sort.
- Generate **Department Reports** and organization-wide **Salary Reports** (Total, Average, Highest, Lowest).
- Change Admin password.

### Employee Panel (Self-Service)
- Self-registration with $O(1)$ duplicate ID prevention (IDs `1`–`9999`).
- View personal profile.
- Selectively update personal details (salary and attendance remain restricted to Admin).
- View personal attendance-adjusted **Salary Slip**.
- Change account password.

---

## System Architecture & Project Structure

The system follows a **Four-Layer Modular Architecture**:
1. **Input & Presentation Layer** (`main.c`, `auth.c`) — CLI menus, bounded `scanf()` scansets, masked `getch()` input, and screen clearing.
2. **Authentication & Access Control Layer** (`auth.c`) — Admin setup, 3-attempt login lockout, backup password reset, employee sign up, and 3-question recovery.
3. **Core Processing & Business Logic Layer** (`emp_ops.c`, `emp.h`) — `EMP emp[100]` array, $O(1)$ `used_id[10000]` flag array, CRUD, attendance, payroll, Bubble Sort, and reports.
4. **File Persistence Layer** (`auth.c`, `emp_ops.c`) — Pipe-delimited plain-text storage (`admin.txt` and `employees.txt`) via `fopen`, `fscanf`, and `fprintf`.

### Source Files

| File | Description |
| :--- | :--- |
| `emp.h` | Shared header file with `#ifndef EMP_H` include guards, `EMP` struct definition (14 fields), and all 28 function prototypes. |
| `main.c` | Application entry point; manages `emp[100]`, `used_id[10000]`, Main Menu, Admin Panel (16 options), Employee Panel (7 options), and `next_action` role switching. |
| `auth.c` | Screen utilities (`clear_screen`, `pause_screen`), masked password input (`hide_password`), Admin setup/login/reset/password change, and Employee sign-up/login/recovery. |
| `emp_ops.c` | File I/O (`load`/`save`), ID/name search, vertical card display, selective updates, deletion with array shifting, attendance, salary slips, raises, Bubble Sort, and reports. |

---

## File Storage Format

Persistent data is stored in two pipe-delimited (`|`) text files in the working directory so multi-word strings (full names, departments, designations, and security answers) are parsed reliably using `fscanf()` negated scansets (`%[^|]`).

### 1. `admin.txt`
Stores the administrator password and backup recovery password on a single line:
```text
<admin_password>|<recovery_password>
```

### 2. `employees.txt`
Stores one employee record per line across 14 pipe-delimited fields matching `struct Employee` (`EMP`):

| Field No. | Field Name | C Data Type | Format Specifier | Description |
| :--- | :--- | :--- | :--- | :--- |
| 1 | `id` | `int` | `%d` | Unique employee identifier (`1`–`9999`) |
| 2 | `password` | `char[30]` | `%29[^\|]` | Masked login password |
| 3 | `name` | `char[40]` | `%39[^\|]` | Employee full name |
| 4 | `dept` | `char[30]` | `%29[^\|]` | Department name |
| 5 | `desg` | `char[30]` | `%29[^\|]` | Job title or designation |
| 6 | `phone` | `char[20]` | `%19[^\|]` | Contact phone number |
| 7 | `district` | `char[30]` | `%29[^\|]` | Home district |
| 8 | `nid` | `char[25]` | `%24[^\|]` | National Identity (NID) number |
| 9 | `father_name` | `char[40]` | `%39[^\|]` | Father's name (security question #1) |
| 10 | `mother_name` | `char[40]` | `%39[^\|]` | Mother's name (security question #2) |
| 11 | `prev_company` | `char[40]` | `%39[^\|]` | Previous company name (security question #3) |
| 12 | `salary` | `float` | `%.2f` | Monthly basic salary (starts at `0.00`) |
| 13 | `present` | `int` | `%d` | Monthly present days (`0`–`30`) |
| 14 | `absent` | `int` | `%d` | Monthly absent days (`0`–`30`) |

---

## System Requirements

- **OS:** Windows 10 / 11 (required for `<conio.h>` and `system("cls")`)
- **Compiler:** GCC (MinGW) supporting C11
- **IDE / Editor:** Code::Blocks or VS Code
- **Hardware:** Dual-core processor or higher, 2 GB RAM, 100 MB free disk space

---

## How to Compile & Run

1. Clone the repository:
   ```bash
   git clone https://github.com/Hasib2050/Employee-Management-System.git
   cd Employee-Management-System
   ```
2. Compile all source files using GCC:
   ```bash
   gcc main.c auth.c emp_ops.c -o employee_system.exe
   ```
3. Run the executable:
   ```bash
   employee_system.exe
   ```

---

## Core Algorithms

- **Masked Password Input (`hide_password`):** Reads characters one by one via `getch()` without echoing, prints `*` for each valid character (up to 29 chars), handles Backspace (`\b \b`), and terminates on Enter.
- **Employee Sign Up (`employee_signup`):** Validates capacity (`< 100`), checks ID range (`1`–`9999`), verifies uniqueness in $O(1)$ time via `used_id[id]`, collects profile and security answers, initializes salary/attendance to `0`, and saves immediately to `employees.txt`.
- **Salary Slip Calculation (`salary_slip`):** Computes attendance-adjusted net pay:
  $$\text{Daily Salary} = \frac{\text{Basic Salary}}{30}$$
  $$\text{Deduction} = \text{Daily Salary} \times \text{Absent Days}$$
  $$\text{Net Salary} = \text{Basic Salary} - \text{Deduction}$$
- **Sort by Salary (`sort_by_salary`):** Uses descending Bubble Sort to rank employees from highest to lowest salary, persists the updated order to `employees.txt`, and displays all records.

---

## Testing Summary

All 14 functional test cases (TC01–TC14) passed, covering first-time admin setup, 3-attempt login lockout and recovery, employee registration, $O(1)$ duplicate ID blocking, ID/name search, selective updates, attendance marking, salary slips, percentage raises, descending sorting, department/salary reports, deletion with array shifting, and monthly attendance resets.

- **Boundary Testing:** Confirmed rejection of IDs outside `[1, 9999]`, 39-character name rendering, 29-character password limits, 30-day attendance cap, and 100-employee capacity limit.
- **Invalid Input Handling:** Non-numeric inputs are safely flushed via `getchar()` loops without triggering infinite `scanf()` loops.
- **Memory Safety:** Static stack allocation (`EMP emp[100]`, `int used_id[10000]`) eliminates heap memory leaks, and every `fopen()` is paired with `fclose()`.

---

## Sample Test Data

**`admin.txt`**
```text
Group3|b2_lab
```

**`employees.txt`**
```text
259|motin|Motin Rahman|SWE|Junior Software Engineer|01727014255|Gazipur|546710148741104|Zobbar Hossain|Aklima Akter|DataSoft BD|0.00|0|0
744|mustafiz|Mustafiz Rahman|CSE|Software Engineer|0171234678|Dhaka|19776542109876|Abdul Karim|Fatema Begum|Brain Station 23|0.00|0|0
60|noushad|Noushad Ahmed|SWE|Junior Web Developer|01812345678|Cumilla|198765432109877|Nurul Islam|Salma Akter|TigerIT|0.00|0|0
529|mehedi|Mehedi Hasan|EEE|Network Engineer|01912345678|Chattogram|19876543210878|Mahbubur Rahman|Nasima Begum|BDCOM|0.00|0|0
193|taj|Taj Uddin|CSE|Software Tester|01612345678|Feni|198765432109879|Abdur Rahman|Rokeya Begum|SELISE|0.00|0|0
87|ocean|Ocean Mallik|SWE|UI/UX Designer|01798765432|Noakhali|198765432109880|Kamal Hossain|Shirin Akter|Creative IT|0.00|0|0
381|Asif|Asif Mahmud|CSE|Backend Developer|01898765432|Dhaka|198765432109881|Anwar Hossain|Jahanara Begum|Kaz Software|0.00|0|0
645|hasib|MD. HASIBUL HASAN HASIB|CSE|Software Engineer|01864103655|Feni|18974005874125|MD. TOUHID MIAH|KOHINOOR AKTER|TigerIT|0.00|0|0
```

---

## Future Enhancements

- **Graphical User Interface (GUI):** Build a desktop interface using GTK, Qt, or the Win32 API.
- **Database Integration:** Migrate from text files to SQLite or MySQL to scale beyond 100 employees.
- **Security & Search:** Add password hashing (e.g., SHA-256) and partial, case-insensitive name search.
- **Report Export:** Support one-click CSV or PDF exports for salary slips and department reports.
- **Cross-Platform Support:** Replace `<conio.h>` and `system("cls")` with cross-platform guards for Linux and macOS.

---

## References

- E. Balagurusamy, *Programming in ANSI C* (8th Edition), McGraw Hill Education.
- GeeksforGeeks — C Programming Language Tutorials
- TutorialsPoint — C Programming Tutorial
- W3Schools — C Tutorial
- freeCodeCamp — C Programming Tutorials & Guides
