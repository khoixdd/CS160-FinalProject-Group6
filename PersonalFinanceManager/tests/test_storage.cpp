// #ifdef NDEBUG
// #undef NDEBUG
// #endif

#include <cassert>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>
#include <system_error>
#include <utility>
#include <iterator>
#include "../include/Storage.h"
#include "../include/Recurring.h"

namespace fs = std::filesystem;
using Path = fs::path;

// Covers T23-T27

Path testDir () {
    Path curFile = __FILE__;
    Path tar = curFile.parent_path().parent_path() / "data" / "pfm_w02_d01_storage_tests";
    fs::create_directories(tar);

    return tar;
}

bool sameDate (const Date& a, const Date& b) {
    return a.year == b.year && a.month == b.month && a.day == b.day;
}

bool sameState (const AppState& a, const AppState& b) {
    if (a.nextWalletId != b.nextWalletId
        || a.nextCategoryId != b.nextCategoryId
        || a.nextSourceId != b.nextSourceId
        || a.nextTransactionId != b.nextTransactionId
        || a.nextRecurringRuleId != b.nextRecurringRuleId
        || a.wallets.size() != b.wallets.size()
        || a.categories.size() != b.categories.size()
        || a.incomeSources.size() != b.incomeSources.size()
        || a.transactions.size() != b.transactions.size()
        || a.recurringRules.size() != b.recurringRules.size())
        return false;

    for (int i = 0; i < a.wallets.size(); ++i) {
        const Wallet& x = a.wallets.at(i);
        const Wallet& y = b.wallets.at(i);
        if (x.id != y.id || x.name != y.name || x.openingBalance != y.openingBalance)
            return false;
    }

    for (int i = 0; i < a.categories.size(); ++i) {
        const ExpenseCategory& x = a.categories.at(i);
        const ExpenseCategory& y = b.categories.at(i);
        if (x.id != y.id || x.name != y.name)
            return false;
    }

    for (int i = 0; i < a.incomeSources.size(); ++i) {
        const IncomeSource& x = a.incomeSources.at(i);
        const IncomeSource& y = b.incomeSources.at(i);
        if (x.id != y.id || x.name != y.name)
            return false;
    }

    for (int i = 0; i < a.transactions.size(); ++i) {
        const Transaction& x = a.transactions.at(i);
        const Transaction& y = b.transactions.at(i);
        if (x.id != y.id || !sameDate(x.date, y.date)
            || x.kind != y.kind || x.referenceId != y.referenceId
            || x.walletId != y.walletId || x.amount != y.amount
            || x.description != y.description
            || x.recurringRuleId != y.recurringRuleId
            || x.occurrenceYear != y.occurrenceYear
            || x.occurrenceMonth != y.occurrenceMonth)
            return false;
    }

    for (int i = 0; i < a.recurringRules.size(); ++i) {
        const RecurringRule& x = a.recurringRules.at(i);
        const RecurringRule& y = b.recurringRules.at(i);
        if (x.id != y.id || x.kind != y.kind
            || x.referenceId != y.referenceId || x.walletId != y.walletId
            || x.amount != y.amount || x.description != y.description
            || !sameDate(x.startDate, y.startDate)
            || x.hasEndDate != y.hasEndDate
            || !sameDate(x.endDate, y.endDate))
            return false;
    }

    return true;
}

void fillState (AppState& state) {
    Wallet cash;
    cash.id = 1;
    cash.name = "Cash Wallet";
    cash.openingBalance = 15000000000LL;
    state.wallets.pushBack(cash);

    Wallet bank;
    bank.id = 2;
    bank.name = "Bank Account";
    bank.openingBalance = -250000;
    state.wallets.pushBack(bank);

    ExpenseCategory food;
    food.id = 1;
    food.name = "Food and Drinks";
    state.categories.pushBack(food);

    ExpenseCategory transport;
    transport.id = 2;
    transport.name = "Public Transport";
    state.categories.pushBack(transport);

    IncomeSource salary;
    salary.id = 1;
    salary.name = "Monthly Salary";
    state.incomeSources.pushBack(salary);

    IncomeSource scholarship;
    scholarship.id = 2;
    scholarship.name = ""; // An empty string is valid
    state.incomeSources.pushBack(scholarship);

    Transaction income;
    income.id = 1;
    income.date = {2026, 11, 6};
    income.kind = TransactionKind::Income;
    income.referenceId = 1;
    income.walletId = 1;
    income.amount = 123456789012LL;
    income.description = "Part-time salary\nfor November - lương tháng 11";
    income.recurringRuleId = 0;
    income.occurrenceYear = 0;
    income.occurrenceMonth = 0;
    state.transactions.pushBack(income);

    Transaction expense;
    expense.id = 2;
    expense.date = {2024, 2, 29}; // Leap day
    expense.kind = TransactionKind::Expense;
    expense.referenceId = 2;
    expense.walletId = 2;
    expense.amount = 85000;
    expense.description = "Bus ticket";
    state.transactions.pushBack(expense);

    Transaction generated;
    generated.id = 3;
    generated.date = {2026, 11, 15};
    generated.kind = TransactionKind::Income;
    generated.referenceId = 1;
    generated.walletId = 1;
    generated.amount = 12000000;
    generated.description = "Generated monthly income";
    generated.recurringRuleId = 9;
    generated.occurrenceYear = 2026;
    generated.occurrenceMonth = 11;
    state.transactions.pushBack(generated);

    RecurringRule bounded;
    bounded.id = 9;
    bounded.kind = TransactionKind::Income;
    bounded.referenceId = 1;
    bounded.walletId = 1;
    bounded.amount = 12000000;
    bounded.description = "Monthly salary rule";
    bounded.startDate = {2026, 1, 15};
    bounded.hasEndDate = true;
    bounded.endDate = {2027, 12, 31};
    state.recurringRules.pushBack(bounded);

    RecurringRule openEnded;
    openEnded.id = 10;
    openEnded.kind = TransactionKind::Expense;
    openEnded.referenceId = 1;
    openEnded.walletId = 2;
    openEnded.amount = 300000;
    openEnded.description = "Monthly subscription";
    openEnded.startDate = {2026, 2, 1};
    openEnded.hasEndDate = false;
    openEnded.endDate = {0, 0, 0};
    state.recurringRules.pushBack(openEnded);

    state.nextWalletId = 3;
    state.nextCategoryId = 3;
    state.nextSourceId = 3;
    state.nextTransactionId = 4;
    state.nextRecurringRuleId = 11;
}

void saveSample (const Path& path) {
    AppState state;
    fillState(state);

    bool ok = saveState(state, path.string());
    assert(ok);
}

bool copyFile (const Path& from, const Path& to) {
    std::error_code ec;
    fs::copy_file(from, to, fs::copy_options::overwrite_existing, ec);

    return !ec;
}

bool writeByteAt (const Path& path, std::streamoff offset, unsigned char val) {
    std::fstream file(path, std::ios::binary | std::ios::in | std::ios::out);
    if (!file.is_open())
        return false;

    file.seekp(offset);
    const char byte = static_cast<char>(val);
    file.write(&byte, 1);

    return static_cast<bool>(file);
}

bool writeUInt32At (const Path& path, std::streamoff offset, std::uint32_t val) {
    std::fstream file(path, std::ios::binary | std::ios::in | std::ios::out);
    if (!file.is_open())
        return false;

    file.seekp(offset);
    for (int i = 0; i < 4; ++i) {
        const char byte = static_cast<char>(static_cast<unsigned char>((val >> (8 * i)) & 0xFFu));
        file.write(&byte, 1);
    }

    return static_cast<bool>(file);
}

// T23 and T24
void testRoundTrip () {
    Path path = testDir() / "round_trip" / "finance.bin";

    AppState original;
    fillState(original);
    bool ok = saveState(original, path.string());
    assert(ok);
    assert(!fs::exists(path.string() + ".tmp"));

    // magic "PFM1"
    std::ifstream in(path, std::ios::binary);
    assert(in.is_open());
    char magic[4] = {};
    in.read(magic, 4);
    assert(in.gcount() == 4);
    assert(magic[0] == 'P' && magic[1] == 'F' && magic[2] == 'M' && magic[3] == '1');
    in.close();

    AppState loaded;
    LoadStatus status = loadState(loaded, path.string());
    assert(status == LoadStatus::Loaded);
    assert(sameState(original, loaded));
}

// T23 edge case
void testEmptyState () {
    Path path = testDir() / "empty.bin";

    AppState original;
    AppState loaded;

    bool ok = saveState(original, path.string());
    assert(ok);

    LoadStatus status = loadState(loaded, path.string());
    assert(status == LoadStatus::Loaded);
    assert(sameState(original, loaded));
}

// T25 no data file 
void testMissingFile () {
    AppState state;

    LoadStatus status = loadState(state, (testDir() / "missing.bin").string());
    assert(status == LoadStatus::NotFound);
}

// T26 truncated data
void testTruncatedFile () {
    Path good = testDir() / "good.bin";
    Path bad = testDir() / "truncated.bin";

    saveSample(good);
    bool ok = copyFile(good, bad);
    assert(ok);

    std::uintmax_t fileSize = fs::file_size(bad);
    assert(fileSize > storage_v1::HEADER_BYTES);
    fs::resize_file(bad, fileSize - 1);

    AppState dest;
    Wallet sentinel;
    sentinel.id = 1;
    sentinel.name = "Keep existing in-memory state";
    dest.wallets.pushBack(sentinel);
    dest.nextWalletId = 2;
    const AppState before = dest;

    LoadStatus status = loadState(dest, bad.string());
    assert(status == LoadStatus::InvalidFile);
    assert(sameState(dest, before));
}

// T26 invalid magic 
void testBadMagicAndVersion () {
    Path good = testDir() / "valid_for_header_tests.bin";
    Path badMagic = testDir() / "bad_magic.bin";
    Path badVersion = testDir() / "bad_version.bin";

    saveSample(good);

    bool ok = copyFile(good, badMagic);
    assert(ok);
    ok = writeByteAt(badMagic, 0, static_cast<unsigned char>('X'));
    assert(ok);

    ok = copyFile(good, badVersion);
    assert(ok);
    ok = writeUInt32At(badVersion, 4, storage_v1::VERSION + 1);
    assert(ok);

    AppState dest;
    LoadStatus status = loadState(dest, badMagic.string());
    assert(status == LoadStatus::InvalidFile);

    status = loadState(dest, badVersion.string());
    assert(status == LoadStatus::InvalidFile);
    assert(dest.wallets.size() == 0);
}

// T26: extra bytes after the last record -> InvalidFile
void testTrailingBytes () {
    Path good = testDir() / "valid_for_trailing_test.dat";
    Path bad = testDir() / "trailing_bytes.dat";

    saveSample(good);
    bool ok = copyFile(good, bad);
    assert(ok);

    std::ofstream out(bad, std::ios::binary | std::ios::app);
    out.put('X');
    out.close();

    AppState dest;
    LoadStatus status = loadState(dest, bad.string());
    assert(status == LoadStatus::InvalidFile);
    assert(dest.wallets.size() == 0);
}

// T23 file layout: the _MIN_BYTES const must equal the real 
// size of a record has empty strings
void fillMinimumState (AppState &state) {
    Wallet w;
    w.id = 1;
    state.wallets.pushBack(w);

    ExpenseCategory c;
    c.id = 1;
    state.categories.pushBack(c);

    IncomeSource src;
    src.id = 1;
    state.incomeSources.pushBack(src);

    Transaction t;
    t.id = 1;
    t.date = {2026, 1, 1};
    t.kind = TransactionKind::Income;
    t.referenceId = 1;
    t.walletId = 1;
    t.amount = 1;
    t.recurringRuleId = 0;
    t.occurrenceYear = 0;
    t.occurrenceMonth = 0;
    state.transactions.pushBack(t);

    RecurringRule r;
    r.id = 1;
    r.kind = TransactionKind::Income;
    r.referenceId = 1;
    r.walletId = 1;
    r.amount = 1;
    r.startDate = {2026, 1, 1};
    r.hasEndDate = true;
    r.endDate = {2026, 2, 1};
    state.recurringRules.pushBack(r);

    state.nextWalletId = 2;
    state.nextCategoryId = 2;
    state.nextSourceId = 2;
    state.nextTransactionId = 2;
    state.nextRecurringRuleId = 2;
}

void testMinimumRecordSizes () {
    Path path = testDir() / "minimum_sizes.bin";

    AppState state;
    fillMinimumState(state);

    bool ok = saveState(state, path.string());
    assert(ok);

    // 48 header + 16 wallet + 8 category + 8 source + 52 transaction + 53 rule
    std::uintmax_t size = fs::file_size(path);
    assert(size == 185);
    assert(size == storage_v1::HEADER_BYTES + storage_v1::WALLET_MIN_BYTES
                       + storage_v1::CATEGORY_MIN_BYTES + storage_v1::SOURCE_MIN_BYTES
                       + storage_v1::TRANSACTION_MIN_BYTES + storage_v1::RULE_MIN_BYTES);
}

// T26: impossible record count (above the limit/more records than file capacity)
void testImpossibleCounts () {
    Path good = testDir() / "valid_for_count_tests.dat";
    Path aboveLimit = testDir() / "count_above_limit.dat";
    Path tooBig = testDir() / "count_larger_than_file.dat";

    saveSample(good);

    // The wallet record count starts at byte 28 of the header
    bool ok = copyFile(good, aboveLimit);
    assert(ok);
    ok = writeUInt32At(aboveLimit, 28, storage_v1::MAX_RECORDS_PER_TYPE + 1U);
    assert(ok);

    ok = copyFile(good, tooBig);
    assert(ok);
    ok = writeUInt32At(tooBig, 28, 50000);
    assert(ok);

    AppState dest;
    LoadStatus status = loadState(dest, aboveLimit.string());
    assert(status == LoadStatus::InvalidFile);

    status = loadState(dest, tooBig.string());
    assert(status == LoadStatus::InvalidFile);
    assert(dest.wallets.size() == 0);
}

// T26: string length above the limit
void testBadStringLength () {
    Path path = testDir() / "bad_string_length.bin";

    saveSample(path);

    // Header is 48 bytes. First wallet: 4-byte ID, then the 4-byte string length
    bool ok = writeUInt32At(path, 52, storage_v1::MAX_STRING_BYTES + 1U);
    assert(ok);

    AppState dest;
    LoadStatus status = loadState(dest, path.string());
    assert(status == LoadStatus::InvalidFile);
    assert(dest.wallets.size() == 0);
}

// T27: save fails (string too long)
void testOversizedStringNotSaved () {
    Path path = testDir() / "preserve_good_file.bin";

    AppState valid;
    fillState(valid);
    bool ok = saveState(valid, path.string());
    assert(ok);

    AppState invalid;
    Wallet oversized;
    oversized.id = 1;
    oversized.name.assign(static_cast<std::size_t>(storage_v1::MAX_STRING_BYTES) + 1U, 'x');
    invalid.wallets.pushBack(oversized);
    invalid.nextWalletId = 2;

    ok = saveState(invalid, path.string());
    assert(!ok);

    // The previous good file is still there
    AppState reloaded;
    LoadStatus status = loadState(reloaded, path.string());
    assert(status == LoadStatus::Loaded);
    assert(sameState(valid, reloaded));
}

// T23, T24: a second save replaces the first, and a reload returns the newest data
void testOverwriteExistingFile () {
    Path path = testDir() / "overwrite.bin";

    AppState first;
    fillState(first);
    bool ok = saveState(first, path.string());
    assert(ok);

    AppState second = first;
    second.wallets.at(0).name = "Updated wallet name";
    ok = saveState(second, path.string());
    assert(ok);

    AppState loaded;
    LoadStatus status = loadState(loaded, path.string());
    assert(status == LoadStatus::Loaded);
    assert(sameState(second, loaded));
}

// T26 and T27 helpers: saveState refuses data that loadState would reject,
// so a file that cannot be read back is never written
void testInvalidKindAndDate () {
    Path path = testDir() / "invalid_state.dat";

    AppState badKind;
    fillState(badKind);
    badKind.transactions.at(0).kind = static_cast<TransactionKind>(99);
    bool ok = saveState(badKind, path.string());
    assert(!ok);

    AppState badDate;
    fillState(badDate);
    badDate.transactions.at(0).date = {2026, 2, 30};
    ok = saveState(badDate, path.string());
    assert(!ok);

    assert(!fs::exists(path));
}

// T27: destination written fail
void testUnwritableDestination () {
    Path blocker = testDir() / "blocker";

    // A regular file where the data folder should be
    std::ofstream out(blocker);
    out << "I am a file";
    out.close();

    AppState state;
    fillState(state);
    bool ok = saveState(state, (blocker / "finance.bin").string());
    assert(!ok);
    assert(fs::is_regular_file(blocker));
}

// T27: destination cannot be replaced -> returns false, nothing is moved or deleted
void testDirectoryAsTarget () {
    Path target = testDir() / "dir_target" / "finance.dat";

    // finance.dat is a directory that already holds a file
    fs::create_directories(target);
    std::ofstream out(target / "keep.txt");
    out << "important";
    out.close();

    AppState state;
    fillState(state);
    bool ok = saveState(state, target.string());
    assert(!ok);

    // Nothing was moved or replaced
    assert(fs::is_directory(target));
    assert(fs::exists(target / "keep.txt"));
    assert(!fs::exists(target.string() + ".bak"));
    assert(!fs::exists(target.string() + ".tmp"));
}

// T23 and T24: IDs of deleted records are never reused after save + reload
void testDeletedIdsNotReused () {
    Path path = testDir() / "ids_after_erase.bin";

    AppState state;
    fillState(state);
    assert(state.transactions.eraseAt(1)); // remove transaction 2, counter stays 4
    assert(saveState(state, path.string()));

    AppState loaded;
    assert(loadState(loaded, path.string()) == LoadStatus::Loaded);
    assert(loaded.transactions.size() == 2);
    assert(loaded.transactions.at(0).id == 1 && loaded.transactions.at(1).id == 3);
    assert(loaded.nextTransactionId == 4);

    // A counter that would hand out an existing ID must be refused on save
    loaded.nextTransactionId = 3;
    assert(!saveState(loaded, (testDir() / "bad_counter.bin").string()));
}

// T26: records that point to IDs that do not exist are refused (save and load)
void testDanglingReferencesRejected () {
    Path path = testDir() / "dangling.bin";

    AppState badWallet;
    fillState(badWallet);
    badWallet.transactions.at(0).walletId = 77;
    assert(!saveState(badWallet, path.string()));

    AppState badSource;
    fillState(badSource);
    badSource.transactions.at(0).referenceId = 88; // income -> unknown source
    assert(!saveState(badSource, path.string()));

    AppState badRuleRef;
    fillState(badRuleRef);
    badRuleRef.recurringRules.at(0).walletId = 77;
    assert(!saveState(badRuleRef, path.string()));

    AppState orphanRule;
    fillState(orphanRule);
    orphanRule.transactions.at(2).recurringRuleId = 55; // rule 55 does not exist
    assert(!saveState(orphanRule, path.string()));

    AppState badMonth;
    fillState(badMonth);
    badMonth.transactions.at(2).occurrenceMonth = 99;
    assert(!saveState(badMonth, path.string()));

    AppState manualWithCycle;
    fillState(manualWithCycle);
    manualWithCycle.transactions.at(0).occurrenceMonth = 11; 
    assert(!saveState(manualWithCycle, path.string()));

    assert(!fs::exists(path));
}

// T20 and T26: the same (rule, year, month) may not exist twice in a file
void testDuplicateCycleRejected () {
    Path path = testDir() / "duplicate_cycle.bin";

    AppState state;
    fillState(state);
    Transaction dup = state.transactions.at(2);
    dup.id = 4;
    assert(state.transactions.pushBack(dup));
    state.nextTransactionId = 5;
    assert(!saveState(state, path.string()));
    assert(!fs::exists(path));
}

void testCorruptValuesRejectedOnLoad () {
    AppState state, cor_state;
    LoadStatus status;
    bool ok;

    fillMinimumState(state);

    // --- Counter lower than used ID
    Path path = testDir() / "corrupted_id_counter.bin";
    ok = saveState(state, path.string());
    assert(ok);

    ok = writeUInt32At(path, 8, 1);
    assert(ok);

    status = loadState(cor_state, path.string());
    assert(status == LoadStatus::InvalidFile);

    // --- Wallet ID is zero
    path = testDir() / "corrupted_wallet_id.bin";
    ok = saveState(state, path.string());
    assert(ok);

    ok = writeUInt32At(path, 48, 0);
    assert(ok);

    status = loadState(cor_state, path.string());
    assert(status == LoadStatus::InvalidFile);

    // --- Transaction ID is zero
    path = testDir() / "corrupted_transaction_id.bin";
    ok = saveState(state, path.string());
    assert(ok);

    ok = writeUInt32At(path, 80, 0);
    assert(ok);

    status = loadState(cor_state, path.string());
    assert(status == LoadStatus::InvalidFile);

    // --- Invalid month
    path = testDir() / "corrupted_month.bin";
    ok = saveState(state, path.string());
    assert(ok);

    ok = writeUInt32At(path, 88, 13);
    assert(ok);

    status = loadState(cor_state, path.string());
    assert(status == LoadStatus::InvalidFile);

    // --- Invalid transaction kind
    path = testDir() / "corrupted_transaction_kind.bin";
    ok = saveState(state, path.string());
    assert(ok);

    ok = writeUInt32At(path, 96, 3);
    assert(ok);

    status = loadState(cor_state, path.string());
    assert(status == LoadStatus::InvalidFile);

    // --- Source reference ID does not exist
    path = testDir() / "corrupted_src_ref_id.bin";
    ok = saveState(state, path.string());
    assert(ok);

    ok = writeUInt32At(path, 100, 99);
    assert(ok);

    status = loadState(cor_state, path.string());
    assert(status == LoadStatus::InvalidFile);

    // --- Wallet reference ID does not exist
    path = testDir() / "corrupted_wallet_ref_id.bin";
    ok = saveState(state, path.string());
    assert(ok);

    ok = writeUInt32At(path, 104, 99);
    assert(ok);

    status = loadState(cor_state, path.string());
    assert(status == LoadStatus::InvalidFile);

    // --- Transaction amount is zero
    path = testDir() / "corrupted_transaction_amount.bin";
    ok = saveState(state, path.string());
    assert(ok);

    ok = writeUInt32At(path, 108, 0);
    assert(ok);

    status = loadState(cor_state, path.string());
    assert(status == LoadStatus::InvalidFile);

    // --- Manual transaction (recurringRuleId = 0) has a nonzero occurrence year
    path = testDir() / "corrupted_manual_occurrence.bin";
    ok = saveState(state, path.string());
    assert(ok);

    ok = writeUInt32At(path, 124, 99);
    assert(ok);

    status = loadState(cor_state, path.string());
    assert(status == LoadStatus::InvalidFile);

    // --- Orphan recurringRuleId (the referenced rule does not exist)
    path = testDir() / "corrupted_orphan_rule_id.bin";
    ok = saveState(state, path.string());
    assert(ok);

    ok = writeUInt32At(path, 120, 99);
    assert(ok);
    ok = writeUInt32At(path, 124, 2026);
    assert(ok);
    ok = writeUInt32At(path, 128, 1);
    assert(ok);

    status = loadState(cor_state, path.string());
    assert(status == LoadStatus::InvalidFile);

    // --- Invalid boolean value
    path = testDir() / "corrupted_bool_val.bin";
    ok = saveState(state, path.string());
    assert(ok);

    // The boolean value at RecurringRule::hasEndDate
    ok = writeByteAt(path, 172, 2);
    assert(ok);

    status = loadState(cor_state, path.string());
    assert(status == LoadStatus::InvalidFile);

    // --- Rule end date is before start date
    path = testDir() / "corrupted_rule_date.bin";
    ok = saveState(state, path.string());
    assert(ok);

    ok = writeUInt32At(path, 173, 2025);
    assert(ok);

    status = loadState(cor_state, path.string());
    assert(status == LoadStatus::InvalidFile);
}

void testShortFileAndBadPaths () {
    AppState state;
    bool ok;
    LoadStatus status;

    // File shorter than 48 bytes
    Path path = testDir() / "short_data.bin";
    {
        std::ofstream out(path, std::ios::binary);
        out.write("PFM1", 4);
        ok = static_cast<bool>(out);
    }
    assert(ok);

    status = loadState(state, path.string());
    assert(status == LoadStatus::InvalidFile);

    // File completely empty
    path = testDir() / "zero_data.bin";
    {
        std::ofstream out(path, std::ios::binary);
        ok = out.is_open();
    }
    assert(ok);

    status = loadState(state, path.string());
    assert(status == LoadStatus::InvalidFile);

    // Empty path
    status = loadState(state, "");
    assert(status == LoadStatus::IOError);

    AppState goodState;
    fillMinimumState(goodState);
    ok = saveState(goodState, "");
    assert(!ok);

    // Path points to a folder, not a file
    path = testDir() / "folder_dir";
    fs::create_directories(path);
    status = loadState(state, path.string());
    assert(status == LoadStatus::IOError);
}


// Read all binary file into a string
std::string readFileBytes(const Path& path) {
    std::ifstream file(path, std::ios::binary);
    return {std::istreambuf_iterator<char>(file), {}};
}

void testWriteFailurePreservesExistFile () {
    Path path = testDir() / "write_failure" / "finance.bin";
    Path tmp = path.string() + ".tmp";

    AppState good;
    fillState(good);
    bool ok = saveState(good, path.string());
    assert(ok);
    const std::string before = readFileBytes(path);

    fs::create_directories(tmp); // a folder with name finance.bin.tmp
    {
        std::ofstream keep(tmp / "keep.txt");
        keep << "python import ant";
        ok = static_cast<bool>(keep);
    }
    assert(ok);

    AppState changed = good;
    changed.wallets.at(0).name = "NameNotReachFile";
    ok = saveState(changed, path.string());
    assert(!ok);

    assert(readFileBytes(path) == before);
    AppState reload;
    LoadStatus status = loadState(reload, path.string());
    assert(status == LoadStatus::Loaded);
    assert(sameState(good, reload));

    assert(fs::is_directory(tmp));
    assert(fs::exists(tmp / "keep.txt"));

    // Once the blocker is gone, saving works again
    fs::remove_all(tmp);

    ok = saveState(changed, path.string());
    assert(ok);
    assert(!fs::exists(tmp));

    AppState after;
    status = loadState(after, path.string());
    assert(status == LoadStatus::Loaded);
    assert(sameState(changed, after));
}

void testInconsistentRecurringFieldsRejected() {
    const Path path = testDir() / "bad_recurring_fields.bin";

    AppState good;
    fillState(good);
    assert(saveState(good, path.string()));

    // Sai amount so với rule 9
    AppState wrongAmount;
    fillState(wrongAmount);
    wrongAmount.transactions.at(2).amount = 999;
    assert(!saveState(wrongAmount, path.string()));

    // Sai kind (referenceId=1 vẫn tồn tại ở categories nên chỉ rớt ở bước khớp rule)
    AppState wrongKind;
    fillState(wrongKind);
    wrongKind.transactions.at(2).kind = TransactionKind::Expense;
    assert(!saveState(wrongKind, path.string()));

    // Sai walletId (ví 2 vẫn tồn tại nhưng khác rule)
    AppState wrongWallet;
    fillState(wrongWallet);
    wrongWallet.transactions.at(2).walletId = 2;
    assert(!saveState(wrongWallet, path.string()));

    // Sai referenceId (source 2 vẫn tồn tại nhưng khác rule)
    AppState wrongRef;
    fillState(wrongRef);
    wrongRef.transactions.at(2).referenceId = 2;
    assert(!saveState(wrongRef, path.string()));

    // File save hợp lệ trước đó vẫn còn nguyên vẹn
    AppState reloaded;
    assert(loadState(reloaded, path.string()) == LoadStatus::Loaded);
    assert(sameState(good, reloaded));
}

void testInconsistentRecurringDatesRejected() {
    const Path path = testDir() / "bad_recurring_dates.bin";

    // Rule 9 có startDate = 2026-01-15, endDate = 2027-12-31
    // 1. Sai ngày (ngày 16 thay vì 15)
    AppState wrongDay;
    fillState(wrongDay);
    wrongDay.transactions.at(2).date = {2026, 11, 16};
    assert(!saveState(wrongDay, path.string()));

    // 2. Kỳ hạn trước startDate (2025-12 < 2026-01-15)
    AppState beforeStart;
    fillState(beforeStart);
    beforeStart.transactions.at(2).date = {2025, 12, 15};
    beforeStart.transactions.at(2).occurrenceYear = 2025;
    beforeStart.transactions.at(2).occurrenceMonth = 12;
    assert(!saveState(beforeStart, path.string()));

    // 3. Kỳ hạn sau endDate (2028-01 > 2027-12-31)
    AppState afterEnd;
    fillState(afterEnd);
    afterEnd.transactions.at(2).date = {2028, 1, 15};
    afterEnd.transactions.at(2).occurrenceYear = 2028;
    afterEnd.transactions.at(2).occurrenceMonth = 1;
    assert(!saveState(afterEnd, path.string()));

    // 4. Rule ngày 31 nhưng tháng 2/2026 lại lưu ngày 27 (đúng phải là 28)
    AppState badClamp;
    fillState(badClamp);
    badClamp.recurringRules.at(0).startDate = {2026, 1, 31};
    badClamp.transactions.at(2).date = {2026, 2, 27};
    badClamp.transactions.at(2).occurrenceYear = 2026;
    badClamp.transactions.at(2).occurrenceMonth = 2;
    assert(!saveState(badClamp, path.string()));
}

void testMonthEndRecurringRoundTrip() {
    const Path path = testDir() / "month_end_recurring.bin";

    AppState state;
    fillState(state);
    // Test rule 9 alone; rule 10 is also due but has no saved occurrence.
    assert(state.recurringRules.eraseAt(1));
    // Rule 9 là ngày 31 hàng tháng, giao dịch tháng 2/2026 hợp lệ ở ngày 28
    state.recurringRules.at(0).startDate = {2026, 1, 31};
    state.transactions.at(2).date = {2026, 2, 28};
    state.transactions.at(2).occurrenceYear = 2026;
    state.transactions.at(2).occurrenceMonth = 2;

    assert(saveState(state, path.string()));

    AppState loaded;
    assert(loadState(loaded, path.string()) == LoadStatus::Loaded);
    assert(sameState(state, loaded));

    // Sau khi restart (load lại), gọi generateCurrentMonth cho 2026-02-28 không được tạo trùng
    int createdCount = -1;
    assert(generateCurrentMonth(loaded, {2026, 2, 28}, createdCount));
    assert(createdCount == 0);
    assert(sameState(state, loaded));
}

int main() {
    std::error_code ec;
    testInconsistentRecurringFieldsRejected();
    std::cout << "Inconsistent recurring fields rejected Test PASSED\n";
    testInconsistentRecurringDatesRejected();
    std::cout << "Inconsistent recurring dates rejected Test PASSED\n";
    testMonthEndRecurringRoundTrip();
    std::cout << "Month-end recurring round-trip Test PASSED\n";
    fs::remove_all(testDir(), ec);
    fs::create_directories(testDir(), ec);
    assert(!ec);

    std::cout << "Starting test storage\n\n";

    testRoundTrip();
    std::cout << "Round trip all collections and counters Test PASSED\n";

    testEmptyState();
    std::cout << "Empty state round trip Test PASSED\n";

    testMinimumRecordSizes();
    std::cout << "Minimum record sizes Test PASSED\n";

    testMissingFile();
    std::cout << "Missing file Test PASSED\n";

    testTruncatedFile();
    std::cout << "Truncated file Test PASSED\n";

    testBadMagicAndVersion();
    std::cout << "Bad magic and version Test PASSED\n";

    testTrailingBytes();
    std::cout << "Trailing bytes Test PASSED\n";

    testImpossibleCounts();
    std::cout << "Impossible counts Test PASSED\n";

    testBadStringLength();
    std::cout << "Bad string length Test PASSED\n";

    testOversizedStringNotSaved();
    std::cout << "Oversized string not saved Test PASSED\n";

    testOverwriteExistingFile();
    std::cout << "Overwrite existing file Test PASSED\n";

     testInvalidKindAndDate();
    std::cout << "Invalid kind and date Test PASSED\n";

    testUnwritableDestination();
    std::cout << "Unwritable destination Test PASSED\n";

    testDirectoryAsTarget();
    std::cout << "Directory as target Test PASSED\n";

    testDeletedIdsNotReused();
    std::cout << "Deleted IDs not reused Test PASSED\n";

    testDanglingReferencesRejected();
    std::cout << "Dangling references rejected Test PASSED\n";

    testDuplicateCycleRejected();
    std::cout << "Duplicate recurring cycle rejected Test PASSED\n";

    testCorruptValuesRejectedOnLoad();
    std::cout << "Corrupt values rejected on load Test PASSED\n";

    testShortFileAndBadPaths();
    std::cout << "Short file and bad paths Test PASSED\n";

    testWriteFailurePreservesExistFile();
    std::cout << "Write failure preserves existing file Test PASSED\n";

    fs::remove_all(testDir(), ec);

    std::cout << "\n\n";
    std::cout << "All tests passed\n";
    return 0;
}
