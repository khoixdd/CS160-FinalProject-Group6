#include "Dashboard.h"
#include "MasterData.h"
#include "Transactions.h"
#include <iostream>
#include <limits>
#include <sstream>

int fail(const std::string& message) {
    std::cout << "FAIL: " << message << '\n';
    return 1;
}

bool createRecords(AppState& state, std::int64_t opening,
                   int& wallet, int& source, int& category) {
    return addWallet(state, "Cash", opening, wallet) &&
           addIncomeSource(state, "Salary", source) &&
           addExpenseCategory(state, "Food", category);
}

int main() {
    const std::int64_t maximum = std::numeric_limits<std::int64_t>::max();
    const std::int64_t minimum = std::numeric_limits<std::int64_t>::min();
    const Date date{2026, 1, 1};
    std::int64_t balance = 99;
    int wallet, source, category, id;

    {
        AppState state;
        if (!calculateTotalBalance(state, balance) || balance != 0) {
            return fail("An empty application should have total balance 0");
        }
    }
    std::cout << "Test 1 passed: empty Dashboard\n";

    {
        AppState state;
        if (!createRecords(state, 100, wallet, source, category) ||
            !addIncome(state, date, 50, wallet, source, "Income", id) ||
            !addExpense(state, date, 200, wallet, category, "Expense", id)) {
            return fail("Could not prepare the normal balance example");
        }
        if (!calculateWalletBalance(state, state.wallets.at(0), balance) || balance != -50 ||
            !calculateTotalBalance(state, balance) || balance != -50) {
            return fail("A valid negative balance should be -50");
        }
    }
    std::cout << "Test 2 passed: income, expense, and negative balance\n";

    {
        AppState state;
        if (!createRecords(state, maximum - 20, wallet, source, category) ||
            !addIncome(state, date, 20, wallet, source, "Exact maximum", id)) {
            return fail("Could not prepare the maximum boundary");
        }
        if (!calculateWalletBalance(state, state.wallets.at(0), balance) || balance != maximum ||
            !calculateTotalBalance(state, balance) || balance != maximum) {
            return fail("Exactly the maximum balance must remain valid");
        }
    }
    std::cout << "Test 3 passed: exact maximum balance\n";

    {
        AppState state;
        if (!createRecords(state, minimum + 20, wallet, source, category) ||
            !addExpense(state, date, 20, wallet, category, "Exact minimum", id)) {
            return fail("Could not prepare the minimum boundary");
        }
        if (!calculateWalletBalance(state, state.wallets.at(0), balance) || balance != minimum ||
            !calculateTotalBalance(state, balance) || balance != minimum) {
            return fail("Exactly the minimum balance must remain valid");
        }
    }
    std::cout << "Test 4 passed: exact minimum balance\n";

    {
        AppState state;
        if (!createRecords(state, maximum - 10, wallet, source, category) ||
            !addIncome(state, date, 20, wallet, source, "Overflow", id)) {
            return fail("Could not prepare income overflow");
        }
        balance = 99;
        if (calculateWalletBalance(state, state.wallets.at(0), balance) || balance != 0) {
            return fail("Wallet overflow must return false and clear its output");
        }
        balance = 99;
        if (calculateTotalBalance(state, balance) || balance != 0) {
            return fail("A failed wallet calculation must also fail the total");
        }
        if (state.wallets.at(0).openingBalance != maximum - 10 ||
            state.transactions.size() != 1 || state.nextTransactionId != 2) {
            return fail("Calculating balances must not modify records or counters");
        }
    }
    std::cout << "Test 5 passed: income overflow and unchanged records\n";

    {
        AppState state;
        if (!createRecords(state, minimum + 10, wallet, source, category) ||
            !addExpense(state, date, 20, wallet, category, "Underflow", id)) {
            return fail("Could not prepare expense underflow");
        }
        balance = 99;
        if (calculateWalletBalance(state, state.wallets.at(0), balance) || balance != 0 ||
            calculateTotalBalance(state, balance) || balance != 0) {
            return fail("Expense underflow must fail without returning a partial balance");
        }
    }
    std::cout << "Test 6 passed: expense underflow\n";

    {
        AppState state;
        if (!createRecords(state, 0, wallet, source, category) ||
            !addIncome(state, date, maximum - 10, wallet, source, "Large income", id) ||
            !addIncome(state, date, 20, wallet, source, "Extra income", id)) {
            return fail("Could not prepare overflow from two accepted transactions");
        }
        if (calculateWalletBalance(state, state.wallets.at(0), balance) || balance != 0) {
            return fail("Two accepted income amounts can still exceed the balance limit");
        }
    }
    std::cout << "Test 7 passed: transaction-only overflow\n";

    {
        AppState state;
        int bank;
        if (!addWallet(state, "Cash", maximum, wallet) ||
            !addWallet(state, "Bank", 1, bank)) {
            return fail("Could not prepare combined wallet overflow");
        }
        if (!calculateWalletBalance(state, state.wallets.at(0), balance) || balance != maximum ||
            !calculateWalletBalance(state, state.wallets.at(1), balance) || balance != 1) {
            return fail("Each individual wallet is valid in this example");
        }
        balance = 99;
        if (calculateTotalBalance(state, balance) || balance != 0) {
            return fail("The combined total must detect overflow");
        }
    }
    std::cout << "Test 8 passed: combined wallet overflow\n";

    {
        AppState state;
        int bank;
        if (!addWallet(state, "Cash", minimum, wallet) ||
            !addWallet(state, "Bank", -1, bank)) {
            return fail("Could not prepare combined wallet underflow");
        }
        balance = 99;
        if (calculateTotalBalance(state, balance) || balance != 0) {
            return fail("The combined total must detect underflow");
        }
    }
    std::cout << "Test 9 passed: combined wallet underflow\n";

    {
        AppState state;
        int bank;
        if (!createRecords(state, 100, wallet, source, category) ||
            !addWallet(state, "Bank", 50, bank) ||
            !addIncome(state, date, 1000, bank, source, "Bank income", id)) {
            return fail("Could not prepare separate wallet balances");
        }
        if (!calculateWalletBalance(state, state.wallets.at(0), balance) || balance != 100 ||
            !calculateWalletBalance(state, state.wallets.at(1), balance) || balance != 1050 ||
            !calculateTotalBalance(state, balance) || balance != 1150) {
            return fail("A transaction must affect only its own wallet");
        }
    }
    std::cout << "Test 10 passed: separate wallet balances\n";

    {
        AppState state;
        int bank;
        if (!addWallet(state, "Cash", maximum, wallet) ||
            !addWallet(state, "Bank", minimum, bank) ||
            !calculateTotalBalance(state, balance) || balance != -1) {
            return fail("Valid large positive and negative balances should total -1");
        }
    }
    std::cout << "Test 11 passed: mixed positive and negative limits\n";

    {
        AppState state;
        int bank;
        if (!createRecords(state, maximum - 10, wallet, source, category) ||
            !addIncome(state, date, 20, wallet, source, "Overflow", id) ||
            !addWallet(state, "Bank", 500, bank)) {
            return fail("Could not prepare the Dashboard display example");
        }
        std::ostringstream output;
        std::streambuf* previous = std::cout.rdbuf(output.rdbuf());
        showDashboard(state);
        std::cout.rdbuf(previous);
        const std::string text = output.str();
        if (text.find("Wallet [1] Cash: balance limit exceeded") == std::string::npos ||
            text.find("Wallet [2] Bank: 500 VND") == std::string::npos ||
            text.find("Total balance: balance limit exceeded") == std::string::npos) {
            return fail("Dashboard must show the limit error and preserve valid wallet displays");
        }
    }
    std::cout << "Test 12 passed: clear Dashboard limit messages\n";
    std::cout << "All Dashboard tests passed\n";
    return 0;
}
