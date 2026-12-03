# Personal Finance Manager — CS160 Group 06

**Course**: CS160<br>
**Language**: C++17 | **Interface**: Console (CLI)<br>
**Data Storage**: Binary files using `<fstream>`<br>
**Repository**: [CS160-FinalProject-Group6](https://github.com/khoixdd/CS160-FinalProject-Group6)<br>
**Demo Video**: Recording planned after final code checks.

Personal Finance Manager helps users record income and expenses, manage several wallets, and understand their financial activity. The project applies structs, functions, pointers, manual dynamic arrays, and file handling to a complete console application.

---

## Repository Contents

| Path | Content |
| --- | --- |
| `PersonalFinanceManager/src/` | CLI and application modules |
| `PersonalFinanceManager/include/` | Data models, dynamic array, and module interfaces |
| `PersonalFinanceManager/tests/` | Module and integration tests |
| `PersonalFinanceManager/Makefile` | Linux build and test commands |
| [USER_GUIDE.md](USER_GUIDE.md) | Step-by-step examples and expected results |
| `MANAGEMENT/` | Design notes, team responsibilities, plans, and test instructions |
| `MANAGEMENT/weekly_reports/` | Weekly reports, AI declarations, and Git commit logs |
| [Final Report](docs/FINAL_REPORT.md) | Requirements, design, implementation, testing, and limitations |
| [Work Division](docs/WORK_DIVISION.md) | Each member's actual responsibilities |
| [Submission Checklist](docs/SUBMISSION_CHECKLIST.md) | Package contents and remaining submission steps |

## Main Features

| Area | Functionality |
| --- | --- |
| **Dashboard** | Individual wallet balances, total balance, and navigation. Completed actions return here. |
| **Master Data** | Add, edit, and delete wallets, income sources, and expense categories. Referenced records cannot be deleted. |
| **Transactions** | Enter and list income/expenses with dates, amounts, wallets, sources/categories, and descriptions. |
| **Monthly Transactions** | Required start date, optional end date, and startup generation without duplicate monthly entries. |
| **Reporting** | Five reports using selected dates or years, detailed below. |
| **Persistence** | Automatically save changes and load records when reopening the application. |

### Five Financial Reports

| Report | Selection | Result |
| --- | --- | --- |
| Date range | From and To dates | Income, expense, and net income |
| By wallet | From and To dates | Income and expense for each wallet |
| Yearly summary | One or more years | Income, expense, and net income |
| Income by source | One or more years | Income per source and combined total |
| Expense by category | One or more years | Expense per category and combined total |

Report ranges include both dates. Repeated years are counted once. Wallet balances include opening balances; report income includes transactions only.

## Implementation Overview

`AppState` holds five lists: wallets, income sources, expense categories, transactions, and recurring rules. A custom `DynamicArray` manages their memory using `new[]` and `delete[]`, without STL collection containers.

Records store IDs, while the CLI displays the current names. Input handling, record management, calculations, and file storage are separate modules.

```text
Startup: Load data → Generate due monthly entries → Dashboard
Action:  Read input → Call a module → Save if changed → Dashboard
```

Amounts use signed 64-bit integers in whole VND. Data is stored in `data/finance.bin`, relative to the folder where the program runs. Reopening from that same folder loads the same records.

## How to Build and Run

### Requirements

- **g++** with C++17 support.
- **make** for the Linux commands below.

Start from the repository root.

### Linux

```bash
cd PersonalFinanceManager
make
./build/pfm
```

### Windows — Command Prompt

```cmd
cd PersonalFinanceManager
g++ -std=c++17 -Iinclude ^
  src\main.cpp src\Dashboard.cpp src\DateUtils.cpp src\InputUtils.cpp ^
  src\MasterData.cpp src\Recurring.cpp src\Statistics.cpp ^
  src\Storage.cpp src\Transactions.cpp -o pfm.exe
pfm.exe
```

## Controls and First Run

Enter a menu number and press Enter.

| Choice | Action |
| --- | --- |
| **1** | Add income / expense |
| **2** | View transactions |
| **3** | View reports |
| **4** | Add or view monthly rules |
| **5** | Manage wallets, sources, and categories |
| **6** | Save / retry saving |
| **0** | Save and exit |

Start with **5** to create a wallet, source, and category, then **1** to add a transaction. Use `YYYY-MM-DD` dates and positive whole-VND transaction amounts. Enter **0** in submenus to return, or **/back** to cancel a form. See the [User Guide](USER_GUIDE.md) for a worked example.

## Testing

From `PersonalFinanceManager/` on Linux:

```bash
make test
```

The project has **eight test programs**: Dashboard, DynamicArray, Master Data, Transactions, Statistics, Recurring, Storage, and Integration. Run tests without `-DNDEBUG`, because several suites use `assert`.

On **3 December 2026**, all eight passed in a clean Linux build without compiler warnings, after correcting the month-end Storage test fixture. CLI checks also passed for all five reports, record editing/deletion, invalid input, save/load, and recurring duplicate prevention. See [Validation Results](docs/VALIDATION.md) for the tested revision and platform limits.

## Team Members

| Role | Student ID | Name | Responsibility |
| --- | --- | --- | --- |
| A | 24125034 | Đặng Trần Tuấn Khôi | CLI, input, Dashboard, recurring transactions, and integration |
| B | 26125007 | Trương Công Hoàng Anh | Master Data and Transactions |
| C | 26125086 | Lê Anh Tuấn | Statistics and report calculations |
| D | 26125050 | Nguyễn Lê Anh Minh | DynamicArray and binary storage |

GitHub records individual contributions. See the [Team Guide](MANAGEMENT/TEAM_GUIDE.md) and [Current Plan](MANAGEMENT/WEEKLY_PLAN.md) for handovers and remaining tasks.

## Completion Status

All required features are implemented and connected to the CLI. PRs [#33](https://github.com/khoixdd/CS160-FinalProject-Group6/pull/33) through [#37](https://github.com/khoixdd/CS160-FinalProject-Group6/pull/37) include the simplified UI, checked report/Dashboard arithmetic, Statistics boundary tests, and validation of saved recurring entries.

The final test correction isolates the month-end recurring fixture and verifies that reopening leaves the saved state unchanged. Code checks are complete on the revision in [Validation Results](docs/VALIDATION.md). The final report and work division are included; the YouTube link, readable report export, and official package name must be finalized before submission.
