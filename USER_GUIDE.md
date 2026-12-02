# Personal Finance Manager User Guide

Enter a menu number, then press Enter. Use **0** to go back from a menu or record list. In a form, type **/back** to cancel. Invalid input is asked again; completed actions return to the Dashboard.

## Main menu

| Choice | Action |
| --- | --- |
| 1 | Add income or expense |
| 2 | View transactions |
| 3 | View reports |
| 4 | Add or view monthly rules |
| 5 | Manage wallets, income sources, and expense categories |
| 6 | Save / retry a failed save |
| 0 | Save and exit |

## First run: set up three records

A **wallet** holds money, an **income source** explains where money came from, and an **expense category** explains what money was spent on.

Start with an empty practice file. From the main menu, add these records one at a time:

| Record | Menu choices | Name | Opening balance |
| --- | --- | --- | --- |
| Wallet | 5 > 1 > 1 | Cash | 2000 |
| Income source | 5 > 2 > 1 | Salary | Not asked |
| Expense category | 5 > 3 > 1 | Food | Not asked |

`5 > 1 > 1` means choose **5**, then **1**, then **1**. The app assigns a number to each record. Choose numbers from the lists shown on your screen.

To edit or delete, choose **5**, select the list, then **2 Edit** or **3 Delete**. Deleting asks for confirmation. Records used by a transaction or monthly rule cannot be deleted. When editing a wallet, its opening balance is the starting amount before transactions, not its current balance.

## Add income and expense

Choose **1** once for each example below. A fresh file assigns number `1` to Cash, Salary, and Food. Use the numbers actually shown in your file.

| Prompt | Income | Expense |
| --- | --- | --- |
| Type | 1 Income | 2 Expense |
| Wallet number | 1 (Cash) | 1 (Cash) |
| Source or category number | 1 (Salary) | 1 (Food) |
| Amount | 1000 | 200 |
| Note | Test salary | Lunch |
| Date | 2026-11-20 | 2026-11-20 |

Amounts are positive whole VND: enter `1000`, not `1,000`. Dates use `YYYY-MM-DD`. Notes can be blank.

The Dashboard balance becomes **3000 VND**, then **2800 VND**. Choose **2** to see both transactions and their names.

## Reports

Choose **3**, then one report:

| Choice | Report | Input | Expected result for the example |
| --- | --- | --- | --- |
| 1 | Date range | From and To: 2026-11-20 | Income 1000, expense 200, net 800 |
| 2 | By wallet | From and To: 2026-11-20 | Cash income 1000, expense 200 |
| 3 | Yearly summary | Number of years: 1; year: 2026 | Income 1000, expense 200, net 800 |
| 4 | Income by source | Number of years: 1; year: 2026 | Salary 1000; total 1000 |
| 5 | Expense by category | Number of years: 1; year: 2026 | Food 200; total 200 |

For several years, enter the count, then each year on its own line. Repeated years count once. A year with no activity shows zero totals. Opening balances affect the Dashboard but are not report income.

If an amount calculation exceeds the supported range, the Dashboard shows `balance limit exceeded` or a report shows `Report total exceeds supported range.` The app keeps the records and does not display a wrapped or partial total. A smaller date/year selection may allow a report to be calculated.

## Monthly transactions

1. Choose **4 > 1** to add a monthly rule.
2. Choose Income or Expense, then select the wallet and source/category.
3. Enter the amount and optional note.
4. Enter a start date. Press Enter at End for no end date.
5. Choose **4 > 2** to view the rule.

Due transactions are added when you reopen the app. The start date sets the monthly day; in a shorter month, the last day is used. Reopening again in the same month does not create the same entry twice.

For a practice income rule, enter **100 VND** and use the first day of the current month as the start date. Before restarting, the example balance stays **2800 VND**. After restarting, it becomes **2900 VND**. Restart again in the same month: it stays **2900 VND**.

## Save and reopen

Changes save automatically. **6** saves again; **0** saves and exits. Data is stored in `data/finance.bin`, relative to the folder where you run the app. Reopen from that same folder.

If saving fails, the app shows **Not saved**. Keep the app open, fix access to the save location, and choose **6**. If saving still fails when choosing **0**, the app stays open so you can retry. If loading fails, the app stops without overwriting the file; restore a valid backup before reopening.

## Keep practice data separate

Build from `PersonalFinanceManager/` with `make`, then run these Linux commands from that folder:

```bash
mkdir -p build/cli-practice
cd build/cli-practice
../pfm
```

Reopen that same practice folder for save/load checks. Its save file is separate from your usual data.
