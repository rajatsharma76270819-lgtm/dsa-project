# To Do List Manager (C Language)

A terminal-based To Do List Manager developed in C using fundamental Data Structures and Algorithms (DSA) concepts: Singly Linked List, Stack, Linear Search, and Bubble Sort.

---

## 👥 Team Members

| Roll Number | Student Name |
|-------------|--------------|
| `25EGJIT023` | Rajat Sharma |
| `25EGJIT024` | Raksha Parashar |
| `25EGJIT025` | Rohit Kumar Chandel |
| `25EGJIT026` | Tushar Sharma |

---

## 📌 Project Overview & Module Breakdown

This project is divided into 4 distinct modules as per the DSA project curriculum:

### 1. Task Creation and Storage Module
* **Add Task:** Accepts `Title`, `Priority` (High / Medium / Low) and `Due Date` and stores the task as a node in a **singly linked list**.
* **Input Validation:** Rejects empty titles, invalid dates (wrong day/month, leap years handled) and past due dates.
* **Edit Task:** Changes the title, priority or due date of an existing task by ID.
* **Delete Task:** Removes a node from the linked list and pushes it onto the **Undo stack**.
* **Undo Last Delete:** Pops the stack and restores the most recently deleted task with its original ID.

### 2. Display and Status Module
* **Display All Tasks:** Prints every task in a formatted ASCII table with status (`Pending`, `Completed`, `OVERDUE`).
* **Mark Complete / Pending:** Toggles the status of a task by ID.
* **Task Summary:** Total, completed, pending, overdue, high-priority pending and completion percentage.

### 3. Search Module
* **Search by Task ID:** Uses **Linear Search** on the linked list.
* **Search by Keyword:** Case-insensitive search inside task titles.
* **Filter by Priority:** Lists all High, Medium or Low priority tasks.
* **Error Handling:** Gracefully reports `Task Not Found` scenarios.

### 4. Sorting and Prioritization Module
* **Sort by Priority:** High to Low, with earlier due date first for equal priority.
* **Sort by Due Date:** Earliest deadline first.
* **Sort by Title:** Alphabetical order (A-Z), case-insensitive.
* **Show Overdue Tasks:** Lists pending tasks whose due date has already passed.

---

## 🛠️ DSA Concepts Implemented

* **Structures (`struct`):** `Task` encapsulates id, title, priority, due date and status.
* **Singly Linked List:** Dynamic storage with insertion at tail, deletion by ID and memory release with `free()`.
* **Stack (LIFO):** Array-based stack with `push` and `pop` for the Undo Delete feature.
* **Linear Search:** O(n) search by ID and by keyword.
* **Bubble Sort:** O(n²) comparison sort on the linked list (with early-exit), using function pointers as comparators for priority, due date and title.
* **Dynamic Memory Allocation:** `malloc` / `free` with allocation failure checks.
* **Input Stream Handling:** Safe reading with `fgets` + `strtol` preventing infinite input loops or buffer overflow.

---

## 🚀 How to Compile and Run

### 1. Prerequisites
* A C compiler like `gcc` (MinGW / MSYS2 / Clang / Linux GCC).

### 2. Compilation
Open your terminal in the project directory and run:
```bash
gcc main.c -o todo_manager
```

### 3. Execution
* **On Windows:**
  ```bash
  todo_manager.exe
  ```
* **On Linux / macOS:**
  ```bash
  ./todo_manager
  ```

> 💡 **Tip:** Choose option `15` (Load Demo Data) to instantly add 8 sample tasks (including 2 overdue) and test all modules.

---

## 💻 Sample Program Menu

```text
==================================================
               TO DO LIST MANAGER
==================================================
 [Module 1: Task Creation & Storage]
   1. Add New Task
   2. Edit Task
   3. Delete Task
   4. Undo Last Delete (Stack)

 [Module 2: Display & Status]
   5. Display All Tasks
   6. Mark Task Complete / Pending
   7. Task Summary

 [Module 3: Search]
   8. Search by Task ID (Linear Search)
   9. Search by Keyword
  10. Filter by Priority

 [Module 4: Sorting & Prioritization]
  11. Sort by Priority (Bubble Sort)
  12. Sort by Due Date
  13. Sort by Title (A-Z)
  14. Show Overdue Tasks

  15. Load Demo Data
   0. Exit System
==================================================
```

---

## 📊 Sample Output (Sorted by Priority)

```text
ID    Title                                  Priority  Due Date     Status
------------------------------------------------------------------------------------
6     Group project meeting                  High      16-12-2026   Pending
1     Submit DSA assignment                  High      18-12-2026   Pending
3     Prepare for mid-sem exam               High      26-12-2026   Pending
4     Pay hostel fees                        Medium    13-12-2026   OVERDUE
8     Return library book                    Medium    15-12-2026   OVERDUE
5     Complete lab record                    Medium    17-12-2026   Completed
2     Buy notebooks and pens                 Low       21-12-2026   Pending
7     Clean room                             Low       23-12-2026   Completed
```
