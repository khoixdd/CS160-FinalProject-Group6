#include "Dashboard.h"
#include "DateUtils.h"
#include "InputUtils.h"
#include "MasterData.h"
#include "Recurring.h"
#include "Statistics.h"
#include "Storage.h"
#include "Transactions.h"

#include <ctime>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>

const char* DATA_PATH = "data/finance.bin";

bool readLine(const std::string& prompt, std::string& out) {
    std::cout << prompt;
    if (!std::getline(std::cin, out)) {
        return false;
    }
    if (out == "/back") {
        std::cout << "Cancelled.\n";
        return false;
    }
    return true;
}

// Read one whole line so invalid input cannot affect the next prompt.
bool readInteger(const std::string& prompt, int& out) {
    while (true) {
        std::string text;
        if (!readLine(prompt, text)) {
            return false;
        }
        std::istringstream input(text);
        int number;
        char extra;
        if ((input >> number) && !(input >> extra)) {
            out = number;
            return true;
        }
        std::cout << "Enter a whole number.\n";
    }
}

bool readChoice(const std::string& prompt, int first, int last, int& out) {
    while (readInteger(prompt, out)) {
        if (out >= first && out <= last) {
            return true;
        }
        std::cout << "Choose " << first << '-' << last << ".\n";
    }
    return false;
}

bool readMoney(const std::string& prompt, std::int64_t& out, bool positive = false) {
    while (true) {
        std::string text;
        if (!readLine(prompt, text)) {
            return false;
        }
        std::istringstream input(text);
        std::int64_t amount;
        char extra;
        if (!(input >> amount) || (input >> extra)) {
            std::cout << "Enter whole VND, e.g. 1000 (no commas).\n";
        } else if (positive && amount <= 0) {
            std::cout << "Amount must be above 0.\n";
        } else {
            out = amount;
            return true;
        }
    }
}

bool readDate(const std::string& prompt, Date& out) {
    while (true) {
        std::string text;
        if (!readLine(prompt, text)) {
            return false;
        }
        if (parseDate(text, out)) {
            return true;
        }
        std::cout << "Invalid date. Use YYYY-MM-DD.\n";
    }
}

bool readName(const std::string& prompt, std::string& out) {
    while (readLine(prompt, out)) {
        bool hasText = false;
        for (int i = 0; i < static_cast<int>(out.size()); i++) {
            if (out[i] != ' ' && out[i] != '\t' && out[i] != '\r') {
                hasText = true;
            }
        }
        if (hasText) {
            return true;
        }
        std::cout << "Name cannot be blank.\n";
    }
    return false;
}

void printDate(const Date& date) {
    std::cout << std::setfill('0') << std::setw(4) << date.year << '-'
              << std::setw(2) << date.month << '-' << std::setw(2) << date.day
              << std::setfill(' ');
}

// Show one list at a time, using the record numbers returned by each module.
void listRecords(const AppState& state, int type) {
    if (type == 1) {
        std::cout << "\nWALLETS\n";
        if (state.wallets.size() == 0) {
            std::cout << "(none)\n";
        }
        for (int i = 0; i < state.wallets.size(); i++) {
            const Wallet& wallet = state.wallets.at(i);
            std::cout << wallet.id << ". " << wallet.name
                      << " | Opening: " << wallet.openingBalance << " VND\n";
        }
    } else if (type == 2) {
        std::cout << "\nINCOME SOURCES\n";
        if (state.incomeSources.size() == 0) {
            std::cout << "(none)\n";
        }
        for (int i = 0; i < state.incomeSources.size(); i++) {
            const IncomeSource& source = state.incomeSources.at(i);
            std::cout << source.id << ". " << source.name << '\n';
        }
    } else {
        std::cout << "\nEXPENSE CATEGORIES\n";
        if (state.categories.size() == 0) {
            std::cout << "(none)\n";
        }
        for (int i = 0; i < state.categories.size(); i++) {
            const ExpenseCategory& category = state.categories.at(i);
            std::cout << category.id << ". " << category.name << '\n';
        }
    }
}

// Validate a selection before asking for the rest of the form.
bool readRecordId(const AppState& state, int type, int& id) {
    while (readInteger("Number (0 Back): ", id)) {
        if (id == 0) {
            return false;
        }
        if ((type == 1 && findWallet(state, id) != nullptr) ||
            (type == 2 && findIncomeSource(state, id) != nullptr) ||
            (type == 3 && findExpenseCategory(state, id) != nullptr)) {
            return true;
        }
        std::cout << "Choose a number from the list.\n";
    }
    return false;
}

bool masterScreen(AppState& state) {
    std::cout << "\nSETUP\n"
                 "1. Wallets\n2. Income sources\n3. Expense categories\n0. Back\n";
    int type;
    if (!readChoice("> ", 0, 3, type) || type == 0) {
        return false;
    }
    listRecords(state, type);
    std::cout << "\n1. Add   2. Edit   3. Delete   0. Back\n";
    int action;
    if (!readChoice("> ", 0, 3, action) || action == 0) {
        return false;
    }
    int id = 0;
    if (action != 1 && !readRecordId(state, type, id)) {
        return false;
    }
    if (action == 3) {
        std::string selectedName;
        if (type == 1) {
            selectedName = findWallet(state, id)->name;
        } else if (type == 2) {
            selectedName = findIncomeSource(state, id)->name;
        } else {
            selectedName = findExpenseCategory(state, id)->name;
        }
        std::cout << "Delete " << selectedName << "?\n";
        int confirm;
        if (!readChoice("1 Yes / 0 Back: ", 0, 1, confirm) || confirm == 0) {
            return false;
        }
    }
    std::string name;
    std::int64_t opening = 0;
    if (action != 3) {
        std::cout << "/back cancels\n";
        std::string prompt = "Name (e.g. Cash): ";
        if (type == 2) {
            prompt = "Name (e.g. Salary): ";
        } else if (type == 3) {
            prompt = "Name (e.g. Food): ";
        }
        if (!readName(prompt, name)) {
            return false;
        }
        if (type == 1) {
            if (action == 2) {
                std::cout << "Opening balance is the starting amount, before transactions.\n";
            }
            if (!readMoney("Opening balance (VND): ", opening)) {
                return false;
            }
        }
    }
    bool ok = false;
    if (type == 1) {
        if (action == 1) {
            ok = addWallet(state, name, opening, id);
        } else if (action == 2) {
            ok = editWallet(state, id, name, opening);
        } else {
            ok = deleteWallet(state, id);
        }
    } else if (type == 2) {
        if (action == 1) {
            ok = addIncomeSource(state, name, id);
        } else if (action == 2) {
            ok = editIncomeSource(state, id, name);
        } else {
            ok = deleteIncomeSource(state, id);
        }
    } else {
        if (action == 1) {
            ok = addExpenseCategory(state, name, id);
        } else if (action == 2) {
            ok = editExpenseCategory(state, id, name);
        } else {
            ok = deleteExpenseCategory(state, id);
        }
    }
    if (ok) {
        if (action == 1) {
            std::cout << "Added " << name << " (#" << id << ").\n";
        } else if (action == 2) {
            std::cout << "Updated.\n";
        } else {
            std::cout << "Deleted.\n";
        }
    } else if (action == 3) {
        std::cout << "Cannot delete: used by a transaction or monthly rule.\n";
    } else {
        std::cout << "Could not save this record.\n";
    }
    return ok;
}

// Resolve names at display time so renamed master records stay up to date.
void printReferences(const AppState& state, TransactionKind kind, int walletId, int refId) {
    const Wallet* wallet = findWallet(state, walletId);
    std::cout << " | Wallet: ";
    if (wallet != nullptr) {
        std::cout << wallet->name;
    } else {
        std::cout << "[missing wallet]";
    }
    if (kind == TransactionKind::Income) {
        const IncomeSource* source = findIncomeSource(state, refId);
        std::cout << " | Source: ";
        if (source != nullptr) {
            std::cout << source->name;
        } else {
            std::cout << "[missing source]";
        }
    } else {
        const ExpenseCategory* category = findExpenseCategory(state, refId);
        std::cout << " | Category: ";
        if (category != nullptr) {
            std::cout << category->name;
        } else {
            std::cout << "[missing category]";
        }
    }
}

void listTransactionsScreen(const AppState& state) {
    std::cout << "\nTRANSACTIONS\n";
    const DynamicArray<Transaction>& transactions = listTransactions(state);
    if (transactions.size() == 0) {
        std::cout << "No transactions yet. Choose 1 to add one.\n";
    }
    for (int i = 0; i < transactions.size(); ++i) {
        const Transaction& t = transactions.at(i);
        std::cout << '[' << t.id << "] ";
        printDate(t.date);
        if (t.kind == TransactionKind::Income) {
            std::cout << " Income ";
        } else {
            std::cout << " Expense ";
        }
        std::cout << t.amount << " VND";
        printReferences(state, t.kind, t.walletId, t.referenceId);
        std::cout << " | " << t.description;
        if (t.recurringRuleId != 0) {
            std::cout << " | Recurring rule " << t.recurringRuleId;
        }
        std::cout << '\n';
    }
}

bool readTransactionFields(const AppState& state, Transaction& t) {
    if (state.wallets.size() == 0) {
        std::cout << "Add a wallet first: 5 > 1 > 1.\n";
        return false;
    }
    std::cout << "1. Income   2. Expense   0. Back\n";
    int kind;
    if (!readChoice("> ", 0, 2, kind) || kind == 0) {
        return false;
    }
    int referenceType;
    if (kind == 1) {
        t.kind = TransactionKind::Income;
        referenceType = 2;
        if (state.incomeSources.size() == 0) {
            std::cout << "Add an income source first: 5 > 2 > 1.\n";
            return false;
        }
    } else {
        t.kind = TransactionKind::Expense;
        referenceType = 3;
        if (state.categories.size() == 0) {
            std::cout << "Add an expense category first: 5 > 3 > 1.\n";
            return false;
        }
    }
    listRecords(state, 1);
    if (!readRecordId(state, 1, t.walletId)) {
        return false;
    }
    listRecords(state, referenceType);
    if (!readRecordId(state, referenceType, t.referenceId)) {
        return false;
    }
    std::cout << "/back cancels\n";
    if (!readMoney("Amount (VND): ", t.amount, true)) {
        return false;
    }
    return readLine("Note (optional): ", t.description);
}

bool transactionScreen(AppState& state) {
    std::cout << "\nADD TRANSACTION\n";
    Transaction t;
    if (!readTransactionFields(state, t) || !readDate("Date (YYYY-MM-DD): ", t.date)) {
        return false;
    }
    int id = 0;
    const bool ok = addTransaction(state, t, id);
    if (ok) {
        std::cout << "Transaction added (#" << id << ").\n";
    } else {
        std::cout << "Transaction rejected. Check the values and IDs.\n";
    }
    return ok;
}

bool recurringScreen(AppState& state) {
    std::cout << "\nADD MONTHLY TRANSACTION\n";
    Transaction t;
    if (!readTransactionFields(state, t)) {
        return false;
    }
    RecurringRule rule;
    rule.kind = t.kind;
    rule.walletId = t.walletId;
    rule.referenceId = t.referenceId;
    rule.amount = t.amount;
    rule.description = t.description;
    if (!readDate("Start (YYYY-MM-DD): ", rule.startDate)) {
        return false;
    }
    while (true) {
        std::string end;
        if (!readLine("End (YYYY-MM-DD, Enter = no end): ", end)) {
            return false;
        }
        rule.hasEndDate = !end.empty();
        if (!rule.hasEndDate) {
            break;
        }
        if (!parseDate(end, rule.endDate)) {
            std::cout << "Invalid date. Use YYYY-MM-DD.\n";
        } else if (compareDates(rule.startDate, rule.endDate) > 0) {
            std::cout << "End must be on or after start.\n";
        } else {
            break;
        }
    }
    int id = 0;
    const bool ok = addRecurringRule(state, rule, id);
    if (ok) {
        std::cout << "Monthly rule added. Due entries appear when you reopen the app.\n";
    } else {
        std::cout << "Rule rejected. Check dates, amount, and IDs.\n";
    }
    return ok;
}

void listRulesScreen(const AppState& state) {
    std::cout << "\nMONTHLY RULES\n";
    if (state.recurringRules.size() == 0) {
        std::cout << "No monthly rules yet. Add one through 4 > 1.\n";
    }
    for (int i = 0; i < state.recurringRules.size(); ++i) {
        const RecurringRule& r = state.recurringRules.at(i);
        std::cout << '[' << r.id << "] Monthly ";
        if (r.kind == TransactionKind::Income) {
            std::cout << "income ";
        } else {
            std::cout << "expense ";
        }
        std::cout << r.amount << " VND";
        printReferences(state, r.kind, r.walletId, r.referenceId);
        std::cout << " | Start: ";
        printDate(r.startDate);
        std::cout << " | End: ";
        if (r.hasEndDate) {
            printDate(r.endDate);
        } else {
            std::cout << "none";
        }
        std::cout << " | " << r.description << '\n';
    }
}

bool readDateRange(Date& from, Date& to) {
    std::cout << "/back cancels\n";
    while (true) {
        if (!readDate("From (YYYY-MM-DD): ", from) ||
            !readDate("To   (YYYY-MM-DD): ", to)) {
            return false;
        }
        if (compareDates(from, to) <= 0) {
            return true;
        }
        std::cout << "From must be on or before To.\n";
    }
}

void rangeScreen(const AppState& state) {
    std::cout << "\nDATE-RANGE REPORT\n";
    Date from, to;
    if (!readDateRange(from, to)) {
        return;
    }
    MoneySummary summary;
    if (!summarizeRange(state, from, to, summary)) {
        std::cout << "Could not calculate report.\n";
        return;
    }
    std::cout << "Income: " << summary.income << " VND\nExpense: " << summary.expense
              << " VND\nNet: " << summary.net << " VND\n";
}

// Each screen reads input and uses the existing Statistics functions.
void walletReportScreen(const AppState& state) {
    std::cout << "\nWALLET REPORT\n";
    Date from, to;
    if (!readDateRange(from, to)) {
        return;
    }
    DynamicArray<WalletSummary> rows;
    if (!summarizeByWallet(state, from, to, rows)) {
        std::cout << "Start date must not be after end date.\n";
        return;
    }
    std::cout << "\nIncome and expense by wallet\n";
    if (rows.size() == 0) {
        std::cout << "No wallets to report.\n";
    }
    for (int i = 0; i < rows.size(); i++) {
        const WalletSummary& row = rows.at(i);
        const Wallet* wallet = findWallet(state, row.walletId);
        std::cout << "Wallet [" << row.walletId << "] ";
        if (wallet != nullptr) {
            std::cout << wallet->name;
        } else {
            std::cout << "[missing wallet]";
        }
        std::cout << " | Income: " << row.income << " VND"
                  << " | Expense: " << row.expense << " VND\n";
    }
    MoneySummary total;
    if (summarizeRange(state, from, to, total)) {
        std::cout << "Total income: " << total.income << " VND\n"
                  << "Total expense: " << total.expense << " VND\n";
    }
}

void yearlyReportScreen(const AppState& state, int reportType) {
    if (reportType == 2) {
        std::cout << "\nYEARLY SUMMARY\n";
    } else if (reportType == 3) {
        std::cout << "\nINCOME BY SOURCE\n";
    } else {
        std::cout << "\nEXPENSE BY CATEGORY\n";
    }
    std::cout << "/back cancels\n";
    int yearCount;
    if (!readChoice("Number of years: ", 1, 9999, yearCount)) {
        return;
    }

    int* years = new int[yearCount];
    int selectedCount = 0;
    for (int i = 0; i < yearCount; i++) {
        std::cout << "Year " << i + 1 << " of " << yearCount << "\n";
        int year;
        if (!readChoice("Year (1-9999): ", 1, 9999, year)) {
            delete[] years;
            return;
        }
        bool repeated = false;
        for (int j = 0; j < selectedCount; j++) {
            if (years[j] == year) {
                repeated = true;
                break;
            }
        }
        if (!repeated) {
            years[selectedCount] = year;
            selectedCount++;
        }
    }

    std::cout << "Selected years:";
    for (int i = 0; i < selectedCount; i++) {
        std::cout << ' ' << years[i];
    }
    std::cout << '\n';
    MoneySummary total;
    if (!summarizeYears(state, years, selectedCount, total)) {
        std::cout << "Could not calculate the selected years.\n";
        delete[] years;
        return;
    }
    if (reportType == 2) {
        for (int i = 0; i < selectedCount; i++) {
            MoneySummary row;
            // The address of one array element supplies a one-year selection.
            if (!summarizeYears(state, &years[i], 1, row)) {
                std::cout << "Could not calculate the yearly summary.\n";
                delete[] years;
                return;
            }
            std::cout << "Year " << years[i]
                      << " | Income: " << row.income << " VND"
                      << " | Expense: " << row.expense << " VND"
                      << " | Net: " << row.net << " VND\n";
        }
        std::cout << "Total income: " << total.income << " VND\n"
                  << "Total expense: " << total.expense << " VND\n"
                  << "Total net: " << total.net << " VND\n";
    } else if (reportType == 3) {
        DynamicArray<SourceTotal> rows;
        if (!incomeBySource(state, years, selectedCount, rows)) {
            std::cout << "Could not calculate income by source.\n";
            delete[] years;
            return;
        }
        if (rows.size() == 0) {
            std::cout << "No income sources to report.\n";
        }
        for (int i = 0; i < rows.size(); i++) {
            const SourceTotal& row = rows.at(i);
            const IncomeSource* source = findIncomeSource(state, row.sourceId);
            std::cout << "Source [" << row.sourceId << "] ";
            if (source != nullptr) {
                std::cout << source->name;
            } else {
                std::cout << "[missing source]";
            }
            std::cout << " | Income: " << row.total << " VND\n";
        }
        std::cout << "Total income: " << total.income << " VND\n";
    } else if (reportType == 4) {
        DynamicArray<CategoryTotal> rows;
        if (!expenseByCategory(state, years, selectedCount, rows)) {
            std::cout << "Could not calculate expenses by category.\n";
            delete[] years;
            return;
        }
        if (rows.size() == 0) {
            std::cout << "No expense categories to report.\n";
        }
        for (int i = 0; i < rows.size(); i++) {
            const CategoryTotal& row = rows.at(i);
            const ExpenseCategory* category = findExpenseCategory(state, row.categoryId);
            std::cout << "Category [" << row.categoryId << "] ";
            if (category != nullptr) {
                std::cout << category->name;
            } else {
                std::cout << "[missing category]";
            }
            std::cout << " | Expense: " << row.total << " VND\n";
        }
        std::cout << "Total expense: " << total.expense << " VND\n";
    }
    delete[] years;
}

void reportsScreen(const AppState& state) {
    std::cout << "\nREPORTS\n"
                 "1. Date range\n2. By wallet\n3. Yearly summary\n"
                 "4. Income by source\n5. Expense by category\n0. Back\n";
    int choice;
    if (!readChoice("> ", 0, 5, choice) || choice == 0) {
        return;
    }
    if (choice == 1) {
        rangeScreen(state);
    } else if (choice == 2) {
        walletReportScreen(state);
    } else {
        yearlyReportScreen(state, choice - 1);
    }
}

bool monthlyScreen(AppState& state) {
    std::cout << "\nMONTHLY TRANSACTIONS\n1. Add\n2. View rules\n0. Back\n";
    int choice;
    if (!readChoice("> ", 0, 2, choice) || choice == 0) {
        return false;
    }
    if (choice == 1) {
        return recurringScreen(state);
    }
    listRulesScreen(state);
    return false;
}

bool saveData(const AppState& state) {
    if (!saveState(state, DATA_PATH)) {
        std::cerr << "Save failed: check data/finance.bin. Changes are still in memory.\n";
        return false;
    }
    std::cout << "Data saved.\n";
    return true;
}

int main() {
    AppState state;
    const LoadStatus status = loadState(state, DATA_PATH);
    if (status == LoadStatus::InvalidFile || status == LoadStatus::IOError) {
        std::cerr << "Cannot load data/finance.bin. The file will not be overwritten. "
                     "Restore a valid backup or move the file before starting again.\n";
        return 1;
    }
    // Use the computer clock so startup does not ask the user for today's date.
    const std::time_t now = std::time(nullptr);
    const std::tm* local = std::localtime(&now);
    if (!local) {
        std::cerr << "Cannot determine the current date.\n";
        return 1;
    }
    Date today;
    // tm_year counts from 1900; tm_mon uses 0 for January.
    today.year = local->tm_year + 1900;
    today.month = local->tm_mon + 1;
    today.day = local->tm_mday;
    int created = 0;
    // Stop before saving if generation fails, leaving the old file unchanged.
    if (!generateCurrentMonth(state, today, created)) {
        std::cerr << "Recurring generation failed. Saved data was not changed.\n";
        return 1;
    }
    bool unsavedChanges = false;
    if (created > 0) {
        std::cout << "Generated " << created << " recurring transaction(s).\n";
        unsavedChanges = !saveData(state);
    }
    while (true) {
        showDashboard(state);
        if (unsavedChanges) {
            std::cout << "Not saved. Choose 6 to retry.\n";
        }
        std::cout << "1. Add income / expense\n2. Transactions\n3. Reports\n"
                     "4. Monthly transactions\n5. Wallets & categories\n"
                     "6. Save\n0. Save & exit\n";
        int choice = -1;
        if (!readChoice("> ", 0, 6, choice)) {
            if (!std::cin) {
                if (!saveData(state)) {
                    return 1;
                }
                return 0;
            }
            continue;
        }
        bool changed = false;
        switch (choice) {
            case 0:
                if (!saveData(state)) {
                    unsavedChanges = true;
                    std::cout << "Still open. Fix the save location, then retry.\n";
                    break;
                }
                std::cout << "Goodbye.\n";
                return 0;
            case 1:
                changed = transactionScreen(state);
                break;
            case 2:
                listTransactionsScreen(state);
                break;
            case 3:
                reportsScreen(state);
                break;
            case 4:
                changed = monthlyScreen(state);
                break;
            case 5:
                changed = masterScreen(state);
                break;
            case 6:
                unsavedChanges = !saveData(state);
                break;
        }
        if (changed) {
            unsavedChanges = !saveData(state);
        }
    }
}
