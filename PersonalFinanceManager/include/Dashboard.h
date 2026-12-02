#ifndef PFM_DASHBOARD_H
#define PFM_DASHBOARD_H
#include "AppState.h"
// Owner A: calculate balances for display without changing the records.
// Return false and set out to 0 if a calculation exceeds the signed 64-bit range.
bool calculateWalletBalance(const AppState& state, const Wallet& wallet,
                            std::int64_t& out);
bool calculateTotalBalance(const AppState& state, std::int64_t& out);
void showDashboard(const AppState& state);
#endif
