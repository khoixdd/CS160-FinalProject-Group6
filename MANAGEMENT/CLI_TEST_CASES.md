# Try the Application — CLI Checks

Use a separate practice folder, not personal save data. Follow [User Guide](../USER_GUIDE.md) for the worked example and new menu numbers.

## Automated C++ tests

From `PersonalFinanceManager/`:

```bash
make
make test
```

Exit code `0` means success. Integration uses `build/integration_test.bin`, refuses to overwrite an existing test file, and removes it after testing. Run one copy at a time.

## Manual CLI checks

These are instructions for a tester. Record the revision, expected result, actual result, and screenshot when running them.

Prepare Cash with opening balance **2000**, Salary, and Food. Use **2026-11-20** for the example income **1000** and expense **200**. All amounts are whole VND.

| Case | Steps | Expected result |
| --- | --- | --- |
| Empty Dashboard | Start with no save file. | Zero balance and a short path to add the first wallet. |
| Invalid menu input | Enter `abc`, `12abc`, blank, then `99`. Finish with a valid choice. | Short errors; the same prompt accepts another answer. |
| Setup | Add records through 5 > list > 1. Open each list through 5 again. | Names and assigned numbers appear. Successful actions return to Dashboard. |
| Blank name | Try an empty or spaces-only name, then Cash. | Name is asked again; only Cash is added. |
| Missing setup | Choose 1 with no wallet. Then add a wallet and try Income with no source. | A short message identifies the setup path; no transaction is created. |
| Transactions | Choose 1, add the example income and expense, then choose 2. | Named records appear; Dashboard balance is 2800. |
| Invalid record number | Enter a missing wallet/source/category number, then a valid one. | Same selection is asked again before the remaining form fields. |
| Invalid amount/date | Try amount `0`, `-1`, `1,000`, and invalid date `2026-02-30`, then valid values. | Invalid fields are asked again. Exactly one valid transaction is added. |
| Cancel a form | Enter `/back` at Name, Amount, Note, or Date in separate attempts. | Return to Dashboard without creating a partial record or transaction. |
| Back from lists/menus | Enter 0 in Setup, Reports, Monthly, an action menu, or a record selection. | Return to Dashboard; no data changes. |
| Rename and protected delete | Rename Salary through 5 > 2 > 2. List transactions; try deleting Cash. | New source name appears. Referenced wallet is kept. |
| Delete confirmation | Create an unused category. Choose Delete, then 0; repeat and confirm 1. | First attempt keeps it; second removes it. |
| Date-range report | Choose 3 > 1 for the example date. Then try reversed endpoints and correct them. | Income 1000, expense 200, net 800. Reversed endpoints are asked again. |
| Wallet report | Choose 3 > 2 for the example date. | Cash income 1000, expense 200; matching totals. |
| Yearly summary | Choose 3 > 3. Enter count 3 and years 2025, 2026, 2026. | Selected years are 2025 and 2026; totals 1000/200/800. |
| Source/category reports | Choose 3 > 4, then 3 > 5, with count 1 and year 2026. | Salary income 1000 and Food expense 200, with totals. |
| Invalid and empty years | Try count 0, year 0, year 10000, nonnumeric input, then valid input. Also report a year with no activity. | Invalid fields can be corrected; an empty year shows zero totals. `/back` cancels. |
| Save/load | Choose 0, reopen from the same folder, view transactions and reports. | Same records, 2800 balance, and report results. |
| Monthly dates | Choose 4 > 1. Try an impossible end date and an end before the start, then leave End blank. | End is asked again; the valid rule is added once. |
| Recurring restart | Add income rule 100, starting on the first day of the current month. Reopen twice. | First restart gives 2900 and one generated entry; second remains 2900 with no duplicate. |
| Corrupt file | In an isolated folder, replace the save file with invalid bytes and start. | Load error; file is not overwritten. |
| Save failure | In an isolated folder, create a regular file named `data`. Add a wallet, then choose 0. | Save fails, Not saved appears, and the app stays open. Remove the blocking file in another terminal; choose 6, then 0. Data saves and exit succeeds. |
| End of input | Close input while a form is incomplete. | Partial form is discarded; existing completed data is saved. Failure to save gives a nonzero exit code. |
| Wallet overflow | In a new practice file, create a wallet with opening 0 and an income source. Add incomes 9223372036854775797 and 20. | Dashboard shows `balance limit exceeded`. Reports covering both entries show `Report total exceeds supported range.` Reopening remains safe. |
| Combined wallet overflow | Use two wallets with opening 0. Put income 9223372036854775797 in one and 20 in the other. Run the wallet report over both dates. | Each wallet balance remains valid; the Dashboard total shows a limit error. The wallet report reports the limit before printing partial rows or totals. |
| Expense underflow | Create a wallet with opening -9223372036854775798, add a category, and enter expense 20. | Dashboard reports the balance limit; a report for that transaction still correctly shows expense 20 and net -20. |
