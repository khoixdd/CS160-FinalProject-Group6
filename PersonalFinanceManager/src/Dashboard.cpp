#include "Dashboard.h"
#include <iostream>
#include <limits>

// Check before doing the arithmetic, so signed overflow never occurs.
static bool checkedAdd(std::int64_t a, std::int64_t b, std::int64_t& out) {
    if (b > 0 && a > std::numeric_limits<std::int64_t>::max() - b) {
        return false;
    }
    if (b < 0 && a < std::numeric_limits<std::int64_t>::min() - b) {
        return false;
    }
    out = a + b;
    return true;
}

static bool checkedSubtract(std::int64_t a, std::int64_t b, std::int64_t& out) {
    if (b > 0 && a < std::numeric_limits<std::int64_t>::min() + b) {
        return false;
    }
    if (b < 0 && a > std::numeric_limits<std::int64_t>::max() + b) {
        return false;
    }
    out = a - b;
    return true;
}

bool calculateWalletBalance(const AppState& state, const Wallet& wallet,
                            std::int64_t& out) {
    out = 0;
    std::int64_t balance = wallet.openingBalance;
    for (int i = 0; i < state.transactions.size(); i++) {
        const Transaction& transaction = state.transactions.at(i);
        if (transaction.walletId == wallet.id) {
            if (transaction.kind == TransactionKind::Income) {
                if (!checkedAdd(balance, transaction.amount, balance)) {
                    return false;
                }
            } else if (transaction.kind == TransactionKind::Expense) {
                if (!checkedSubtract(balance, transaction.amount, balance)) {
                    return false;
                }
            }
        }
    }
    out = balance;
    return true;
}

bool calculateTotalBalance(const AppState& state, std::int64_t& out) {
    out = 0;
    std::int64_t total = 0;
    for (int i = 0; i < state.wallets.size(); i++) {
        std::int64_t balance;
        if (!calculateWalletBalance(state, state.wallets.at(i), balance) ||
            !checkedAdd(total, balance, total)) {
            return false;
        }
    }
    out = total;
    return true;
}

void showDashboard(const AppState& state) {
    std::cout << "\n========== PERSONAL FINANCE MANAGER ==========\n";
    if (state.wallets.size() == 0) {
        std::cout << "First time? Choose 5 to create a wallet, then 1 to add a transaction.\n";
    }
    for (int i = 0; i < state.wallets.size(); i++) {
        const Wallet& wallet = state.wallets.at(i);
        std::cout << "Wallet [" << wallet.id << "] " << wallet.name << ": ";
        std::int64_t balance;
        if (calculateWalletBalance(state, wallet, balance)) {
            std::cout << balance << " VND\n";
        } else {
            std::cout << "balance limit exceeded\n";
        }
    }
    std::int64_t total;
    std::cout << "Total balance: ";
    if (calculateTotalBalance(state, total)) {
        std::cout << total << " VND\n";
    } else {
        std::cout << "balance limit exceeded\n";
    }
    std::cout << "==============================================\n";
}
