/*
 * ============================================================
 *  TO DO LIST MANAGER (C Language)
 *  DSA Concepts: Singly Linked List, Stack (Undo), Linear Search,
 *                Bubble Sort
 * ============================================================
 *  Team Members:
 *    25EGJIT023 - Rajat Sharma
 *    25EGJIT024 - Raksha Parashar
 *    25EGJIT025 - Rohit Kumar Chandel
 *    25EGJIT026 - Tushar Sharma
 * ============================================================
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define TITLE_LEN 61
#define MAX_UNDO  20

/* ---------------- Linked list node ---------------- */
typedef struct Task {
    int  id;
    char title[TITLE_LEN];
    int  priority;              /* 1 = High, 2 = Medium, 3 = Low */
    int  due;                   /* stored as YYYYMMDD so dates compare easily */
    int  done;                  /* 0 = pending, 1 = completed */
    struct Task *next;
} Task;

Task *head   = NULL;            /* head of the linked list */
int   nextId = 1;               /* IDs are never reused */

/* ---------------- Stack for Undo Delete (array based) ---------------- */
Task undoStack[MAX_UNDO];
int  undoTop = -1;

static const char *PRIORITY_NAMES[] = { "", "High", "Medium", "Low" };

/* ---------------- Safe input helpers ---------------- */
void readLine(char *buf, int size) {
    if (fgets(buf, size, stdin) == NULL) {       /* end of input: quit cleanly */
        printf("\n");
        exit(0);
    }
    size_t len = strlen(buf);
    if (len > 0 && buf[len - 1] == '\n') {
        buf[len - 1] = '\0';
    } else {
        int c;
        while ((c = getchar()) != '\n' && c != EOF) { }   /* discard extra input */
    }
}

int readInt(const char *prompt, int min, int max) {
    char buf[64];
    char *end;
    long val;
    while (1) {
        printf("%s", prompt);
        readLine(buf, sizeof(buf));
        val = strtol(buf, &end, 10);
        if (end != buf && *end == '\0' && val >= min && val <= max)
            return (int)val;
        printf("  [!] Invalid input. Enter a number between %d and %d.\n", min, max);
    }
}

void pressEnter(void) {
    char buf[8];
    printf("\nPress Enter to continue...");
    readLine(buf, sizeof(buf));
}

void printLine(char ch, int n) {
    int i;
    for (i = 0; i < n; i++) putchar(ch);
    putchar('\n');
}

void trim(char *s) {
    int start = 0, end = (int)strlen(s) - 1;
    while (s[start] && isspace((unsigned char)s[start])) start++;
    while (end >= start && isspace((unsigned char)s[end])) end--;
    memmove(s, s + start, (size_t)(end - start + 1));
    s[end - start + 1] = '\0';
}

void toLowerStr(const char *src, char *dst) {
    int i;
    for (i = 0; src[i] != '\0'; i++) dst[i] = (char)tolower((unsigned char)src[i]);
    dst[i] = '\0';
}

int compareNoCase(const char *a, const char *b) {
    while (*a && *b) {
        int x = tolower((unsigned char)*a), y = tolower((unsigned char)*b);
        if (x != y) return x - y;
        a++; b++;
    }
    return tolower((unsigned char)*a) - tolower((unsigned char)*b);
}

/* ---------------- Date helpers ---------------- */
int getToday(void) {
    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    return (t->tm_year + 1900) * 10000 + (t->tm_mon + 1) * 100 + t->tm_mday;
}

int dateAfterDays(int offset) {
    time_t now = time(NULL);
    struct tm t = *localtime(&now);
    t.tm_mday += offset;
    mktime(&t);
    return (t.tm_year + 1900) * 10000 + (t.tm_mon + 1) * 100 + t.tm_mday;
}

int isValidDate(int d, int m, int y) {
    static const int days[] = { 0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
    int maxDay;
    if (y < 2000 || y > 2100 || m < 1 || m > 12 || d < 1) return 0;
    maxDay = days[m];
    if (m == 2 && ((y % 4 == 0 && y % 100 != 0) || y % 400 == 0)) maxDay = 29;
    return d <= maxDay;
}

void formatDate(int due, char *buf) {
    sprintf(buf, "%02d-%02d-%04d", due % 100, (due / 100) % 100, due / 10000);
}

/* asks until a valid date (today or later) is entered; returns YYYYMMDD */
int readDueDate(void) {
    char buf[32];
    int d, m, y, today = getToday();
    while (1) {
        printf("Enter due date (DD-MM-YYYY): ");
        readLine(buf, sizeof(buf));
        if (sscanf(buf, "%d-%d-%d", &d, &m, &y) == 3 && isValidDate(d, m, y)) {
            int due = y * 10000 + m * 100 + d;
            if (due >= today) return due;
            printf("  [!] Due date cannot be in the past.\n");
        } else {
            printf("  [!] Invalid date. Use DD-MM-YYYY (e.g. 25-12-2026).\n");
        }
    }
}

void readTitle(char *dest) {
    do {
        printf("Enter task title: ");
        readLine(dest, TITLE_LEN);
        trim(dest);
        if (strlen(dest) == 0) printf("  [!] Title cannot be empty.\n");
    } while (strlen(dest) == 0);
}

int readPriority(void) {
    printf("  1. High   2. Medium   3. Low\n");
    return readInt("Select priority (1-3): ", 1, 3);
}

/* ============================================================
 *  LINKED LIST OPERATIONS
 * ============================================================ */
Task *createNode(const char *title, int priority, int due, int done) {
    Task *node = (Task *)malloc(sizeof(Task));
    if (node == NULL) {
        printf("[!] Memory allocation failed.\n");
        return NULL;
    }
    node->id = nextId++;
    strncpy(node->title, title, TITLE_LEN - 1);
    node->title[TITLE_LEN - 1] = '\0';
    node->priority = priority;
    node->due = due;
    node->done = done;
    node->next = NULL;
    return node;
}

void appendNode(Task *node) {                 /* insert at the tail */
    Task *cur;
    if (head == NULL) { head = node; return; }
    cur = head;
    while (cur->next != NULL) cur = cur->next;
    cur->next = node;
}

Task *findById(int id) {                      /* Linear Search */
    Task *cur = head;
    while (cur != NULL) {
        if (cur->id == id) return cur;
        cur = cur->next;
    }
    return NULL;
}

int countTasks(void) {
    int c = 0;
    Task *cur = head;
    while (cur != NULL) { c++; cur = cur->next; }
    return c;
}

void freeList(void) {
    Task *cur = head, *tmp;
    while (cur != NULL) {
        tmp = cur;
        cur = cur->next;
        free(tmp);
    }
    head = NULL;
}

/* ---------------- Stack operations (Undo) ---------------- */
void pushUndo(const Task *t) {
    int i;
    if (undoTop == MAX_UNDO - 1) {            /* stack full: drop the oldest */
        for (i = 1; i < MAX_UNDO; i++) undoStack[i - 1] = undoStack[i];
        undoTop--;
    }
    undoStack[++undoTop] = *t;
}

int popUndo(Task *out) {
    if (undoTop < 0) return 0;
    *out = undoStack[undoTop--];
    return 1;
}

/* ---------------- Display helpers ---------------- */
void printTableHeader(void) {
    printLine('-', 84);
    printf("%-5s %-38s %-9s %-12s %-14s\n", "ID", "Title", "Priority", "Due Date", "Status");
    printLine('-', 84);
}

void printTaskRow(const Task *t) {
    char dateStr[16];
    const char *status;
    formatDate(t->due, dateStr);
    if (t->done) status = "Completed";
    else if (t->due < getToday()) status = "OVERDUE";
    else status = "Pending";
    printf("%-5d %-38.38s %-9s %-12s %-14s\n", t->id, t->title,
           PRIORITY_NAMES[t->priority], dateStr, status);
}

void displayList(const char *heading) {
    Task *cur;
    printf("\n===== %s =====\n", heading);
    if (head == NULL) { printf("[!] No tasks in the list.\n"); return; }
    printTableHeader();
    for (cur = head; cur != NULL; cur = cur->next) printTaskRow(cur);
    printLine('-', 84);
    printf("Total tasks: %d\n", countTasks());
}

/* ============================================================
 *  MODULE 1: TASK CREATION AND STORAGE
 * ============================================================ */
void addTask(void) {
    char title[TITLE_LEN];
    int priority, due;
    Task *node;

    printf("\n===== ADD NEW TASK =====\n");
    readTitle(title);
    priority = readPriority();
    due = readDueDate();

    node = createNode(title, priority, due, 0);
    if (node == NULL) return;
    appendNode(node);
    printf("\n[+] Task added successfully with ID %d.\n", node->id);
}

void editTask(void) {
    int id, choice;
    Task *t;
    char title[TITLE_LEN];

    if (head == NULL) { printf("\n[!] No tasks in the list.\n"); return; }
    printf("\n===== EDIT TASK =====\n");
    id = readInt("Enter Task ID to edit: ", 1, 999999);
    t = findById(id);
    if (t == NULL) { printf("\n[!] Task not found for ID %d.\n", id); return; }

    printTableHeader();
    printTaskRow(t);
    printLine('-', 84);
    printf("  1. Change title\n  2. Change priority\n  3. Change due date\n");
    choice = readInt("What do you want to edit? (1-3): ", 1, 3);

    if (choice == 1) {
        readTitle(title);
        strcpy(t->title, title);
    } else if (choice == 2) {
        t->priority = readPriority();
    } else {
        t->due = readDueDate();
    }
    printf("\n[+] Task %d updated successfully.\n", id);
}

void deleteTask(void) {
    int id;
    Task *cur, *prev = NULL;

    if (head == NULL) { printf("\n[!] No tasks in the list.\n"); return; }
    printf("\n===== DELETE TASK =====\n");
    id = readInt("Enter Task ID to delete: ", 1, 999999);

    for (cur = head; cur != NULL; prev = cur, cur = cur->next) {
        if (cur->id == id) {
            pushUndo(cur);                    /* save for Undo */
            if (prev == NULL) head = cur->next;
            else prev->next = cur->next;
            printf("\n[+] Task \"%s\" deleted. (Use Undo to restore it)\n", cur->title);
            free(cur);
            return;
        }
    }
    printf("\n[!] Task not found for ID %d.\n", id);
}

void undoDelete(void) {
    Task restored, *node;
    printf("\n===== UNDO LAST DELETE (Stack POP) =====\n");
    if (!popUndo(&restored)) {
        printf("[!] Nothing to undo.\n");
        return;
    }
    node = (Task *)malloc(sizeof(Task));
    if (node == NULL) { printf("[!] Memory allocation failed.\n"); return; }
    *node = restored;
    node->next = NULL;
    appendNode(node);
    printf("[+] Task \"%s\" (ID %d) restored.\n", node->title, node->id);
}

/* ============================================================
 *  MODULE 2: DISPLAY AND STATUS
 * ============================================================ */
void toggleComplete(void) {
    int id;
    Task *t;
    if (head == NULL) { printf("\n[!] No tasks in the list.\n"); return; }
    printf("\n===== MARK TASK COMPLETE / PENDING =====\n");
    id = readInt("Enter Task ID: ", 1, 999999);
    t = findById(id);
    if (t == NULL) { printf("\n[!] Task not found for ID %d.\n", id); return; }
    t->done = !t->done;
    printf("\n[+] Task \"%s\" marked as %s.\n", t->title, t->done ? "COMPLETED" : "PENDING");
}

void showSummary(void) {
    int total = 0, done = 0, overdue = 0, highPending = 0, today = getToday();
    Task *cur;

    printf("\n===== TASK SUMMARY =====\n");
    for (cur = head; cur != NULL; cur = cur->next) {
        total++;
        if (cur->done) done++;
        else {
            if (cur->due < today) overdue++;
            if (cur->priority == 1) highPending++;
        }
    }
    if (total == 0) { printf("[!] No tasks in the list.\n"); return; }

    printf("Total Tasks          : %d\n", total);
    printf("Completed            : %d\n", done);
    printf("Pending              : %d\n", total - done);
    printf("Overdue (pending)    : %d\n", overdue);
    printf("High Priority Pending: %d\n", highPending);
    printf("Completion Progress  : %.1f%%\n", done * 100.0 / total);
}

/* ============================================================
 *  MODULE 3: SEARCH
 * ============================================================ */
void searchById(void) {
    int id;
    Task *t;
    if (head == NULL) { printf("\n[!] No tasks in the list.\n"); return; }
    printf("\n===== SEARCH BY ID (Linear Search) =====\n");
    id = readInt("Enter Task ID: ", 1, 999999);
    t = findById(id);
    if (t == NULL) { printf("\n[!] Task Not Found for ID %d.\n", id); return; }
    printTableHeader();
    printTaskRow(t);
    printLine('-', 84);
}

void searchByKeyword(void) {
    char query[TITLE_LEN], qLow[TITLE_LEN], tLow[TITLE_LEN];
    int found = 0;
    Task *cur;
    if (head == NULL) { printf("\n[!] No tasks in the list.\n"); return; }
    printf("\n===== SEARCH BY KEYWORD (case-insensitive) =====\n");
    printf("Enter keyword: ");
    readLine(query, TITLE_LEN);
    trim(query);
    if (strlen(query) == 0) { printf("[!] Keyword cannot be empty.\n"); return; }
    toLowerStr(query, qLow);

    for (cur = head; cur != NULL; cur = cur->next) {
        toLowerStr(cur->title, tLow);
        if (strstr(tLow, qLow) != NULL) {
            if (!found) printTableHeader();
            printTaskRow(cur);
            found++;
        }
    }
    if (!found) printf("\n[!] No task found containing \"%s\".\n", query);
    else { printLine('-', 84); printf("%d task(s) found.\n", found); }
}

void filterByPriority(void) {
    int p, found = 0;
    Task *cur;
    if (head == NULL) { printf("\n[!] No tasks in the list.\n"); return; }
    printf("\n===== FILTER BY PRIORITY =====\n");
    p = readPriority();
    for (cur = head; cur != NULL; cur = cur->next) {
        if (cur->priority == p) {
            if (!found) printTableHeader();
            printTaskRow(cur);
            found++;
        }
    }
    if (!found) printf("\n[!] No %s priority tasks found.\n", PRIORITY_NAMES[p]);
    else { printLine('-', 84); printf("%d task(s) found.\n", found); }
}

/* ============================================================
 *  MODULE 4: SORTING AND PRIORITIZATION
 * ============================================================ */
void swapData(Task *a, Task *b) {             /* swap data, keep links intact */
    Task tmp = *a;
    a->id = b->id;           b->id = tmp.id;
    strcpy(a->title, b->title);
    strcpy(b->title, tmp.title);
    a->priority = b->priority; b->priority = tmp.priority;
    a->due = b->due;         b->due = tmp.due;
    a->done = b->done;       b->done = tmp.done;
}

int cmpPriority(const Task *a, const Task *b) {
    if (a->priority != b->priority) return a->priority - b->priority;
    return a->due - b->due;                   /* same priority: earlier due first */
}
int cmpDue(const Task *a, const Task *b)   { return a->due - b->due; }
int cmpTitle(const Task *a, const Task *b) { return compareNoCase(a->title, b->title); }

/* Bubble Sort on the linked list (stable, with early exit) */
void bubbleSortList(int (*cmp)(const Task *, const Task *)) {
    int swapped;
    Task *cur, *last = NULL;
    if (head == NULL || head->next == NULL) return;
    do {
        swapped = 0;
        for (cur = head; cur->next != last; cur = cur->next) {
            if (cmp(cur, cur->next) > 0) {
                swapData(cur, cur->next);
                swapped = 1;
            }
        }
        last = cur;
    } while (swapped);
}

void sortAndShow(int (*cmp)(const Task *, const Task *), const char *heading) {
    if (head == NULL) { printf("\n[!] No tasks in the list.\n"); return; }
    bubbleSortList(cmp);
    displayList(heading);
}

void showOverdue(void) {
    int found = 0, today = getToday();
    Task *cur;
    printf("\n===== OVERDUE TASKS =====\n");
    for (cur = head; cur != NULL; cur = cur->next) {
        if (!cur->done && cur->due < today) {
            if (!found) printTableHeader();
            printTaskRow(cur);
            found++;
        }
    }
    if (!found) printf("[+] No overdue tasks. Great job!\n");
    else { printLine('-', 84); printf("%d overdue task(s). Finish them first!\n", found); }
}

/* ---------------- Demo data ---------------- */
void loadDemoData(void) {
    static const struct { const char *title; int priority; int offset; int done; } demo[] = {
        { "Submit DSA assignment",     1,  2, 0 },
        { "Buy notebooks and pens",    3,  5, 0 },
        { "Prepare for mid-sem exam",  1, 10, 0 },
        { "Pay hostel fees",           2, -3, 0 },
        { "Complete lab record",       2,  1, 1 },
        { "Group project meeting",     1,  0, 0 },
        { "Clean room",                3,  7, 1 },
        { "Return library book",       2, -1, 0 }
    };
    int i, n = (int)(sizeof(demo) / sizeof(demo[0])), added = 0;
    for (i = 0; i < n; i++) {
        Task *node = createNode(demo[i].title, demo[i].priority,
                                dateAfterDays(demo[i].offset), demo[i].done);
        if (node != NULL) { appendNode(node); added++; }
    }
    printf("\n[+] %d demo task(s) added.\n", added);
}

/* ---------------- Menu ---------------- */
void printMenu(void) {
    printf("\n==================================================\n");
    printf("               TO DO LIST MANAGER\n");
    printf("==================================================\n");
    printf(" [Module 1: Task Creation & Storage]\n");
    printf("   1. Add New Task\n");
    printf("   2. Edit Task\n");
    printf("   3. Delete Task\n");
    printf("   4. Undo Last Delete (Stack)\n\n");
    printf(" [Module 2: Display & Status]\n");
    printf("   5. Display All Tasks\n");
    printf("   6. Mark Task Complete / Pending\n");
    printf("   7. Task Summary\n\n");
    printf(" [Module 3: Search]\n");
    printf("   8. Search by Task ID (Linear Search)\n");
    printf("   9. Search by Keyword\n");
    printf("  10. Filter by Priority\n\n");
    printf(" [Module 4: Sorting & Prioritization]\n");
    printf("  11. Sort by Priority (Bubble Sort)\n");
    printf("  12. Sort by Due Date\n");
    printf("  13. Sort by Title (A-Z)\n");
    printf("  14. Show Overdue Tasks\n\n");
    printf("  15. Load Demo Data\n");
    printf("   0. Exit System\n");
    printf("==================================================\n");
}

int main(void) {
    int choice;
    do {
        printMenu();
        choice = readInt("Enter your choice: ", 0, 15);
        switch (choice) {
            case 1:  addTask();                                                   break;
            case 2:  editTask();                                                  break;
            case 3:  deleteTask();                                                break;
            case 4:  undoDelete();                                                break;
            case 5:  displayList("ALL TASKS");                                    break;
            case 6:  toggleComplete();                                            break;
            case 7:  showSummary();                                               break;
            case 8:  searchById();                                                break;
            case 9:  searchByKeyword();                                           break;
            case 10: filterByPriority();                                          break;
            case 11: sortAndShow(cmpPriority, "TASKS SORTED BY PRIORITY");        break;
            case 12: sortAndShow(cmpDue,      "TASKS SORTED BY DUE DATE");        break;
            case 13: sortAndShow(cmpTitle,    "TASKS SORTED BY TITLE (A-Z)");     break;
            case 14: showOverdue();                                               break;
            case 15: loadDemoData();                                              break;
            case 0:  printf("\nThank you for using the To Do List Manager. Goodbye!\n"); break;
        }
        if (choice != 0) pressEnter();
    } while (choice != 0);

    freeList();
    return 0;
}
