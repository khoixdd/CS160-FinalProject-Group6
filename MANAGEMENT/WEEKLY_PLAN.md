# Code Completion and Submission Plan

Updated **2 December 2026**. This week, finish code and testing. **Record the demo next week. The weekly report is still required this week.** Check the course announcement for the official submission deadline and ZIP name.

## Current status

| Part | Status |
| --- | --- |
| Required features | All implemented: setup records, transactions, Dashboard, monthly rules, binary storage, and five reports. |
| GitHub main | `59f8154`. PR #33 merged the simplified UI; PR #34 merged the Statistics overflow fix. |
| Khôi's current branch | `fix/W5-A-dashboard-overflow`, based on main. Dashboard overflow checks, clear report errors, and tests are implemented locally; not committed or merged yet. |
| Latest checks | All eight C++ test programs passed. The new Dashboard suite has 12 check groups. Dashboard, Integration, and 16 CLI scenarios also passed with undefined-behavior checking. |
| Remaining defect | Saved generated transactions can disagree with their monthly rule. Minh is the primary owner of this Storage fix. |
| Video and final package | Shared script prepared. Record and assemble the final submission next week, after code is stable. |

## Khôi — Dashboard and integration

**Files:** `Dashboard.h`, `Dashboard.cpp`, `main.cpp`, `test_dashboard.cpp`, and `test_integration.cpp` inside `PersonalFinanceManager/`.

- Completed locally: check wallet and combined balances before arithmetic can overflow. Failed calculations return false and clear the output; the screen shows `balance limit exceeded`.
- Completed locally: report errors explain that totals exceed the supported range. The wallet report checks its combined total before displaying rows.
- Next: commit these changes, request review, and merge after approval. After Minh's fix is merged, rerun all tests and the main CLI workflows on the agreed main revision.
- Combine this week's Weekly Report, AI Usage Declaration, and Git Commit Log Total.

**Hand over:** the PR, test results, and a short explanation of the changed Dashboard interface. Balance functions now return `bool` and receive an output reference, like the existing report and record APIs.

## Tuấn — Statistics regression tests

**Files:** `Statistics.cpp` and `tests/test_statistics.cpp`. PR #34 is already merged; the five reports are implemented.

1. Add a separate expense-only overflow case. In PR #34's mixed fixture, the range/year/wallet calculations stop at income overflow before reaching the overflowing expenses.
2. Check a total exactly equal to the signed 64-bit maximum: it must succeed.
3. Check that failure clears previously populated report output.
4. Review Khôi's Dashboard fix so reports and balances handle limits consistently. Change Statistics implementation only if a test exposes a defect.

**Hand over:** the Statistics test commit/PR, actual results, and a short work summary. Tuấn is not responsible for writing the five reports again or leading the Storage implementation.

## Minh — Fix saved recurring-record consistency

**Files:** `src/Storage.cpp` and `tests/test_storage.cpp`. Minh is the primary owner; Hoàng Anh helps review record validity and Khôi checks the restart behavior.

1. Check that a generated transaction agrees with its rule: kind, wallet, source/category, amount, occurrence year/month, and expected date.
2. Respect the start/end dates and shorter-month behavior. For example, a day-31 rule generates on 28 February 2026.
3. Reject inconsistent records during saving and loading. Keep valid data and the previous good save safe when an operation fails.
4. Add tests for a wrong amount, wrong date/month, mismatched references, and a valid month-end record. Verify that a valid saved rule still generates once per month after restarting.
5. Check the final build and file replacement on Windows if available.

**Hand over:** the Storage fix PR and test results showing both invalid records rejected and valid records preserved.

## Hoàng Anh — Setup and transaction regression checks

**Files:** review `src/MasterData.cpp`, `src/Transactions.cpp`, their tests, and the related CLI paths.

1. Test add/edit/delete for wallets, sources, and categories through the new UI.
2. Rename a source/category used by a transaction; confirm the transaction list displays the new name.
3. Confirm referenced records cannot be deleted and record numbers remain correct after deletion and reloading.
4. Test income/expense entry, missing record numbers, invalid amounts/dates, and cancellation. Confirm rejected or cancelled input creates no extra transaction.
5. Review Minh's consistency checks against the existing transaction rules. If a reproduced defect belongs to Master Data or Transactions, fix it and add a regression test.

**Hand over:** a test-results note with revision, steps, expected result, actual result, and evidence links. Include a PR if code or tests change. Keep screenshots and notes in this week's Drive folder.

## When the code is ready

- The Dashboard fix and Storage fix are reviewed and merged into main.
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

Use the [shared demo script](DEMO_SCRIPT.md). Each member prepares and verifies their module's content; one person can operate and narrate the video. Upload to YouTube and check the submitted link.

Complete the Final Report and Work Division, then assemble source, headers, build instructions, tests/Makefile, documents, and demo links. Exclude `.git`, generated executables, personal save data, and duplicate archives from the submission copy. Khôi and Minh extract the final ZIP elsewhere and check that it builds and runs from the supplied instructions.
