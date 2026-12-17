# ToDoOs

Smart CLI task manager with priorities, deadlines, multi-list support, and ZSH autocompletion.

![alt text](https://github.com/oceanspy/todoos/blob/main/todoos-screenshot0.png?raw=true)
![alt text](https://github.com/oceanspy/todoos/blob/main/todoos-screenshot1.png?raw=true)

Tested on Linux with ZSH and Oh My ZSH. A monospace font (Meslo, Ubuntu Mono) is recommended. Open an issue for bugs or suggestions.

---

# Installation

## Pre-requisites

- CMake (>3.28)
- Ninja or gcc (& build-essential)
- ZSH (recommended)
- noto-fonts-emoji

## Build & install

```bash
git clone https://github.com/oceanspy/todoos.git
cd todoos
make
sudo make install
```

## ZSH autocompletion

```bash
make omz-install && omz reload
```

## ZSH aliases & shortcuts

Copy the aliases file and load it from your `.zshrc`:

```bash
cp Linux/Zsh/zsh_todoos_aliases ~/.zsh_todoos_aliases
```

```zsh
# ~/.zshrc
source ~/.zsh_todoos_aliases
```

Then reload: `source ~/.zshrc && omz reload`

If you use the Unison sync setup, use `zsh_todoos_sync` instead — it wraps the aliases and syncs files on every todoos call.

## First launch & configuration

First launch creates the required directories and files.

- Lists are stored in `~/.todoos/`
- Config is stored in `~/.oceanspy/todoos/config.conf`

---

# Basic usage

```bash
# Show the active list
todoos

# Add an item
todoos add "My new task"

# Add with priority
todoos add -p critical "Urgent refactor"

# Add with a type
todoos add -T bug "Crash on empty list"

# Add with a chosen id (used when free, a generated one otherwise)
todoos add -i SRV1 "Server inventory"

# Add with one attached item per open item of the "computers" list
todoos add "Deploy release" -C computers

# Edit an item
todoos edit ab12 "Updated text"

# Find items
todoos find "keyword"

# Set a deadline
todoos deadline today ab12
todoos deadline 2026-08-01 ab12 cd34

# Add a detailed description (opens $EDITOR)
todoos describe ab12

# Show stats
todoos stats
```

## Status workflow

```bash
todoos start ab12      # → Started
todoos pause ab12      # → Paused
todoos complete ab12   # → Completed
todoos cancel ab12     # → Cancelled
```

## List management

```bash
todoos list                         # Show all lists
todoos list add "work"              # Create a list
todoos use "work"                   # Switch to it
todoos move ab12 cd34 --to "work"   # Move items across lists
todoos copy ab12 -t "work"          # Copy items across lists
```

## Archive & clean

```bash
todoos clean          # Archive all completed/cancelled items
todoos clean ab12     # Archive this completed/cancelled item
todoos archive ab12   # Complete and archive an item (-a for a parent and its children)
todoos --archived     # View the archive
todoos restore ab12x  # Restore an archived/deleted item
```

Archived and deleted items get a 5-char id (their 4-char id plus a random letter, e.g. `ab12` →
`ab12x`), so the active list keeps the whole 4-char id space. `restore` gives the item back its
original 4-char id when it is still free, a new one otherwise (the new id is printed).
Archived and deleted items can't be moved, copied or duplicated: restore them first.

---

# Command reference

```
todoos [flags] [options] <command> [args]
```

## Flags

| Flag                     | Description                            | Applies to                                   |
|--------------------------|----------------------------------------|----------------------------------------------|
| `-h/--help`              | Show help                              |                                              |
| `-v/--version`           | Show version                           |                                              |
| `-c/--config`            | Show config                            |                                              |
| `-A/--archived`          | Target archive                         | `show`, `find`                               |
| `-D/--deleted`           | Target deleted items                   | `show`, `find`                               |
| `-d/--described`         | Filter/include items with descriptions | `add`, `show`, `find`, `clean`               |
| `-f/--force`             | Force the action                       | `remove`, `move`, `copy`, `attach`, `detach`, `empty` |
| `-F/--force-permanently` | Delete for good (no restore)           | `remove`, `empty`                            |
| `-a/--attached`          | Include child items                    | `archive`, `clean`, status commands, `set`   |
| `-Q/--no-quit`           | Keep app alive after command           |                                              |

## Options

| Option                 | Description                        |
|------------------------|------------------------------------|
| `-l/--list {name}`     | Target a specific list             |
| `-p/--priority {name}` | Filter or set priority             |
| `-s/--status {name}`   | Filter or set status               |
| `-x/--deadline {date}` | Filter or set deadline             |
| `-t/--to {list}`       | Target list for `move` and `copy`  |
| `-t/--to {id}`         | Parent item for `add` and `attach` |
| `-t/--to {newId}`      | New id for `reassign`              |
| `-i/--id {id}`         | Id of the new item for `add`       |
| `-T/--type {type}`     | Filter `show`; type for `add`, `edit`, `append`, `prepend` |
| `-t/--to {ids}`        | Items whose type `set` changes     |
| `-C/--create-attached-from-list {list}` | `add`: attach one child per open top-level item of `{list}` (it keeps that item's priority and type; `-T` sets the type of all) |

## Lists

| Command                       | Description          |
|-------------------------------|----------------------|
| `use {list}`                  | Switch active list   |
| `list`                        | Show all lists       |
| `list add {name}`             | Create a list        |
| `list rm {name}`              | Remove a list        |
| `list mv {name} {new_name}`   | Rename a list        |
| `list copy {name} {new_name}` | Duplicate a list     |
| `list current`                | Show the active list |

## Items

| Command                 | Description                                     |
|-------------------------|-------------------------------------------------|
| `show`                  | Show items (`-p`, `-s`, `-T`, `-x`, `-A`, `-d`, `-D`) |
| `add (a) {value}`       | Add item (`-p`, `-s`, `-x`, `-d`, `-i`, `-T`)   |
| `edit (e) {id} {value}` | Edit item (`-p`, `-s`, `-x`, `-T`)              |
| `append {id} {value}`   | Append text to item (`-T`)                      |
| `prepend {id} {value}`  | Prepend text to item (`-T`)                     |
| `find (f) {word}`       | Search items (`-A`, `-d`, `-D`)                 |
| `describe (d) {id}`     | Edit item description in `$EDITOR`              |

## Item actions

| Command                       | Description                                                   |
|-------------------------------|---------------------------------------------------------------|
| `remove (rm) [-f] [-F] {ids}` | Remove items (soft delete, restorable; `-F` deletes for good) |
| `duplicate {ids}`             | Duplicate items                                               |
| `archive [-a] {ids}`          | Complete and archive (a parent needs `-a`: children too)      |
| `restore {ids}`               | Restore archived or deleted items                             |
| `reassign {id} --to {newId}`  | Choose an item's id (4 letters/digits, free in the list)      |

## Parent / child

Items can be grouped under a parent item (one level: a child cannot have children).
Children are shown right under their parent:

```
 bofp  ▲  List of tasks per service                  ○ queued    Mon 29 Jun at 13:21
 ehtu  ▲  ├─ system to follow the computers updates  ○ queued    Yesterday at 16:40
 kpzr  ▲  └─ inventory script                        ○ queued    Yesterday at 16:41
```

| Command                     | Description                                                                |
|-----------------------------|----------------------------------------------------------------------------|
| `add (a) {value} --to {id}` | Add a child item                                                           |
| `add (a) {value} -C {list}` | Add an item with one child per open top-level item of `{list}` (priority kept) |
| `attach {ids} --to {id}`    | Attach items to a parent (`-f` to move an attached item to another parent) |
| `detach {ids}`              | Detach children; on a parent, detach all its children (`-f` required)      |

- Children follow their parent: `remove -f`, `archive`, `restore`, `move` and `copy` act on the whole group.
- Removing a parent needs `-f` (soft delete with its children) or `-F` (deleted for good with its children).
- Only completed or cancelled items go to the archive. `archive` completes the item first (a cancelled one
  stays cancelled); on a parent it needs `-a`, and completes the open children too.
- `clean` keeps children and parents that still have children. With `-a`, finished children are archived
  too, and a finished parent goes with its children once none of them is open.
- A child moved or copied on its own becomes a top-level item in the target list.

## Transfer

| Command                       | Description                       |
|-------------------------------|-----------------------------------|
| `move (mv) {ids} --to {list}` | Move items to another list (`-f`) |
| `copy (cp) {ids} --to {list}` | Copy items to another list (`-f`) |

## Priority

| Command                         | Description    |
|---------------------------------|----------------|
| `priority (p) {priority} {ids}` | Set priority   |
| `increase (inc) [1-4] {ids}`    | Raise priority |
| `decrease (dec) [1-4] {ids}`    | Lower priority |

Priority levels, lowest to highest: `optional` · `minor` · `normal` · `major` · `critical`.
New items are `major`, so most work sits at the top; `critical` is kept to pin items above it.
The former names (`low` · `medium` · `high` · `urgent`) are still accepted.

| Priority   | Icon | With a description | Color              |
|------------|------|--------------------|--------------------|
| `optional` | `✦`  | `✧`                | light gray         |
| `minor`    | `▸`  | `▹`                | blue               |
| `normal`   | `◆`  | `◇`                | green              |
| `major`    | `▲`  | `△`                | yellow             |
| `critical` | `▣`  | `▢`                | white (text color) |

An item with a description shows the hollow icon, and a mark in the color of its title: the icon and the
description's line count (`12 ln ✎`, then `1k ln`…`99k ln`, `+99k ln`, right-aligned) before the status on wide terminals
(more than 120 columns), `✎` at the end of the first line otherwise. The mark
takes no room in a list without described items. Its icon is set by `descriptionIcon` in the config.

## Type

| Command                             | Description                                      |
|-------------------------------------|--------------------------------------------------|
| `set {type} --to {ids}`             | Set the type of items (`-a`: their children too) |
| `type` / `type list`                | Show the types                                   |
| `type add {slug} {color} [{name}]`  | Add a type                                       |
| `type remove {slug}`                | Remove a type                                    |

Types: `default`, built in, plus the types of the catalogue. New items are `default`,
unless given `-T/--type`, which `edit`, `append` and `prepend` also take (`todoos e ab12 -T bug` alone changes
only the type); `set default --to {ids}` removes a type. `quick` is for small things done in a few
minutes, `chore` for routine upkeep, `external` for items that wait on something outside the list (gray, like
closed items).

A gray line `│` runs down from the separator (`┌───`), in its own column before the ids. A typed item thickens
it (`┃`, in the type color) and shows `· {name}` in italic right after its title (`· Feature`); once the item is
completed or cancelled, both turn gray.

Each type has a slug, typed in commands and kept on the items, and a name, shown after the title. The catalogue
starts with these:

| Slug       | Shown as   | Color                         |
|------------|------------|-------------------------------|
| `default`  | (nothing)  |                               |
| `feature`  | `Feature`  | light blue                    |
| `bug`      | `Bug`      | red                           |
| `quick`    | `Quick`    | light yellow                  |
| `chore`    | `Chore`    | yellow (brown in most themes) |
| `external` | `External` | gray                          |

```
todoos type add spike light-cyan            # shown as "· Spike"
todoos type add ops magenta "Operations"    # the name is optional, the slug capitalized otherwise
todoos type remove spike
```

- The slug: lowercase letters, digits and `-`, up to 20 characters. The color: `red`, `light-red`, `green`,
  `light-green`, `yellow`, `light-yellow`, `blue`, `light-blue`, `magenta`, `light-magenta`, `cyan`, `light-cyan`,
  `gray`, `light-gray`, `white` (terminal colors: they follow the theme).
- `type remove` keeps the type: it can't be given any more, but the items that have it still show it. `type add`
  with the same slug brings it back. `default` can't be removed.
- The catalogue is `.types.json` in the data directory, next to `list.json`, so it syncs with the lists. It is
  written with the types above the first time it is needed. An item whose type is not in the catalogue shows its
  slug in gray.

## Deadline

```bash
todoos deadline {date} {ids}
```

Accepted formats:
- Absolute: `YYYY-MM-DD`, `MM-DD`, `DD`
- Keywords: `today`, `tomorrow`, `next-week`, `next-month`, `next-year`
- Relative: `1d`, `1w`, `1m`, `1y`, `Xday(s)`, `Xweek(s)`, `Xmonth(s)`, `Xyear(s)`
- Remove: `reset` or `none`

## Status

| Command            | Result                    |
|--------------------|---------------------------|
| `queue {ids}`      | → Queued                  |
| `start {ids}`      | → Started                 |
| `triage {ids}`     | → Triaged                 |
| `pause {ids}`      | → Paused                  |
| `block {ids}`      | → Blocked                 |
| `complete {ids}`   | → Completed               |
| `cancel {ids}`     | → Cancelled               |
| `reset {ids\|all}` | → Queued, clears deadline |

## Bulk

| Command       | Description                                                                                    |
|---------------|------------------------------------------------------------------------------------------------|
| `clean`       | Archive all completed/cancelled items (`-d` include described items, `-a` include child items) |
| `clean {ids}` | Archive these completed/cancelled items (`-a` for a parent and its closed children)            |
| `empty -f`    | Empty the list into the archive (open items are cancelled)                                     |
| `empty -F`    | Empty the list, items deleted for good (no restore)                                            |

## Built-in shortcuts

| Shortcut        | Expands to         |
|-----------------|--------------------|
| `create`        | `add`              |
| `up` / `upper`  | `increase`         |
| `low` / `lower` | `decrease`         |
| `current`       | `list current`     |
| `all`           | `show` (all items) |
| `done`          | `complete`         |
| `dln`           | `deadline`         |
| `desc`          | `describe`         |
| `search` / `s`  | `find`             |

> Item IDs are 4-character identifiers. Multiple IDs are space-separated: `ab12 cd34 ef56`

---

# ZSH aliases

After installing `zsh_todoos_aliases`:

| Alias  | Command                             |
|--------|-------------------------------------|
| `t`    | `todoos`                            |
| `tu`   | `todoos use`                        |
| `ta`   | `todoos add`                        |
| `taj`  | `todoos add -p major`               |
| `tan`  | `todoos add -p normal`              |
| `tam`  | `todoos add -p minor`               |
| `tao`  | `todoos add -p optional`            |
| `tac`  | `todoos add -p critical`            |
| `td`   | `todoos -l default`                 |
| `tdaj` | `todoos -l default add -p major`    |
| `tdan` | `todoos -l default add -p normal`   |
| `tdam` | `todoos -l default add -p minor`    |
| `tdao` | `todoos -l default add -p optional` |
| `tdac` | `todoos -l default add -p critical` |

---

# Configuration

`~/.oceanspy/todoos/config.conf`:

```bash
# Storage path for list files (default: ~/.todoos/)
appDirStorage:

# Storage format: csv | json  (recommended: csv)
fileDataStorageType: csv

# Default list name
defaultList: default

# Theme: default
theme: default

# Max row width in chars (0 = use terminal width)
consoleRowMaxLength: 0

# Auto-archive items when completed/cancelled: true | false
archiveWhenCompleted: false

# ID generation style: letters-lowercase | letters | random
idRandomGenerationType: letters-lowercase

# Icon marking an item with a description (default ✎, any font). With a Nerd Font, e.g. 󰈙
descriptionIcon: ✎
```

---

# Sync

To sync lists across devices on Linux, a Unison configuration is available in the `Linux/` directory. See `Linux/sync/unison.md` for setup instructions.
