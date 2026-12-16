#!/usr/bin/env python3
"""One-shot migration: add the `type` column to every stored item.

Items now have a type (feature, bug...). Each stored row gets a `type` column right before the status,
set to `default` (the type of an item that has none):

  before: id, parent_id, value, priority, status, dueAt, closedAt, createdAt, updatedAt
  after:  id, parent_id, value, priority, type, status, dueAt, closedAt, createdAt, updatedAt

Every list file is converted: active `<list>`, `.archive_<list>` and `.del_<list>`, `.csv` and `.json`.
Only 9-column rows are changed (`default` is inserted), every other row and every other byte is kept as is.
Rows without the parent_id column (8 columns) are left alone: run scripts/migrate-parent-id.py first.
Line order is kept, so running it on two synced machines gives identical results.
It is idempotent: a second run changes nothing. Descriptions are not touched.

Rollout: run it on one machine, let the sync finish, then install the new todoos binary everywhere.

Usage:
  scripts/migrate-type.py --dry-run      # show what would change
  scripts/migrate-type.py                # migrate (backup folder is printed)
  scripts/migrate-type.py --dir PATH     # data dir (default: appDirStorage from config)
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
ROW_SIZE_WITHOUT_TYPE = 9
ROW_SIZE_WITHOUT_PARENT_ID = 8
# The type goes right before the status: after id, parent_id, value, priority
TYPE_INDEX = 4
DEFAULT_TYPE = "default"
OLD_CSV_HEADER = "# ID,PARENT_ID,VALUE,PRIORITY,STATUS,"
NEW_CSV_HEADER = "# ID,PARENT_ID,VALUE,PRIORITY,TYPE,STATUS,"


def default_data_dir():
    if CONFIG_FILE.exists():
        for line in CONFIG_FILE.read_text(encoding="utf-8").splitlines():
            key, _, value = line.partition(":")
            if key.strip() == "appDirStorage" and value.strip():
                return Path(value.strip().strip('"')).expanduser()
    return DEFAULT_DATA_DIR


def list_files(data_dir):
    """Active, archive and delete list files (top level only: backup folders are skipped)."""
    return [
        path
        for path in sorted(data_dir.iterdir())
        if path.is_file() and path.suffix in EXTENSIONS
    ]


# ---- rewriting rows --------------------------------------------------------------------------


def csv_separators(line):
    """Positions of the commas that separate fields. Same rule as CsvSerializer::read: commas outside
    double quotes separate the fields."""
    in_string = False
    positions = []
    for index, char in enumerate(line.rstrip("\r\n")):
        if char == '"':
            in_string = not in_string
        elif char == "," and not in_string:
            positions.append(index)
    return positions


def migrate_csv(path):
    """Inserts `default` before the status of each 9-column line; every other byte is kept."""
    changed = 0
    without_parent_id = 0
    out = []
    for line in path.read_text(encoding="utf-8").splitlines(keepends=True):
        if line.startswith(OLD_CSV_HEADER):
            out.append(NEW_CSV_HEADER + line[len(OLD_CSV_HEADER) :])
            continue
        separators = csv_separators(line)
        if not line.strip() or line.startswith("#") or len(separators) + 1 != ROW_SIZE_WITHOUT_TYPE:
            if line.strip() and not line.startswith("#") and len(separators) + 1 == ROW_SIZE_WITHOUT_PARENT_ID:
                without_parent_id += 1
            out.append(line)
            continue
        # The comma between the priority and the status: the type goes right after it
        comma = separators[TYPE_INDEX - 1]
        out.append(line[: comma + 1] + DEFAULT_TYPE + "," + line[comma + 1 :])
        changed += 1
    return "".join(out), changed, without_parent_id


def migrate_json(path):
    text = path.read_text(encoding="utf-8").strip()
    rows = json.loads(text) if text else []
    if not isinstance(rows, list):
        return None, 0, 0
    changed = 0
    without_parent_id = 0
    for row in rows:
        if isinstance(row, list) and len(row) == ROW_SIZE_WITHOUT_TYPE:
            row.insert(TYPE_INDEX, DEFAULT_TYPE)
            changed += 1
        elif isinstance(row, list) and len(row) == ROW_SIZE_WITHOUT_PARENT_ID:
            without_parent_id += 1
    return json.dumps(rows, indent=4, ensure_ascii=False), changed, without_parent_id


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

    backup_dir = data_dir / f".migrate-type-backup-{time.strftime('%Y%m%d-%H%M%S')}"
    total_rows = 0
    total_files = 0
    total_without_parent_id = 0

    for path in list_files(data_dir):
        migrate = migrate_csv if path.suffix == ".csv" else migrate_json
        try:
            new_content, changed, without_parent_id = migrate(path)
        except (ValueError, UnicodeDecodeError) as error:
            print(f"WARNING: {path.name} skipped, it could not be read ({error})")
            continue

        total_without_parent_id += without_parent_id
        original = path.read_text(encoding="utf-8")
        if not changed and (new_content is None or path.suffix == ".json" or new_content == original):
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

    if total_without_parent_id:
        print(
            f"WARNING: {total_without_parent_id} row(s) have no parent_id column yet: run "
            "scripts/migrate-parent-id.py, then this script again."
        )


if __name__ == "__main__":
    main()
