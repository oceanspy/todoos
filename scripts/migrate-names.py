#!/usr/bin/env python3
"""One-shot migration: rename legacy statuses and priorities to their current names in every stored item.

Statuses and priorities are stored by name. These were renamed (same level, same order):

  status    to-do     -> queued        priority  low    -> optional
            reviewing -> triaged                 medium -> minor
                                                 high   -> normal
                                                 urgent -> major

todoos still reads the old names (StatusService / PriorityService legacy aliases), this rewrites
them so the aliases can eventually be dropped.

Every list file is converted: active `<list>`, `.archive_<list>` and `.del_<list>`, `.csv` and `.json`.
Only the status and priority fields of a row are changed, every other byte is kept as is. Rows with 9 columns
(with parent_id) and 8 columns (before the parent_id migration) are both handled.
It is idempotent: a second run changes nothing. Descriptions are not touched.

Usage:
  scripts/migrate-names.py --dry-run      # show what would change
  scripts/migrate-names.py                # migrate (backup folder is printed)
  scripts/migrate-names.py --dir PATH     # data dir (default: appDirStorage from config)
"""

import argparse
import json
import shutil
import sys
import time
from pathlib import Path

CONFIG_FILE = Path.home() / ".oceanspy" / "todoos" / "config.conf"
DEFAULT_DATA_DIR = Path.home() / ".todoos"
EXTENSIONS = (".csv", ".json")
STATUS_RENAMES = {"to-do": "queued", "reviewing": "triaged"}
PRIORITY_RENAMES = {"low": "optional", "medium": "minor", "high": "normal", "urgent": "major"}
# Row size -> (column index, renames): with parent_id (9 columns) and before it (8 columns)
COLUMNS = {
    9: ((3, PRIORITY_RENAMES), (4, STATUS_RENAMES)),
    8: ((2, PRIORITY_RENAMES), (3, STATUS_RENAMES)),
}


def default_data_dir():
    if CONFIG_FILE.exists():
        for line in CONFIG_FILE.read_text(encoding="utf-8").splitlines():
            key, _, value = line.partition(":")
            if key.strip() == "appDirStorage" and value.strip():
                return Path(value.strip().strip('"')).expanduser()
    return DEFAULT_DATA_DIR


def list_files(data_dir):
    """Active, archive and delete list files (top level only: backup folders are skipped)."""
    return [path for path in sorted(data_dir.iterdir()) if path.is_file() and path.suffix in EXTENSIONS]


# ---- rewriting rows --------------------------------------------------------------------------


def csv_field_spans(line):
    """(start, end) of each field. Same rule as CsvSerializer::read: commas outside quotes split."""
    spans = []
    in_string = False
    start = 0
    for i, char in enumerate(line):
        if char == '"':
            in_string = not in_string
        elif char == "," and not in_string:
            spans.append((start, i))
            start = i + 1
    spans.append((start, len(line)))
    return spans


def migrate_csv(path):
    """Replaces the status and priority fields of each item row; every other byte is kept."""
    changed = 0
    out = []
    for line in path.read_text(encoding="utf-8").splitlines(keepends=True):
        body = line.rstrip("\r\n")
        ending = line[len(body) :]
        if not body.strip() or body.startswith("#"):
            out.append(line)
            continue
        spans = csv_field_spans(body)
        new_body = body
        # Right to left, so the spans of the fields still to replace stay valid
        for index, renames in sorted(COLUMNS.get(len(spans), ()), reverse=True):
            start, end = spans[index]
            new_value = renames.get(body[start:end])
            if new_value is not None:
                new_body = new_body[:start] + new_value + new_body[end:]
        if new_body != body:
            changed += 1
        out.append(new_body + ending)
    return "".join(out), changed


def migrate_json(path):
    text = path.read_text(encoding="utf-8").strip()
    rows = json.loads(text) if text else []
    if not isinstance(rows, list):
        return None, 0
    changed = 0
    for row in rows:
        if not isinstance(row, list):
            continue
        row_changed = False
        for index, renames in COLUMNS.get(len(row), ()):
            if row[index] in renames:
                row[index] = renames[row[index]]
                row_changed = True
        changed += row_changed
    return json.dumps(rows, indent=4, ensure_ascii=False), changed


# ---- main ------------------------------------------------------------------------------------


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--dir", type=Path, default=None, help="todoos data directory")
    parser.add_argument("--dry-run", action="store_true", help="only print what would change")
    args = parser.parse_args()

    data_dir = (args.dir or default_data_dir()).expanduser()
    if not data_dir.is_dir():
        sys.exit(f"Data directory not found: {data_dir}")

    print(f"Data directory: {data_dir}{'  (dry run)' if args.dry_run else ''}")

    backup_dir = data_dir / f".migrate-names-backup-{time.strftime('%Y%m%d-%H%M%S')}"
    total_rows = 0
    total_files = 0

    for path in list_files(data_dir):
        migrate = migrate_csv if path.suffix == ".csv" else migrate_json
        try:
            new_content, changed = migrate(path)
        except (ValueError, UnicodeDecodeError) as error:
            print(f"WARNING: {path.name} skipped, it could not be read ({error})")
            continue

        if not changed:
            continue

        total_files += 1
        total_rows += changed
        print(f"  {path.name}: {changed} row(s)")

        if args.dry_run:
            continue

        backup_dir.mkdir(exist_ok=True)
        shutil.copy2(path, backup_dir / path.name)
        path.write_text(new_content, encoding="utf-8")

    if total_files == 0:
        print("Nothing to migrate.")
    elif args.dry_run:
        print(f"Would migrate {total_rows} row(s) in {total_files} file(s).")
    else:
        print(f"Migrated {total_rows} row(s) in {total_files} file(s). Backup: {backup_dir}")


if __name__ == "__main__":
    main()
