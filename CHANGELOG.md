# ToDoOs
## Unreleased
- Item types: `default` (built in) plus a catalogue, `.types.json` in the data directory (synced with the lists),
  written with `feature`, `bug`, `quick`, `chore`, `external` the first time it is needed. `type list`,
  `type add {slug} {color} [{name}]` and `type remove {slug}` manage it; a removed type is kept for the items that
  have it (only it can't be given any more), `type add` brings it back. An item whose type the catalogue doesn't
  know shows its slug in gray. `set {type} --to {ids}` sets the type (`--to` is
  required; `-a` gives it to their children too, closed ones included), `add … -T/--type {type}` gives it at creation (with `-C`, the attached items take it too, otherwise they keep the type of their source item), and `edit`, `append`, `prepend` take `-T` too; `show -T {type}` shows only the items of that type (a removed
  type included). A gray line `│` runs down from the
  separator (`┌───`), in its own column before the ids (titles are one column narrower); a typed item thickens
  it (`┃`, in the type color, gray once closed) and shows its name in italic right after its title (`· Feature`).
  A type has a slug (`feature`, used in commands) and a name (`Feature`, shown).
- **Breaking:** rows have a new `type` column, before the status (`… ,PRIORITY,TYPE,STATUS, …`, 10 columns).
  todoos refuses to run on lists without it: run `scripts/migrate-type.py` once (`--dry-run` to preview), it
  sets `default` on every item of every list, archive and delete list (backup kept). With a synced setup, migrate
  on one machine, let it sync, then upgrade the others: an older todoos can't read the new rows.
- Only completed or cancelled items go to the archive. `archive {ids}` now completes the item before archiving
  it (a cancelled item stays cancelled); a parent needs `-a`, which completes its open children too. `clean {ids}`
  archives the listed completed / cancelled items; without ids, `clean` still cleans the whole list. `empty`
  cancels the open items before archiving them.
- **Breaking:** `empty` needs `-f` (into the archive) or `-F` (deleted for good); alone it is refused.
- The list header reads ongoing / ended (shipped + cancelled) / deleted: `📈 ongoing   📦 ended / 🚀 shipped
  ✋ cancelled 🧹 deleted`, and the numbers add up.
- **Breaking:** the hidden completion command is renamed `commands` → `__complete`, so it no longer takes
  a name from the user's commands (`todoos commands` is now "command not found"). Reinstall
  `Linux/Zsh/_todoos` after upgrading, otherwise zsh completion stops working.
- Priority icons, one shape per level: `optional` `✦`, `minor` `▸`, `normal` `◆`, `major` `▲`, `critical` `▣`,
  in light gray / blue / green / yellow / white (standard terminal colors, they follow the terminal theme).
  The stats lines use the same icons and colors as the rows.
- Items with a description show the hollow icon (`✧ ▹ ◇ △ ▢`) and a mark in the color of their title:
  `12 ln ✎` (the description's line count, right-aligned before the icon; `1k ln`…`99k ln`, `+99k ln`) before the status on wide terminals, `✎` at the end of the first line on narrow ones. The mark
  takes no room when no item of the list has a description. New config key `descriptionIcon` for its icon
  (default `✎`, shown by any font; e.g. `󰈙` with a Nerd Font). Replaces the former `⇱` icon.
- Completed items are shown in italic, cancelled items struck through.
- Status icons are single-column symbols in the status color, one family of circles: queued `○`, started `◐`,
  triaged `⊙`, paused `◌`, blocked `⊘`, completed `●`, cancelled `⊗` (were emoji).
- Fix: titles with emoji, accents or CJK characters no longer break the columns: widths are counted in
  terminal columns (an emoji takes 2, joined emoji, flags and skin tones count as one), the same whatever
  the locale. A long word is cut between whole characters (never inside an emoji), and the next word is no
  longer glued to it.
- **Breaking:** the former status names `to-do` / `reviewing` are no longer read: run `scripts/migrate-names.py`
  on older data first. The former priority names are still read.
- The `legacy` theme is removed. A config still set to `theme: legacy` falls back to `default` with a notice:
  set `theme: default` to remove it.
- **Breaking:** priorities are renamed, same levels and order: `low` → `optional`, `medium` → `minor`,
  `high` → `normal`, `urgent` → `major`, `critical` unchanged. New items are `major` (as `urgent` before).
  The former names are still accepted (`-p urgent`, stored data). Zsh aliases follow the new names:
  `taj` / `tan` / `tam` / `tao` / `tac` (and `tda…`), replacing `tau` / `tah` / `tal`. Reload them after upgrading.
  To rewrite stored data (and the former `to-do` / `reviewing` statuses): `scripts/migrate-names.py --dry-run`,
  then `scripts/migrate-names.py`.
- `add {value} -C/--create-attached-from-list {list}`: also attach to the new item one child per open
  (not completed / cancelled) top-level item of `{list}`, with the same text and priority, status queued.
  An unknown list adds nothing; cannot be combined with `--to`.
- `add -i/--id {id}`: choose the id of a new item (4 letters or digits, upper or lower case). When it
  is already used, a generated id is given instead and a notice says so; a malformed id is refused.
- **Breaking:** the deadline option is now `-x/--deadline` (was `-i`), so `-i` can name the id of a new item.
- `reassign {id} --to {newId}`: give an active item an id you choose (4 letters or digits, upper or
  lower case, free in the list). Its children, archived/deleted children and description follow.
- Parent / child items: `add {value} --to {id}`, `attach {ids} --to {id}` (`-f` to switch an item to
  another parent), `detach {ids}` (`-f` for a parent). Children are shown under their parent and follow it on `remove -f`, `archive`, `restore`, `move`
  and `copy`. Removing a parent needs `-f` (or `-F`). `clean -a/--attached` also archives finished children.
- Fix: `clean` no longer archives items when the confirmation is not answered with `yes`.
- **Breaking (data):** every stored item gets a `parent_id` column, right after the id
  (`id, parent_id, value, priority, status, dueAt, closedAt, createdAt, updatedAt`), for parent/child items.
  **Migrate existing data before upgrading:** run `scripts/migrate-parent-id.py --dry-run`, then
  `scripts/migrate-parent-id.py` on one machine, let the sync finish, then install the new binary everywhere.
  Until then, todoos refuses to run and asks for the migration (temporary check on the current list).
- **Breaking:** `remove -f` no longer deletes items for good: `-f/--force` only forces the action.
  Use the new `-F/--force-permanently` to delete permanently. (`list rm -f` is unchanged.)
- Fix: todoos exits with 0 on success and 1 when the command fails (it always exited with 1), so
  `todoos … && …` chains work. A missing theme is now a notice, not an error.
- Zsh sync wrapper (`Linux/Zsh/zsh_todoos_sync`): `todoos`, `t`, `ta`… now return todoos' exit code
  instead of the background unison call's (always 0). Reload it after upgrading.
- **Breaking:** `move-to {list} {ids}` / `copy-to {list} {ids}` are replaced by
  `move {ids} --to {list}` / `copy {ids} --to {list}` (short option `-t`, aliases `mv` / `cp`).
- Help: archive flag shown as `-A` (was wrongly `-a`); `describe` no longer lists flags it ignores.
- **Breaking (data):** archived and deleted items now get a 5-char id (`<4-char id><[a-z]>`), so they
  no longer use up the 4-char ids of the active list. Descriptions follow the renamed item.
  `restore` gives back the original 4-char id when free, otherwise a new one (printed).
  The ID column widens to 7 chars when showing archived/deleted items.
  **Migrate existing data before upgrading:** run `scripts/migrate-archive-ids.py --dry-run`, then
  `scripts/migrate-archive-ids.py` on one machine, let the sync finish, then install the new binary
  everywhere. Existing archived ids become `<id>a`, deleted ids `<id>d` (next free letter on conflict).
  Until then, todoos refuses to run and asks for the migration (temporary check on the current list).
- Move, copy and duplicate are rejected for archived/deleted items (restore them first).
- Auto-archive on completion only applies to active items (it used to duplicate archived ones).
- Fix: id generation no longer returns a colliding id after 50 failed attempts; it raises an error.

## v.0.1.0
- Initial pre-release version
