# Personal Finance Manager

## Final Project Report

**Course:** CS160 — Introduction to Programming<br>
**Group:** 06<br>
**Prepared:** 3 December 2026<br>
**Repository:** [CS160-FinalProject-Group6](https://github.com/khoixdd/CS160-FinalProject-Group6)

| Student ID | Full Name |
| --- | --- |
| 24125034 | Đặng Trần Tuấn Khôi |
| 26125007 | Trương Công Hoàng Anh |
| 26125086 | Lê Anh Tuấn |
| 26125050 | Nguyễn Lê Anh Minh |

## 1. Project Overview

Personal Finance Manager is a C++ console application for recording income and expenses across several wallets. It provides monthly transactions, financial reports, and local binary storage. The project applies functions, structs, pointers, manual dynamic arrays, and file handling to a complete application.

Users select numbered menu options. Short prompts, input retries, and `/back` cancellation help them complete a task and return to the Dashboard.

## 2. Requirements and Implemented Features

The requirements come from the original project assignment. Opening balances, whole VND, and last-day handling for shorter months are team implementation choices.

| Requirement | Implementation | Main Verification |
| --- | --- | --- |
| Income and expense records | Date, wallet, source/category, positive amount, and description. Store IDs and display current names. | Transactions, Integration, CLI checks |
| Monthly rules | Income or expense with a required start date and optional end date. | Recurring and Storage tests |
| Startup generation | Add due entries for the current month; save the rule/year/month to prevent duplicates. | Recurring, Integration, and two CLI restarts |
| Master data | Add, edit, and delete wallets, income sources, and expense categories. Keep referenced records. | Master Data and CLI checks |
| Date-range report | Income, expense, and net income within inclusive dates. | Statistics and Integration |
| Wallet report | Income and expense for each wallet within inclusive dates. | Statistics and Integration |
| Annual overview | Income, expense, and net income for one or several years. | Statistics and Integration |
| Annual income breakdown | Income by source and combined total for selected years. | Statistics and Integration |
| Annual expense breakdown | Expenses by category and combined total for selected years. | Statistics and Integration |
| Persistence | Binary storage through `<fstream>`, with automatic loading and saving. | Storage and Integration |
| Dashboard and navigation | Individual/combined balances, menu access, and return after completed actions. | Dashboard and CLI checks |
| Required data structures | Custom dynamic arrays using pointers, `new[]`, and `delete[]`; no STL collection containers. | DynamicArray tests and source review |

## 3. Design

`AppState` contains five lists and the next ID for each record type. `Models.h` defines `Wallet`, `IncomeSource`, `ExpenseCategory`, `Transaction`, `RecurringRule`, and `Date`.

```text
CLI and input helpers
        |
        +-- MasterData / Transactions: validate and change records
        +-- Recurring: create due monthly records
        +-- Statistics / Dashboard: calculate and display results
        +-- Storage: save and load AppState
                           |
                    data/finance.bin

AppState uses DynamicArray for all five record lists.
```

IDs identify records independently of array positions. A transaction keeps wallet and source/category IDs. The interface looks up their current names, so renaming a source does not require rewriting transactions.

```text
Startup: Load → Generate current-month entries → Save changes → Dashboard
Action:  Read input → Validate → Perform action → Save changes → Dashboard
```

Reports read the state without changing it. A Dashboard balance includes the opening balance; report income includes recorded transactions only.

## 4. Implementation

| Location | Purpose |
| --- | --- |
| `PersonalFinanceManager/src/main.cpp` | Numbered menus, input forms, display, and module calls |
| `include/Models.h`, `include/AppState.h` | Record structures, lists, and ID counters |
| `include/DynamicArray.h` | Manual allocation, growth, copying, moving, and deletion |
| `src/MasterData.cpp`, `src/Transactions.cpp` | Record operations and validation |
| `src/Recurring.cpp`, `src/DateUtils.cpp` | Monthly generation and calendar rules |
| `src/Statistics.cpp`, `src/Dashboard.cpp` | Five reports and balances |
| `src/Storage.cpp` | Binary serialization and validation |
| `src/InputUtils.cpp` | Parsing numeric and date input |
| `tests/`, `Makefile` | Eight test programs and Linux build commands |

The application uses C++17 and standard headers including `<iostream>`, `<string>`, `<cstdint>`, `<limits>`, `<fstream>`, `<filesystem>`, and `<ctime>`. Financial values are signed 64-bit integers in whole VND. Checked arithmetic reports a limit error instead of allowing overflow.

Binary version 1 stores a `PFM1` header, version number, counters, counts, and each record's fields. Strings are stored as a length followed by their characters. Numeric fields use a fixed byte order. The application does not write raw structs containing strings or pointers.

Before accepting a state, Storage checks record sizes, IDs, references, dates, counters, and recurring metadata. A generated transaction must match its rule's amount, kind, wallet, source/category, due date, and date window. Saving writes a temporary file before replacing the previous save. Loading invalid data leaves the existing state unchanged; the CLI stops without overwriting that file.

## 5. Testing and Results

The final code correction is `1761ad6`, based on main `adbcaf9`. On 3 December 2026, a clean Linux copy built with g++ 13.3.0 and `-std=c++17 -Wall -Wextra -Wpedantic` without compiler warnings.

- All eight test programs passed: Dashboard, DynamicArray, Integration, Master Data, Recurring, Statistics, Storage, and Transactions.
- The header compile check passed.
- All eight suites also passed AddressSanitizer and UndefinedBehaviorSanitizer checks. LeakSanitizer was disabled because it cannot run under the environment's process tracing.
- Eight CLI scenarios passed, covering setup, all five reports, edit/delete rules, invalid input, cancellation, monthly entries, repeated reopening, and corrupted-file protection.

In the CLI example, the balance was 3580 VND before generating monthly entries. The first restart added income 300 and expense 50, giving 3830 VND and seven transactions. The second restart kept 3830 VND, seven transactions, and identical save-file bytes.

The final Storage test correction removes an unrelated due rule from a month-end fixture. The tested rule already has its February entry; restarting must create zero entries and leave the whole state unchanged. Application generation and storage logic were not changed by this correction.

PR #38 merged the correction and submission documents into main at `55d823b`. Subsequent cleanup removes stale comments and commented-out lines, aligns formatting, and restricts package inputs. It preserves the executable C++ tokens. The clean build, eight suites, header check, and eight CLI scenarios pass after cleanup.

See [Validation Results](VALIDATION.md) for commands, scope, and evidence. The source package is tested after extraction before handoff.

## 6. Limitations

- Data is local to the working folder; use the same folder when reopening.
- Monthly generation checks the current month only and does not backfill missed months.
- The current interface adds/lists transactions and monthly rules. Editing/deleting completed transactions or monthly rules is outside this release's scope.
- Amounts use whole VND and a finite signed 64-bit range. Reports outside that range show an error.
- Binary version 1 has no encryption, cloud synchronization, or multi-user support.
- A fresh Windows run is still needed to confirm this release on Windows, particularly replacement of existing save files. Linux verification does not establish Windows results.

No unresolved code defect was found in the completed checks. This describes the tested scope, rather than a guarantee for every possible input or platform.

## 7. Future Improvements

Possible later work includes a guided first-run setup, transaction search/filtering, export to CSV, backup management, and carefully designed edit/delete operations for recurring data. These are outside the required submission scope.

## 8. Submission References

- [Build and run instructions](../README.md)
- [User Guide](../USER_GUIDE.md)
- [Work Division](WORK_DIVISION.md)
- [Submission Checklist](SUBMISSION_CHECKLIST.md)
- **YouTube demonstration:** pending recording; add the verified link before final submission.

Weekly reports, AI declarations, commit logs, screenshots, and test recordings are maintained separately from the clean source package. Evidence is organized by member and week in the [shared Drive folder](https://drive.google.com/drive/folders/1M9YHaMxMvez4-SV4lKZKajNI0tT8Hq7Y?usp=sharing).
