# C++ Library Management System

A modular, console-based library management system built in C++17. Designed with OOP principles to handle core operations—book inventory, member tracking, and borrowing transactions—with strict input handling and zero dependence on external frameworks.

---

## Technical Highlights

- **OOP Architecture:** Clean separation between models (`Book`, `Member`), control logic (`Library Engine`), and data interfaces.
- **Custom Utility Modules:** Reusable internal libraries for safe input parsing, string manipulation, and date/time calculations (due dates, return windows, overdue tracking).
- **Data Persistence:** File-handling routines for loading and saving records between sessions.
- **Memory & State Safety:** Direct management of dynamic memory with strict boundary checks to avoid runtime crashes.

---

## Core System Capabilities

1. **Book Management**
   - Add, update, search, and archive books.
   - Filter by ID, Title, Author, or ISBN.
   - Real-time tracking of available vs. borrowed copies.

2. **Member Operations**
   - Register library members and maintain account status.
   - Track current active loans and individual borrowing history.

3. **Borrow / Return Flow**
   - Process book checkouts with automated due-date calculations.
   - Process returns, flag overdue accounts, and compute duration logs.

---

## Project Structure

