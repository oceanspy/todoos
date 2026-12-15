#!/usr/bin/env python3
"""One-shot migration: rename legacy statuses and priorities to their current names in every stored item, and
close the archived items that are still open.

Statuses and priorities are stored by name. These were renamed (same level, same order):

  status    to-do     -> queued        priority  low    -> optional
            reviewing -> triaged                 medium -> minor
                                                 high   -> normal
                                                 urgent -> major

todoos still reads the old priority names (PriorityService legacy aliases), this rewrites them so the aliases
can eventually be dropped.

Only completed or cancelled items belong in the archive (the archive command now completes an item before
archiving it). Archived items still open (queued, triaged...) are marked completed, as the archive command would
have done: their closed_at is set to their updated_at when they have none.

Every list file is converted: active `<list>`, `.archive_<list>` and `.del_<list>`, `.csv` and `.json`.
Only the status, priority and closed_at fields of a row are changed, every other byte is kept as is. Rows with 9 columns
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
# Row size -> column indexes: with parent_id (9 columns) and before it (8 columns)
COLUMNS = {
    9: {"priority": 3, "status": 4, "closed_at": 6, "updated_at": 8},
    8: {"priority": 2, "status": 3, "closed_at": 5, "updated_at": 7},
}
CLOSED_STATUSES = ("completed", "cancelled")
ARCHIVE_PREFIX = ".archive_"


def migrate_row(values, is_archive):
    """{column index: new value} for a row given as its field values (strings, or JSON values)."""
    columns = COLUMNS.get(len(values))
    if columns is None:
        return {}
    changes = {}
    priority = values[columns["priority"]]
    if priority in PRIORITY_RENAMES:
        changes[columns["priority"]] = PRIORITY_RENAMES[priority]
    status = STATUS_RENAMES.get(values[columns["status"]], values[columns["status"]])
    if is_archive and status not in CLOSED_STATUSES:
        status = "completed"
        if str(values[columns["closed_at"]]).strip() in ("", "0"):
            changes[columns["closed_at"]] = values[columns["updated_at"]]
    if status != values[columns["status"]]:
        changes[columns["status"]] = status
    return changes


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
    """Replaces the changed fields of each item row; every other byte is kept."""
    is_archive = path.name.startswith(ARCHIVE_PREFIX)
    changed = 0
    out = []
    for line in path.read_text(encoding="utf-8").splitlines(keepends=True):
        body = line.rstrip("\r\n")
        ending = line[len(body) :]
        if not body.strip() or body.startswith("#"):
            out.append(line)
            continue
        spans = csv_field_spans(body)
        changes = migrate_row([body[start:end] for start, end in spans], is_archive)
        new_body = body
        # Right to left, so the spans of the fields still to replace stay valid
        for index in sorted(changes, reverse=True):
            start, end = spans[index]
            new_body = new_body[:start] + str(changes[index]) + new_body[end:]
        if new_body != body:
            changed += 1
        out.append(new_body + ending)
    return "".join(out), changed


def migrate_json(path):
    is_archive = path.name.startswith(ARCHIVE_PREFIX)
    text = path.read_text(encoding="utf-8").strip()
    rows = json.loads(text) if text else []
    if not isinstance(rows, list):
        return None, 0
    changed = 0
    for row in rows:
        if not isinstance(row, list):
            continue
        changes = migrate_row(row, is_archive)
        for index, value in changes.items():
            row[index] = value
        changed += bool(changes)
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
