# Code Completion and Submission Plan

Updated **3 December 2026**. This week, finish code and testing. **Record the demo next week. The weekly report is still required this week.** Check the course announcement for the official submission deadline and ZIP name.

## Current status

| Part | Status |
| --- | --- |
| Required features | All implemented: setup records, transactions, Dashboard, monthly rules, binary storage, and five reports. |
| GitHub main | `f0ef57e`, checked on 3 December. PRs #33, #34, and #35 merged the UI, Statistics overflow checks, and Dashboard/report-error fixes. |
| Khôi's code | Completed and merged through PR #35. Next work is final integration checks and the weekly report. |
| Latest checks | All eight C++ test programs passed. The new Dashboard suite has 12 check groups. Dashboard, Integration, and 16 CLI scenarios also passed with undefined-behavior checking. |
| Remaining defect | Saved generated transactions can disagree with their monthly rule. Tuấn now leads the remaining code fix; Minh reviews Storage and Hoàng Anh checks record validity. |
| Video and final package | Shared script prepared. Record and assemble the final submission next week, after code is stable. |

## Khôi — Dashboard and integration

**Files:** `Dashboard.h`, `Dashboard.cpp`, `main.cpp`, `test_dashboard.cpp`, and `test_integration.cpp` inside `PersonalFinanceManager/`.

- Implemented and merged: check wallet and combined balances before arithmetic can overflow. Failed calculations return false and clear the output; the screen shows `balance limit exceeded`.
- Implemented and merged: report errors explain that totals exceed the supported range. The wallet report checks its combined total before displaying rows.
- Next: after Tuấn's remaining fixes are merged, rerun all tests and the main CLI workflows on the agreed main revision.
- Combine this week's Weekly Report, AI Usage Declaration, and Git Commit Log Total.

**Hand over:** the PR, test results, and a short explanation of the changed Dashboard interface. Balance functions now return `bool` and receive an output reference, like the existing report and record APIs.

## Tuấn — Finish the remaining code and tests

**Already done:** all five reports and the Statistics overflow fix in merged PR #34. The items below are the remaining code tasks, reassigned to Tuấn on 3 December.

Start a new branch from the latest main, including PR #35. Do not continue from the old Statistics branch without updating it.

### Task 1: complete Statistics boundary tests

**Files:** `tests/test_statistics.cpp`; change `src/Statistics.cpp` only if a test exposes a defect.

1. Add a separate expense-only overflow case. In PR #34's mixed fixture, range/year/wallet calculations stop at income overflow before reaching the overflowing expenses.
2. Check a total exactly equal to the signed 64-bit maximum: it must succeed.
3. Check that failure clears previously populated report output.

**Done when:** the new cases and all existing Statistics tests pass. Commit these regression tests as one completed task.

### Task 2: fix saved recurring-record consistency

**Files:** `src/Storage.cpp` and `tests/test_storage.cpp`. Minh reviews the Storage changes; Hoàng Anh reviews consistency with Transactions.

1. Check that each generated transaction agrees with its rule: kind, wallet, source/category, amount, occurrence year/month, and expected date.
2. Respect start/end dates and shorter-month behavior. For example, a day-31 rule generates on 28 February 2026.
3. Reject inconsistent records during saving and loading. Keep valid data and the previous good save safe when an operation fails. Reuse the existing data structures, date helpers, and binary format.
4. Test wrong amounts, wrong dates/months, mismatched references, and a valid month-end record. Verify that valid saved rules still generate once per month after restarting.

**Done when:** invalid records are rejected, valid records survive save/load, and all eight C++ test programs pass. Commit the fix and its tests as a separate completed task, then open a PR.

**Hand over to Khôi:** commit/PR links, the reproduced bug, expected and actual results, test evidence, a short work summary, and the AI declaration. Keep the work under the account of the member who actually performs it.

## Minh — Review Storage and verify persistence

Minh remains the author and module owner of the existing DynamicArray/Storage implementation. Tuấn now leads the remaining Storage code fix.

1. Explain the existing validation and binary format to Tuấn as needed.
2. Review Tuấn's changes: invalid records must be rejected without damaging valid saves or changing the format unnecessarily.
3. Run save/load, failed-save recovery, corrupted-file, and restart checks. Check Windows file replacement if available.
4. Send the review result and test evidence. Help test the final submission package next week.

**Hand over:** review comments, the revision tested, actual results, and evidence links. If another code defect is found, agree with Tuấn on the owner before changing the same files.

## Hoàng Anh — Setup and transaction regression checks

**Files:** review `src/MasterData.cpp`, `src/Transactions.cpp`, their tests, and the related CLI paths.

1. Test add/edit/delete for wallets, sources, and categories through the new UI.
2. Rename a source/category used by a transaction; confirm the transaction list displays the new name.
3. Confirm referenced records cannot be deleted and record numbers remain correct after deletion and reloading.
4. Test income/expense entry, missing record numbers, invalid amounts/dates, and cancellation. Confirm rejected or cancelled input creates no extra transaction.
5. Review Tuấn's consistency checks against the existing transaction rules. Report reproduced defects to Tuấn so remaining code changes stay coordinated; discuss any necessary changes to Master Data or Transactions before implementing them.

**Hand over:** a test-results note with revision, steps, expected result, actual result, and evidence links. Include a PR if code or tests change. Keep screenshots and notes in this week's Drive folder.

## When the code is ready

- PR #35 has merged the Dashboard fix. Tuấn’s remaining Statistics tests and Storage fix are reviewed and merged into main.
- All C++ test programs pass on that main revision. There are currently eight; update this count if another suite is added.
- Manual checks pass for setup, transactions, five reports, save/load, invalid input, and recurring duplicate prevention.
- README and User Guide match the final behavior. Record any unresolved limitations accurately.

Avoid unrelated new features while completing these tasks. Record the final revision used for tests and next week's demo.

## This week's report

Everyone sends Khôi their work summary, commit/PR links, actual test results, evidence links, and AI declaration.

Prepare the same three files using the previous template:

- **Weekly Report.md:** completed code/review/testing work, remaining issues, and next week's recording plan.
- **AI Usage Declaration.md:** all four members' actual AI use for this reporting period.
- **Git Commit Log Total.md:** cumulative history and per-member logs, mapping GitHub usernames to student IDs and full names. Distinguish local/open-PR work from merged code.

Keep the instructor-required readable versions alongside the Markdown files; the group's current workflow uses Markdown plus PDF. Confirm the practical WeekID for the package name. Previous weekly submissions remain historical records.

## Next week: demo and final submission

Each member prepares and verifies their module's demo content; one person can operate and narrate the shared video. Upload to YouTube and check the submitted link.

Complete the Final Report and Work Division, then assemble source, headers, build instructions, tests/Makefile, documents, and demo links. Exclude `.git`, generated executables, personal save data, and duplicate archives from the submission copy. Khôi and Minh extract the final ZIP elsewhere and check that it builds and runs from the supplied instructions.
