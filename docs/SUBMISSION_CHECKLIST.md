# Submission Checklist

**Group 06 — Personal Finance Manager**<br>
**Updated:** 3 December 2026

Code checks passed on `1761ad6`, merged into main through PR #38 at `55d823b`. The subsequent comment/format cleanup preserves the executable C++ tokens and passes the same eight test programs. The source package can be prepared now; the final upload still needs the items marked below.

## Package Contents

| Item | Location | Status |
| --- | --- | --- |
| C++ source and headers | `PersonalFinanceManager/src/`, `include/` | Ready |
| Tests and build instructions | `tests/`, `Makefile`, root `README.md` | Ready |
| User instructions | `USER_GUIDE.md` | Ready |
| Final project report | `docs/FINAL_REPORT.md` | Markdown prepared; export to a readable document before submission |
| Work division | `docs/WORK_DIVISION.md` | Markdown prepared; export with the report |
| Test results and limitations | `docs/VALIDATION.md` | Recorded for the checked Linux revision |
| YouTube demonstration | Link in README and Final Report | Pending recording and verified link |
| Current weekly submission | Three Markdown files plus readable versions | Confirm all member declarations/evidence and complete the separate weekly package |
| Official final ZIP name/deadline | Course announcement | Confirm before upload; the example name in the assignment is not a confirmed group-specific name |

The Final Report covers the title page, overview, requirements, design, implementation, tests, limitations, and future improvements. The Work Division lists actual members, responsibilities, and collaboration tools.

## Clean Source Package

Include source, headers, tests, Makefile, README, User Guide, final documents, and the current technical guides. Keep weekly submissions/evidence in their separate submission folders or linked Drive location.

Exclude `.git`, `build/`, executables, object files, personal `data/finance.bin`, temporary backups, editor files, private preparation notes, and duplicate ZIPs. Create the package from tracked source files rather than zipping the entire working folder.

After committing the intended files, run from the repository root on Linux:

```bash
bash scripts/package_submission.sh
```

This requires Git, tar, zip, and sha256sum. The source ZIP and checksum are written to the ignored `SUBMISSION_STAGING/` folder. The script packages `HEAD`, so uncommitted changes are excluded. `SOURCE_REVISION.txt` identifies the revision and `CONTENTS.txt` lists the included files.

## Before Upload

1. PR #38 is merged. Review/merge the final README and submission cleanup, then record the revision used for the upload.
2. Extract the source ZIP in a new folder. From `PersonalFinanceManager/`, run `make` and `make test`; run `./build/pfm` with fresh data.
3. On Windows, follow the README build command and check save/reopen, including replacement of an existing save.
4. Record the shared demonstration covering every required function, upload to YouTube, and check viewer access.
5. Add the actual video link to README and Final Report. Export the report/work division to the agreed readable format.
6. Complete this week's three-file report set and readable versions using confirmed member inputs. Preserve earlier weekly records.
7. Rebuild the final archive after these changes. Check its contents, official filename, and deadline before uploading.

A source-only handoff archive is not the completed instructor submission while the video or required document exports are missing.
