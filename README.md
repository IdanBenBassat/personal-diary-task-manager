# Personal Diary & CLI Task Manager in C

An interactive, terminal-based Task Manager implemented in C. The application uses a dynamic linked list structure to manage task lifecycles, parses and writes data directly to physical storage, and provides advanced features like sorting, CSV exporting, and real-time deadline validation.

## Key Features

* **Dynamic Task Lifecycle:** Add, edit, and delete tasks dynamically managed via memory-allocated linked lists.
* **Color-Coded Console Output:** Colorized interface (Green for completed, Red for pending) for scannable status visibility (utilizing ANSI escape codes).
* **Robust File I/O:** Automatically loads existing tasks on startup and saves state adjustments directly to a database file (`tasks.txt`).
* **Multi-Criteria Sorting:** Implements bubble sort algorithms adjusted to execute distinct criteria:
  * Alphabetical (Case-insensitive)
  * Completion status combined with alphabetical ordering
  * Chronological sorting by deadline date
  * Chronological sorting by creation date
* **Real-Time Date Validation:** Parses target inputs using `<time.h>` algorithms to verify date formats (`YYYY-MM-DD`) and ensure inputted deadlines are valid future dates.
* **Export to Excel (CSV):** Automatically formats and exports active tasks to an external `.csv` file.

---

## Technical Concepts Practiced

* **Structures & Pointers:** Custom `struct` definition with self-referencing pointers to build dynamic list nodes.
* **Date & Time Calculations:** Employs `<time.h>` and `mktime()` utilities to calculate chronological intervals and validate future deadlines.
* **String Manipulations:** Uses secure string manipulation libraries (`strcpy_s`, `sscanf_s`) to handle user inputs safely and avoid buffer overflow exploits.

---

## How to Build & Run

### Compilation (GCC)
1. Clone the repository:
   ```bash
   git clone [https://github.com/IdanBenBassat/personal-diary-task-manager.git](https://github.com/IdanBenBassat/personal-diary-task-manager.git)
