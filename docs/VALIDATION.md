# Validation Results

**Date:** 3 December 2026<br>
**Tested code:** `1761ad6` — month-end test fixture correction, based on main `adbcaf9`<br>
**Environment:** Linux, g++ 13.3.0, C++17

## Automated Checks

Run from `PersonalFinanceManager/` in a fresh source copy:

```bash
make -j2 all test
g++ -std=c++17 -Wall -Wextra -Wpedantic -Iinclude \
    -fsyntax-only tests/header_compile_check.cpp
```

| Test Program | Result | Main Coverage |
| --- | --- | --- |
| Dashboard | PASS | Wallet/total balances, limits, and display |
| DynamicArray | PASS | Allocation, copying/moving, access, insertion, and removal |
| Integration | PASS | Combined records, all reports, save/load, and recurring restart |
| Master Data | PASS | Add/edit/delete, references, IDs, and invalid input |
| Recurring | PASS | Due cycles, date windows, month-end/leap dates, and duplicate prevention |
| Statistics | PASS | Five reports, selected years, exact limits, overflow, and cleared output |
| Storage | PASS | Round-trip, corrupt data, failed-save recovery, recurring consistency, and month-end restart |
| Transactions | PASS | Income/expense validation and transaction metadata |
| Header compile check | PASS | Shared model and record interfaces compile together |

The clean normal build produced no compiler warnings. Assertions were enabled, as required by suites that use `assert`.

## Memory and Arithmetic Checks

In a separate fresh copy:

```bash
ASAN_OPTIONS=detect_leaks=0 make -j2 test \
  CXXFLAGS='-std=c++17 -Wall -Wextra -Wpedantic -g -O1 -fsanitize=address,undefined -fno-omit-frame-pointer -Iinclude'
```

All eight test programs passed without AddressSanitizer or UndefinedBehaviorSanitizer errors. The environment prevents LeakSanitizer from working under process tracing, so leak scanning was disabled; this is not a completed leak check.

## CLI Checks

Each scenario ran against the actual executable with separate practice data.

| Scenario | Expected and Observed Result |
| --- | --- |
| Setup | Cash 2000 and Bank 500; total 2500. Sources/categories created. |
| Five transactions and reports | Total income 1500, expense 420, net 1080; Dashboard total 3580. All five report screens showed the expected breakdowns. Repeated years counted once. |
| Edit/delete | Renamed source displayed on old transactions. Referenced source could not be deleted. Unused wallet could be deleted. |
| Invalid input and cancellation | Menu, ID, amount, and date errors allowed correction. Cancelling added no transaction and left save bytes unchanged. |
| Monthly setup | Income 300 and expense 50 rules saved with no end date. |
| First reopen | Exactly two due entries added; seven transactions; total 3830. |
| Second reopen | No new entries; seven transactions; total 3830; save bytes unchanged. |
| Corrupt file | Startup returned an error and preserved the invalid file's bytes. |

## Final Correction

The shared Storage fixture contains two monthly rules. `testMonthEndRecurringRoundTrip()` prepared a saved February entry for one rule but expected no new entries even though the other rule was due. The final correction isolates the day-31 rule. It retains the expected count of zero and checks that every state field remains unchanged after generation.

## Submission Cleanup Review

PR #38 is merged into main at `55d823b`. The later cleanup removes outdated planning/approval comments and commented-out preprocessor lines, fixes one indentation block, and narrows the package inputs to source, headers, tests, and the Makefile. The executable C++ tokens of all 29 source/header files match merged main; application behavior and the binary format are unchanged.

The updated README follows the supplied project-overview layout. Build/runtime files remain ignored; Markdown, PDF, and ZIP files are no longer broadly ignored inside the application folder. No tracked application file is a generated executable, personal save, temporary file, or forbidden STL collection container.

A new clean build after cleanup passed all eight suites and the header check with no compiler warnings. All eight CLI scenarios also passed. The final extracted-package checks and exact archive revision are recorded in the local handoff logs and `SOURCE_REVISION.txt`.

## Package Verification

The release source archive is built from explicitly selected tracked files. Extraction checks confirm that it contains source, headers, tests, build instructions, and final report/work-division/checklist documents. Executables, `.git`, personal save data, private notes, and duplicate weekly archives are excluded.

The handoff package is rebuilt and tested after extraction. Its separate `SOURCE_REVISION.txt`, file manifest, and checksum identify the exact archive. Evidence logs accompany the local handoff outside the clean source tree.

## Scope and Follow-up

These checks cover the listed Linux revision and scenarios. A fresh Windows execution has not been performed in this environment. Before final submission, verify the Windows build/save/reopen, add the YouTube link, export the required readable documents, and check the instructor's actual ZIP name/deadline.
