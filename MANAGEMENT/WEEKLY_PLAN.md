# Final Week — Completion Plan

Updated **1 December 2026**. This is the team's final project week. Focus on fixing defects, polishing the existing application, and completing the submission. The weekly report is still required this week.

Confirm the official deadline and final ZIP name from the course announcement. Dates from older plans are not submission deadlines.

## Current status

| Part | Status |
| --- | --- |
| Transactions and master data | Implemented: record income/expenses and manage wallets, sources, and categories. Transaction listing is also implemented. |
| Five required reports | All implemented and connected to the CLI. Statistics and Integration tests cover calculations and results after save/load. |
| Dashboard, monthly rules, and persistence | Implemented, including wallet balances, startup generation, duplicate prevention, and binary save/load. |
| Latest GitHub main | `e14639c`, including the Statistics date/year validation from PR #32. No open PRs at this check. |
| Simplified UI | Implemented locally on `feature/W5-A-user-friendly-cli`; awaiting commit, team review, and merge. Includes a short first-run hint. |
| Latest local checks | All seven C++ test programs and 40 scripted CLI scenarios passed. The revised first-run hint was also checked with empty and saved data. |
| Remaining defects | Money totals can overflow the signed 64-bit range. Some inconsistent saved recurring records can prevent a due entry from being generated. |
| Final submission | Final Report, Work Division, YouTube links, and a freshly extracted final package still need to be assembled or verified. |

Passing current tests does not mean the two remaining defects are fixed. Record the final manual test results against the revision actually tested.

## Work for each member

| Member | Code and testing | Submission work |
| --- | --- | --- |
| Khôi | Finish manual UI checks, commit the changes, and request review. Review Dashboard behavior when fixing overflow. Check the main workflows after merge. | Combine the Final Report and Work Division, organize demo links, and prepare this week's three report files. Record the Dashboard/UI/recurring demonstration. |
| Hoàng Anh | Review the new setup and transaction screens. Check add/edit/delete, renamed records, protected deletion, and record IDs. Help review recurring-record consistency. | Write the Master Data/Transactions explanation, record its demonstration, and send test evidence and an AI declaration. |
| Tuấn | Fix money overflow with tests. Coordinate with Khôi on Dashboard totals and with Minh and Hoàng Anh on saved recurring-record consistency. Commit each completed fix separately. | Write the Statistics explanation, demonstrate all five reports, and send test evidence and an AI declaration. |
| Minh | Help fix and review saved recurring records. Check save failures, corrupted files, reopening, and the final build on Windows if available. Help test a freshly extracted package. | Write the DynamicArray/Storage explanation, record save/load demonstrations, and send test evidence and an AI declaration. |

Keep fixes within the existing modules. Avoid adding unrelated features or rewriting working code just to change its style. If a change affects another person's module, agree on the behavior and review it together.

## Finish in this order

1. **Fix and review:** finish the UI and the two known defects. Give each fix an input that reproduced the problem and a test showing the corrected result.
2. **Merge and verify:** merge reviewed changes into `main`, then build and run all seven tests and the main CLI workflows on that revision.
3. **Clean the package:** check comments, instructions, filenames, and obsolete status notes. Exclude `.git`, build outputs, personal save data, and duplicate archives from the submission copy.
4. **Record the final application:** demonstrate every required function using the final code. Upload the videos to YouTube and check that the submitted links can be opened.
5. **Finish documents:** combine each member's explanation, actual contribution, testing results, known limitations, and future improvements.
6. **Extract and test:** create the final ZIP, extract it into a new folder, follow its README, and verify the documents and links before submission.

## This week's report is still required

Prepare the same three Markdown files used in previous weeks:

- **Weekly Report.md:** work completed this week, test results, remaining issues, and submission status.
- **AI Usage Declaration.md:** each member's actual AI use during this reporting period, combined into one file.
- **Git Commit Log Total.md:** cumulative project history and per-member logs, with GitHub usernames mapped to student IDs and full names.

Keep the previous template and add the readable PDF/HTML/slide versions required by the instructor. The group's current workflow uses Markdown plus PDF. Confirm the practical WeekID before naming the weekly package. Screenshots, videos, and test notes remain in Drive, organized by member and week.

Each member sends Khôi a short work summary, commit/PR links, actual test results, evidence links, and their AI declaration. Record only completed work; a local change is not yet a merged feature. Keep previous weekly submissions as records of their own reporting periods.

## Final submission contents

Include the source and headers, build instructions, tests/Makefile, Final Report, Work Division, and YouTube demonstration links. Keep the weekly reporting records and evidence links accessible. The final project report and this week's progress report serve different purposes; both need to be completed.

Each member checks that their contribution is described accurately and prepares to explain their own code during the oral assessment.
