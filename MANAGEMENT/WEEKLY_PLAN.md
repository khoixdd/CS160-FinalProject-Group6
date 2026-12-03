# Code Completion and Submission Plan

Updated **3 December 2026**. Code and Linux checks are complete on `1761ad6`, merged into main through PR #38 at `55d823b`. Record the shared video next week. This week's report is still required.

## Current Status

| Part | Status |
| --- | --- |
| Required application features | Implemented and connected: master data, income/expenses, Dashboard, monthly rules, binary save/load, and five reports. |
| Latest main work | PRs #33–#38 merged UI improvements, arithmetic checks, Statistics boundary tests, saved recurring-record validation, and the final test correction. |
| Final test correction | Khôi isolated the month-end Storage fixture in `1761ad6`; generation must create zero duplicates and preserve the whole state. |
| Automated checks | Clean Linux build with no warnings; all eight suites and the header compile check pass. All eight suites also pass ASan/UBSan with leak scanning disabled due to environment restrictions. |
| CLI checks | Setup, five reports, edit/delete protections, invalid input, cancellation, save/load, and two recurring restarts pass. |
| Final documents | [Final Report](../docs/FINAL_REPORT.md), [Work Division](../docs/WORK_DIVISION.md), and [Validation](../docs/VALIDATION.md) prepared in Markdown. |
| Remaining submission items | Shared YouTube video, readable report exports, confirmed weekly inputs, fresh Windows check, and official ZIP name/deadline. |

## Each Member's Next Steps

| Member | What to Send or Finish |
| --- | --- |
| Khôi | Push the reviewed final correction/documents; verify the extracted source package. Combine confirmed weekly summaries/declarations and final report exports. Add the actual YouTube link before final upload. |
| Hoàng Anh | Send setup/transaction test evidence, actual weekly work summary, and AI declaration. Prepare the master-data/transaction explanation for the shared video. |
| Tuấn | Send the Statistics/Storage work summary, test evidence, and AI declaration. Explain the five reports and final recurring validation. Remaining code work from PR #37 is complete. |
| Minh | Review the saved-data checks and test a fresh Windows build/save/reopen when available. Send actual test evidence and AI declaration; help check the extracted final package. |

Do not add unrelated features. If a new defect appears, record its revision, steps, expected result, and actual result before agreeing on a fix.

## This Week's Report

Prepare the same three Markdown files and instructor-required readable versions:

- **Weekly Report.md:** completed code, reviews/testing, remaining submission items, and next week's recording plan.
- **AI Usage Declaration.md:** each member's actual AI use, checked by that member.
- **Git Commit Log Total.md:** cumulative and per-member history, with GitHub usernames mapped to student IDs/full names. Identify any pushed branch work not yet on main.

Earlier weekly records remain unchanged. Keep screenshots and recordings in Drive, organized by member and week.

## Final Package

Follow [Submission Checklist](../docs/SUBMISSION_CHECKLIST.md). Prepare the source archive from tracked files only. Keep generated files and personal data outside it. Extract elsewhere, build, test, and run it before handoff.

One person can operate and narrate the shared video; each member prepares and verifies their own module's part. Add the accessible YouTube link and report exports, then rebuild the archive before the final upload. Use the actual filename/deadline from the course announcement.
