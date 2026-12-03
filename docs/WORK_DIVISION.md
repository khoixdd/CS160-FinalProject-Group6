# Work Division — Group 06

**Project:** Personal Finance Manager<br>
**Updated:** 3 December 2026

## Members and Responsibilities

| Student ID | Full Name | GitHub | Main Contribution |
| --- | --- | --- | --- |
| 24125034 | Đặng Trần Tuấn Khôi | [khoixdd](https://github.com/khoixdd) | CLI, input/date helpers, Dashboard, monthly rules, module integration, documentation, and package preparation |
| 26125007 | Trương Công Hoàng Anh | [chivasapcs](https://github.com/chivasapcs) | Master Data and Transactions, record validation, IDs, and module tests |
| 26125086 | Lê Anh Tuấn | [latuan2633](https://github.com/latuan2633) | Five reports, arithmetic limits, Statistics tests, and final saved recurring-record validation/tests |
| 26125050 | Nguyễn Lê Anh Minh | [anhminh2110](https://github.com/anhminh2110) | Custom DynamicArray, binary Storage, save/load validation, recovery, and module tests |

## Main Files

Paths below start inside `PersonalFinanceManager/`.

| Member | Implementation | Related Tests |
| --- | --- | --- |
| Khôi | `src/main.cpp`, `InputUtils.cpp`, `DateUtils.cpp`, `Dashboard.cpp`, `Recurring.cpp` | `test_dashboard.cpp`, `test_recurring.cpp`, `test_integration.cpp` |
| Hoàng Anh | `src/MasterData.cpp`, `src/Transactions.cpp` | `test_master_data.cpp`, `test_transactions.cpp` |
| Tuấn | `src/Statistics.cpp`; final recurring consistency checks in `src/Storage.cpp` | `test_statistics.cpp`; additional cases in `test_storage.cpp` |
| Minh | `include/DynamicArray.h`, `src/Storage.cpp` | `test_dynamic_array.cpp`, `test_storage.cpp` |

File ownership describes the main responsibility, not exclusive authorship. Commit history records individual changes. In the final week, the group reassigned the remaining Statistics tests and Storage consistency work to Tuấn. Khôi then corrected the month-end Storage test fixture in `1761ad6` and ran the final integration/package checks.

## Collaboration

- **GitHub:** individual accounts, feature/fix branches, commits, pull requests, and merges.
- **Google Drive:** weekly AI declarations, screenshots, test recordings, and reporting evidence.
- **Markdown documents:** shared requirements, coding guidance, work plans, and test instructions.

Each member tests their module and supplies their own work summary and AI declaration. Khôi combines the weekly material and connects the modules. A commit count is one record of contribution; tests, reviews, and evidence also matter.

## Final Handover

| Member | Remaining Submission Work |
| --- | --- |
| Khôi | Combine confirmed weekly inputs, export reports, coordinate the shared video, add the YouTube link, and verify the final upload package/name. |
| Hoàng Anh | Confirm setup/transaction evidence and prepare that part of the shared demonstration. |
| Tuấn | Confirm Statistics/Storage test evidence and prepare the five-report explanation. |
| Minh | Check a fresh Windows build/save/reopen when available; help verify the extracted package. |

The code and Linux checks are complete on the revision in [Validation Results](VALIDATION.md). Video recording and final submission steps are tracked in [Submission Checklist](SUBMISSION_CHECKLIST.md).
