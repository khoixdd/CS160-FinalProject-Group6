#!/usr/bin/env bash
set -euo pipefail

# Package the committed revision; private and generated files are not selected.
repo_root=$(git rev-parse --show-toplevel)
cd "$repo_root"
revision=$(git rev-parse HEAD)
output_root="$repo_root/SUBMISSION_STAGING"
mkdir -p "$output_root"
stage_dir=$(mktemp -d "$output_root/.package-XXXXXX")
trap 'rm -rf "$stage_dir"' EXIT

git archive --format=tar --prefix=Group06/ "$revision" \
    README.md USER_GUIDE.md docs scripts \
    PersonalFinanceManager/src PersonalFinanceManager/include \
    PersonalFinanceManager/tests PersonalFinanceManager/Makefile \
    MANAGEMENT/ARCHITECTURE.md MANAGEMENT/CLI_TEST_CASES.md \
    MANAGEMENT/CODING_RULES.md MANAGEMENT/DECISIONS.md \
    MANAGEMENT/REQUIREMENTS.md MANAGEMENT/TEAM_GUIDE.md \
    MANAGEMENT/TEST_PLAN.md MANAGEMENT/WEEKLY_PLAN.md \
    'MANAGEMENT/reference/Project - Personal Finance Manager.pdf' \
    > "$stage_dir/source.tar"
tar -xf "$stage_dir/source.tar" -C "$stage_dir"
printf 'Source revision: %s\n' "$revision" > "$stage_dir/Group06/SOURCE_REVISION.txt"
(
    cd "$stage_dir/Group06"
    find . -type f | LC_ALL=C sort > CONTENTS.txt
)

# This is a source handoff; the checklist records pending final-upload items.
archive="$output_root/Group06-Source-${revision:0:7}.zip"
(
    cd "$stage_dir"
    zip -qr source.zip Group06
)
mv "$stage_dir/source.zip" "$archive"
sha256sum "$archive" > "$archive.sha256"
printf 'Created: %s\n' "$archive"
