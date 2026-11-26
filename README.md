# To-Do List and Task Manager

**Project 10 – DSA Projects**
**Main DSA Concepts:** Singly Linked List, Sorting
**Language:** C

## About
A console-based task manager. Every task is stored as a node in a singly linked list, so tasks can be added, edited, deleted, sorted and searched without using arrays.

## Task Structure
| Field    | Description                          |
|----------|--------------------------------------|
| id       | Auto-generated unique number         |
| title    | Task name                            |
| priority | 1 = High, 2 = Medium, 3 = Low        |
| deadline | Date in `YYYY-MM-DD` format (validated) |
| status   | Pending or Completed                 |

## Modules
1. **Task Creation** – add a task at the beginning, at the end, or at a chosen position.
2. **Task Update and Deletion** – edit a task, mark it completed, delete one task, delete all completed tasks.
3. **Task Sorting** – sort by priority, deadline or title (bubble sort on the linked list).
4. **Task Display and Filter** – show all, pending or completed tasks; search by keyword (case-insensitive); summary counts.

## How to Compile and Run
```
gcc todo_manager.c -o todo
./todo
```
On Windows (MinGW): `gcc todo_manager.c -o todo.exe` then `todo.exe`

## Usage
Use the main menu to pick a module (1–4), then choose an option inside it. Enter `0` to go back or exit.

Sample flow:
1. Main Menu → `1` (Task Creation) → `2` (Add at end) → enter title, priority, deadline.
2. Main Menu → `3` (Sorting) → `1` (by priority) to see High-priority tasks first.
3. Main Menu → `2` (Update/Delete) → `2` to mark a task completed.
4. Main Menu → `4` (Display) → `2` to list only pending tasks.

## Complexity
| Operation            | Time      |
|----------------------|-----------|
| Add at beginning     | O(1)      |
| Add at end / position| O(n)      |
| Edit / delete / search | O(n)    |
| Sort (bubble sort)   | O(n²)     |

## Files
- `todo_manager.c` – complete source code
- `README.md` – this file
