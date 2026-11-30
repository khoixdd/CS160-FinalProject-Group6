# Personal Finance Manager

A console application for recording income and expenses and viewing wallet balances.

## Build and run

Install GCC (`g++`) with C++17 support. Open a terminal in the project folder.

**Linux:**

```bash
cd PersonalFinanceManager
g++ -std=c++17 -Iinclude src/*.cpp -o pfm
./pfm
```

**Windows — Command Prompt:**

```cmd
cd PersonalFinanceManager
g++ -std=c++17 -Iinclude src\Dashboard.cpp src\DateUtils.cpp src\InputUtils.cpp src\main.cpp src\MasterData.cpp src\Recurring.cpp src\Statistics.cpp src\Storage.cpp src\Transactions.cpp -o pfm.exe
pfm.exe
```

## Use the application

Enter the number of a menu option and press Enter.

For your first run, follow the worked example and menu instructions in the [User Guide](USER_GUIDE.md).

1. Choose **5** to set up wallets, income sources, and expense categories. Each list shows its record numbers.
2. Choose **1** to add income or an expense. Select numbers from the displayed lists. Use `YYYY-MM-DD` dates and positive whole VND amounts.
3. Choose **2** to view transactions or **3** for all five reports. The Dashboard shows wallet balances.
4. Choose **4** to add or view monthly rules. Due entries are added when you reopen the app.
5. Choose **0** to save and exit.

Use **0** to go back from a submenu, or **/back** to cancel a form. Invalid fields can be corrected without restarting the form.

Data saves automatically to `data/finance.bin` inside `PersonalFinanceManager/`. Always run the application from that folder. If saving fails, keep the app open, fix the save location, and choose **6** to retry. If loading fails, restore a valid backup before using the application again.

For yearly reports, enter the number of years, then each year on its own line. Repeated years are counted once.
