# Start Here — Group 06

This guide is for our first group C++ project. Read your own section first, then [Coding Guide](CODING_RULES.md). You do not need to understand every module before starting your task.

The README summarizes the project and build steps. The User Guide explains the application in detail. These management documents explain how we build it together.

**Status, 3 December 2026:** All five reports and their CLI screens are implemented. PRs #33, #34, and #35 merged the UI, Statistics overflow fix, and Khôi's Dashboard/report-error fixes. Tuấn now leads the remaining Statistics tests and Storage consistency fix. Minh and Hoàng Anh review and test; Khôi checks final integration. This week's report is still required; video recording is next week. See [Weekly Plan](WEEKLY_PLAN.md) for exact steps and handovers.

## Who does what?

All code paths below start inside `PersonalFinanceManager/`.

| Member | Main work | Main source files |
|---|---|---|
| Đặng Trần Tuấn Khôi — 24125034 | Menus, input, Dashboard, recurring transactions, connecting modules | `main.cpp`, `InputUtils.cpp`, `DateUtils.cpp`, `Dashboard.cpp`, `Recurring.cpp` |
| Trương Công Hoàng Anh — 26125007 | Wallets, income sources, expense categories, income and expense records | `MasterData.cpp`, `Transactions.cpp` |
| Lê Anh Tuấn — 26125086 | Calculate the five required reports | `Statistics.cpp` |
| Nguyễn Lê Anh Minh — 26125050 | Dynamic arrays and binary file reading/writing | `include/DynamicArray.h`, `src/Storage.cpp` |

Each person also writes tests for their own functions. Khôi writes tests that check several modules together. Minh helps investigate memory and storage problems; he is not responsible for fixing everyone's code.

## Khôi: connect the application

Read `Models.h` and `AppState.h`, then follow `main.cpp` from the bottom.

- Read input, call the correct module, show the result, and return to the Dashboard.
- Use Hoàng Anh's functions to create records. Do not write the same record-creation logic again in a menu function.
- Use Tuấn's functions for report totals and Minh's functions for save/load.
- Load saved data before checking recurring rules. Save new transactions before showing the Dashboard.
- A monthly rule needs a valid wallet, source/category, amount, and start date. Check the saved rule ID, year, and month before adding an occurrence.

**Next work:** the Dashboard overflow fix and clear report failure messages are merged through PR #35. Rerun the main workflows after Tuấn's remaining fixes are merged and combine this week's report. Prepare the final submission and shared video next week.

The Dashboard calculation functions now return `bool` and use an output reference. On failure the output is zeroed, but the UI displays a limit message rather than showing zero as a valid balance. All existing project callers have been updated.

**Example:** the user enters a date and an amount; the screen calls `addIncome(...)`; if it succeeds, save and show the Dashboard. The screen should not calculate source totals or write binary fields itself.

## Hoàng Anh: keep records valid

Start with `MasterData.h` and `Transactions.h`. A `.h` file lists the functions other members can call; the matching `.cpp` contains their code.

For a record operation:

1. Check the input and look up the required IDs.
2. If something is invalid, return `false` before adding a record.
3. Create the record and add it to the correct dynamic array.
4. Update the next-ID counter only after insertion succeeds.
5. Test both valid input and invalid input.

A transaction stores IDs. For example, it stores source ID `1`; the screen looks up source `1` and displays its current name. Renaming a source should not require rewriting old transactions.

**Next work:** `listTransactions()` is implemented and used by the CLI. Test the setup and transaction screens, rename and protected-delete behavior, and record IDs. Review Tuấn's recurring-record fix against the existing transaction rules. Send failures to Tuấn and agree on an owner before changing the same files.

**Give Khôi:** the function name, an example call, whether it can return `false`, and the actual test result.

## Anh Tuấn: maintain the five reports

Start with the working `summarizeRange()` in `Statistics.cpp`. It shows the basic approach: start totals at zero, loop through transactions, select matching records, then add amounts.

The additional report functions below are already implemented and connected to the CLI:

1. `summarizeByWallet`: for each wallet, loop through matching transactions within the dates.
2. `summarizeYears`: include a transaction if its year appears in the selected years. Repeated input years must not make one transaction count twice.
3. `incomeBySource`: for each source, total matching income in the selected years.
4. `expenseByCategory`: for each category, total matching expenses in the selected years.

Use ordinary loops, conditions, and the existing result structs. Two clear loops are fine for our project; do not replace them with unfamiliar code just to make the solution shorter.

Reports read AppState but do not change it. Opening balances do not count as income. Keep IDs in result rows; Khôi can look up the names when displaying them.

**Example:** Cash has income 1000 and expense 350 in a selected period. The wallet report should return those two amounts, not the wallet's current balance.

**Next work:** PR #34 is merged. Add separate expense-overflow and exact-limit regression cases, and check clearing populated output on failure. Tuấn also leads the remaining saved recurring-record consistency fix in `Storage.cpp` and its tests. Start from current main; ask Minh to review Storage and Hoàng Anh to review record validity. Send this week's work summary and test results; prepare demo content next week.

**Give Khôi after each fix:** the changed function, input that reproduced the problem, expected and actual results, and the commit. Discuss any interface changes before applying them.

## Anh Minh: store and restore the same data

Read `DynamicArray.h`, then `Storage.h` and `Storage.cpp`.

For the array, understand the pointer, size, and capacity. When it is full, allocate a larger array, copy/move the items, and release the old array. Copying an owning array must not leave two arrays deleting the same memory.

For storage, take one record type at a time:

1. Write each field in a fixed order.
2. Read the same fields in the same order.
3. For a string, write its length and then its characters.
4. Check that the requested bytes were actually read.
5. Save a sample state, load it, and compare the values.

Do not save an entire struct containing `std::string` by writing its raw memory. That memory includes implementation details rather than just the text.

**Next work:** review Tuấn's remaining Storage consistency fix and help explain the existing format and validation. Verify save/load, failed-save recovery, corrupted files, restart behavior, and Windows file replacement if available. Send review/test evidence and help check the final package next week.

**Give Khôi:** the meaning of each `LoadStatus`, how to recognize save failure, and any platform limitation you actually find.

## A small task is enough for one commit

For example: “Reject an inconsistent saved recurring transaction and add a test.” Finish and verify that fix before starting another task. Ask for review while the change is still small.

A helpful handoff looks like this:

```text
Task: saved recurring-record validation
Changed files: list the files changed
Test: describe the invalid saved record
Expected: reject the record without changing the existing state
Actual: record the real test result
Need: review from the affected module owner
```

Suggested review partners: Hoàng Anh reviews Khôi; Tuấn reviews Hoàng Anh; Minh reviews Tuấn; Khôi reviews Minh. This is a working suggestion for the group to agree on.

If stuck, send the function name, the input, the expected result, and the actual output or compiler error. Ask while the task is still small.

## Which document do I need?

- [Weekly Plan](WEEKLY_PLAN.md): what to do next and suggested dates.
- [Coding Guide](CODING_RULES.md): simple code, tests, and Git steps.
- [Project Structure](ARCHITECTURE.md): how data and modules connect.
- [Requirements](REQUIREMENTS.md): what the assignment asks us to deliver.
- [Test Plan](TEST_PLAN.md): expected results for the 32 checks.
- [CLI Checks](CLI_TEST_CASES.md): steps to try the application manually.
- [Team Choices](DECISIONS.md): choices the assignment leaves to us.
