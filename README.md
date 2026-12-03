# Personal Finance Manager — CS160 Group 06 Final Project

**Course**: CS160 — Introduction to Programming<br>
**Language**: C++17 | **Interface**: Console (CLI)<br>
**Data Storage**: Binary files using `<fstream>`<br>
**GitHub Repository**: [CS160-FinalProject-Group6](https://github.com/khoixdd/CS160-FinalProject-Group6)

Personal Finance Manager is a console application for recording income and expenses, managing wallets, scheduling monthly transactions, and viewing financial reports. Records are saved locally and loaded when the application starts.

---

## Project Contents

| Location | Content |
| --- | --- |
| `PersonalFinanceManager/src/` | Application entry point and module implementations |
| `PersonalFinanceManager/include/` | Data models, module interfaces, and custom dynamic array |
| `PersonalFinanceManager/tests/` | Module and integration tests |
| `PersonalFinanceManager/Makefile` | Linux build and test commands |
| [User Guide](USER_GUIDE.md) | Usage instructions and worked examples |
| [Final Report](docs/FINAL_REPORT.md) | Requirements, design, implementation, testing, and limitations |
| [Work Division](docs/WORK_DIVISION.md) | Member responsibilities and collaboration tools |
| `MANAGEMENT/` | Architecture, requirements, and test documentation |

---

## How to Build & Run

### System Requirements

- **C++ compiler**: g++ with C++17 support, including `<filesystem>`.
- **Linux**: GNU Make.
- **Windows**: MinGW-w64 with g++ available in the command line.
- **Dependencies**: C++ standard library; no third-party application libraries.

Start from the repository root. Each command block below enters the application directory before building.

### Windows Build Instructions

Open **Command Prompt**:

```cmd
cd PersonalFinanceManager

g++ -std=c++17 -Iinclude ^
  src\main.cpp src\Dashboard.cpp src\DateUtils.cpp src\InputUtils.cpp ^
  src\MasterData.cpp src\Recurring.cpp src\Statistics.cpp ^
  src\Storage.cpp src\Transactions.cpp -o pfm.exe

pfm.exe
```

### Linux Build Instructions

Open a terminal:

```bash
cd PersonalFinanceManager

# Build
make

# Run
./build/pfm
```

### Run Tests — Linux

From `PersonalFinanceManager/`:

```bash
make test
```

The test programs cover Dashboard, DynamicArray, Master Data, Transactions, Statistics, Recurring, Storage, and Integration. The Makefile keeps assertions enabled for suites that use `assert`.

---

## Controls

Enter a menu number and press **Enter**.

### Main Menu

| Option | Action |
| --- | --- |
| **1** | Add income or expense |
| **2** | View transactions |
| **3** | Open financial reports |
| **4** | Add or view monthly transactions |
| **5** | Manage wallets, income sources, and expense categories |
| **6** | Save or retry a failed save |
| **0** | Save and exit |

### Input Format

| Input | Format / Example |
| --- | --- |
| Date | `YYYY-MM-DD`, e.g. `2026-11-20` |
| Transaction amount | Positive whole VND, e.g. `1000` |
| Record selection | The wallet, source, or category number shown in the list |
| Return from a submenu | `0` |
| Cancel a form | `/back` |
| Optional note or rule end date | Press **Enter** to leave blank |

---

## Application Features

### Dashboard & Record Management

- **Dashboard**: Displays each wallet's balance, the combined balance, and the navigation menu.
- **Wallets, sources, and categories**: Add, edit, and delete records. Records referenced by transactions or monthly rules cannot be deleted.
- **Income and expenses**: Record the date, amount, wallet, source/category, and optional note. Transaction lists display record names.
- **Navigation**: Completed actions return to the Dashboard. Invalid input can be corrected at the same prompt.

### Monthly Transactions

Configure an income or expense rule with a required start date and optional end date. On startup, the application creates entries due in the current month and checks saved occurrences to prevent duplicates.

The start date determines the monthly day. A day-31 rule uses the last valid day of a shorter month. Missed months are not backfilled.

### Financial Reports

| Report | Selection | Output |
| --- | --- | --- |
| Date-range summary | From and To dates | Total income, total expense, and net income |
| Wallet breakdown | From and To dates | Income and expense for each wallet |
| Yearly summary | One or more years | Total income, total expense, and net income |
| Income by source | One or more years | Income per source and combined total |
| Expense by category | One or more years | Expense per category and combined total |

Both endpoints are included in date ranges. Repeated years are counted once. Opening balances are included in Dashboard balances and excluded from report income.

---

## Getting Started

1. Choose **5 > 1 > 1** to add a wallet, such as **Cash**, with an opening balance.
2. Choose **5 > 2 > 1** to add an income source, such as **Salary**.
3. Choose **5 > 3 > 1** to add an expense category, such as **Food**.
4. Choose **1** to record income or an expense, then **2** to view the record.
5. Choose **3** to view a report or **4** to configure monthly transactions.

`5 > 1 > 1` means select option **5**, then **1**, then **1**. See the [User Guide](USER_GUIDE.md) for sample inputs and expected balances.

### Saving & Reopening

- **Save location**: `data/finance.bin`, relative to the directory where the application runs. Reopen from the same directory to load the same records.
- **Automatic saving**: Changes are saved after successful record operations and before exit.
- **Save failure**: Changes remain in memory. Restore access to the save location and choose **6** to retry.
- **Load failure**: The application stops without overwriting the file. Restore a valid backup before reopening.

---

## Team Members

| Student ID | Name | Responsibility |
| --- | --- | --- |
| 24125034 | Đặng Trần Tuấn Khôi | CLI, input/date helpers, Dashboard, recurring transactions, and integration |
| 26125007 | Trương Công Hoàng Anh | Master Data, Transactions, and record validation |
| 26125086 | Lê Anh Tuấn | Five financial reports, arithmetic checks, and recurring-record validation |
| 26125050 | Nguyễn Lê Anh Minh | Custom DynamicArray, binary storage, and save/load recovery |

See [Work Division](docs/WORK_DIVISION.md) for file responsibilities and collaboration details.

---

## Implementation Overview

| Component | Approach |
| --- | --- |
| Data models | Structs for wallets, sources, categories, transactions, rules, and dates |
| Record lists | Custom dynamic arrays using pointers, `new[]`, and `delete[]`; no STL collection containers |
| References | Store record IDs and look up the current names when displaying records |
| Money | Signed 64-bit integers in whole VND, with checked arithmetic |
| Persistence | Field-by-field binary serialization using `<fstream>` |
| Validation | Check dates, amounts, IDs, references, counters, and recurring-record consistency |

For design details, see [Architecture](MANAGEMENT/ARCHITECTURE.md). For test coverage and recorded results, see [Test Plan](MANAGEMENT/TEST_PLAN.md) and [Validation Results](docs/VALIDATION.md).
