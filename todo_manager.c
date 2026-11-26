/*
 * ============================================================
 *  TO-DO LIST AND TASK MANAGER
 *  DSA Concepts : Singly Linked List, Sorting
 * ------------------------------------------------------------
 *  Module 1 : Task Creation          (add nodes: begin / end / position)
 *  Module 2 : Task Update & Deletion (edit, mark completed, delete)
 *  Module 3 : Task Sorting           (by priority, deadline, title)
 *  Module 4 : Task Display & Filter  (all / pending / completed / search)
 * ============================================================
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define TITLE_LEN 100
#define DATE_LEN  11          /* YYYY-MM-DD + '\0' */

/* ---------- Node definition ---------- */
typedef struct Task {
    int  id;                      /* unique task id               */
    char title[TITLE_LEN];        /* task title                   */
    int  priority;                /* 1 = High, 2 = Medium, 3 = Low */
    char deadline[DATE_LEN];      /* YYYY-MM-DD                   */
    int  status;                  /* 0 = Pending, 1 = Completed   */
    struct Task *next;
} Task;

Task *head = NULL;                /* head of the linked list      */
int   nextId = 1;                 /* auto-increment id generator  */

/* ============================================================
 *  HELPER / UTILITY FUNCTIONS
 * ============================================================ */

void readLine(const char *prompt, char *buf, int size) {
    printf("%s", prompt);
    if (fgets(buf, size, stdin) == NULL) { buf[0] = '\0'; return; }
    buf[strcspn(buf, "\n")] = '\0';
}

int readInt(const char *prompt, int lo, int hi) {
    char line[32];
    int v;
    while (1) {
        readLine(prompt, line, sizeof line);
        if (sscanf(line, "%d", &v) == 1 && v >= lo && v <= hi) return v;
        printf("  Invalid input. Enter a number between %d and %d.\n", lo, hi);
    }
}

/* validate YYYY-MM-DD */
int validDate(const char *d) {
    int y, m, dd, i;
    if (strlen(d) != 10 || d[4] != '-' || d[7] != '-') return 0;
    for (i = 0; i < 10; i++)
        if (i != 4 && i != 7 && !isdigit((unsigned char)d[i])) return 0;
    sscanf(d, "%d-%d-%d", &y, &m, &dd);
    if (y < 2000 || y > 2100 || m < 1 || m > 12 || dd < 1) return 0;
    int days[] = {31,28,31,30,31,30,31,31,30,31,30,31};
    if ((y % 4 == 0 && y % 100 != 0) || y % 400 == 0) days[1] = 29;
    return dd <= days[m - 1];
}

void readDate(const char *prompt, char *buf) {
    while (1) {
        readLine(prompt, buf, DATE_LEN + 5);
        buf[DATE_LEN - 1] = '\0';
        if (validDate(buf)) return;
        printf("  Invalid date. Use format YYYY-MM-DD (e.g. 2026-12-31).\n");
    }
}

const char *priorityName(int p) {
    return p == 1 ? "High" : (p == 2 ? "Medium" : "Low");
}
const char *statusName(int s) { return s ? "Completed" : "Pending"; }

int countTasks(void) {
    int c = 0;
    for (Task *t = head; t; t = t->next) c++;
    return c;
}

Task *findById(int id) {
    for (Task *t = head; t; t = t->next)
        if (t->id == id) return t;
    return NULL;
}

/* case-insensitive substring search */
int containsIgnoreCase(const char *text, const char *key) {
    int n = strlen(text), m = strlen(key);
    if (m == 0) return 1;
    for (int i = 0; i + m <= n; i++) {
        int j = 0;
        while (j < m && tolower((unsigned char)text[i + j]) ==
                        tolower((unsigned char)key[j])) j++;
        if (j == m) return 1;
    }
    return 0;
}

int cmpIgnoreCase(const char *a, const char *b) {
    while (*a && *b) {
        int x = tolower((unsigned char)*a), y = tolower((unsigned char)*b);
        if (x != y) return x - y;
        a++; b++;
    }
    return tolower((unsigned char)*a) - tolower((unsigned char)*b);
}

/* ============================================================
 *  MODULE 1 : TASK CREATION MODULE
 * ============================================================ */

Task *createTask(void) {
    Task *n = (Task *)malloc(sizeof(Task));
    if (!n) { printf("Memory allocation failed!\n"); return NULL; }
    n->id = nextId++;
    do {
        readLine("  Title            : ", n->title, TITLE_LEN);
        if (n->title[0] == '\0') printf("  Title cannot be empty.\n");
    } while (n->title[0] == '\0');
    n->priority = readInt("  Priority (1=High, 2=Medium, 3=Low): ", 1, 3);
    readDate("  Deadline (YYYY-MM-DD): ", n->deadline);
    n->status = 0;
    n->next = NULL;
    return n;
}

void addAtBeginning(void) {
    Task *n = createTask();
    if (!n) return;
    n->next = head;
    head = n;
    printf("Task #%d added at the beginning.\n", n->id);
}

void addAtEnd(void) {
    Task *n = createTask();
    if (!n) return;
    if (!head) head = n;
    else {
        Task *t = head;
        while (t->next) t = t->next;
        t->next = n;
    }
    printf("Task #%d added at the end.\n", n->id);
}

void addAtPosition(void) {
    int len = countTasks();
    int pos = readInt("  Position (1 = first): ", 1, len + 1);
    if (pos == 1) { addAtBeginning(); return; }
    Task *n = createTask();
    if (!n) return;
    Task *t = head;
    for (int i = 1; i < pos - 1; i++) t = t->next;
    n->next = t->next;
    t->next = n;
    printf("Task #%d added at position %d.\n", n->id, pos);
}

void module1_menu(void) {
    int ch;
    do {
        printf("\n--- MODULE 1 : TASK CREATION ---\n");
        printf("1. Add task at beginning\n2. Add task at end\n");
        printf("3. Add task at a position\n0. Back\n");
        ch = readInt("Choice: ", 0, 3);
        switch (ch) {
            case 1: addAtBeginning(); break;
            case 2: addAtEnd();       break;
            case 3: addAtPosition();  break;
        }
    } while (ch != 0);
}

/* ============================================================
 *  MODULE 4 helper (needed by others): display
 * ============================================================ */

void printHeader(void) {
    printf("\n%-4s %-30s %-9s %-11s %-10s\n",
           "ID", "Title", "Priority", "Deadline", "Status");
    printf("--------------------------------------------------------------------\n");
}

void printTask(const Task *t) {
    printf("%-4d %-30.30s %-9s %-11s %-10s\n",
           t->id, t->title, priorityName(t->priority),
           t->deadline, statusName(t->status));
}

/* filter: -1 = all, 0 = pending, 1 = completed */
void displayTasks(int filter) {
    int found = 0;
    printHeader();
    for (Task *t = head; t; t = t->next) {
        if (filter == -1 || t->status == filter) {
            printTask(t);
            found++;
        }
    }
    if (!found) printf("(no tasks to show)\n");
    else printf("--------------------------------------------------------------------\n"
                "Total shown: %d\n", found);
}

/* ============================================================
 *  MODULE 2 : TASK UPDATE AND DELETION MODULE
 * ============================================================ */

void editTask(void) {
    if (!head) { printf("List is empty.\n"); return; }
    int id = readInt("  Enter task ID to edit: ", 1, 1000000);
    Task *t = findById(id);
    if (!t) { printf("Task #%d not found.\n", id); return; }

    char buf[TITLE_LEN];
    printf("  (Press Enter to keep the current value)\n");

    printf("  Current title: %s\n", t->title);
    readLine("  New title    : ", buf, TITLE_LEN);
    if (buf[0]) strcpy(t->title, buf);

    printf("  Current priority: %s\n", priorityName(t->priority));
    readLine("  New priority (1/2/3): ", buf, sizeof buf);
    if (buf[0] >= '1' && buf[0] <= '3' && buf[1] == '\0') t->priority = buf[0] - '0';
    else if (buf[0]) printf("  Invalid priority, kept old value.\n");

    printf("  Current deadline: %s\n", t->deadline);
    readLine("  New deadline (YYYY-MM-DD): ", buf, sizeof buf);
    if (buf[0]) {
        if (validDate(buf)) strcpy(t->deadline, buf);
        else printf("  Invalid date, kept old value.\n");
    }
    printf("Task #%d updated.\n", id);
}

void markCompleted(void) {
    if (!head) { printf("List is empty.\n"); return; }
    int id = readInt("  Enter task ID to mark completed: ", 1, 1000000);
    Task *t = findById(id);
    if (!t) { printf("Task #%d not found.\n", id); return; }
    if (t->status) { printf("Task #%d is already completed.\n", id); return; }
    t->status = 1;
    printf("Task #%d marked as completed.\n", id);
}

void deleteTask(void) {
    if (!head) { printf("List is empty.\n"); return; }
    int id = readInt("  Enter task ID to delete: ", 1, 1000000);
    Task *cur = head, *prev = NULL;
    while (cur && cur->id != id) { prev = cur; cur = cur->next; }
    if (!cur) { printf("Task #%d not found.\n", id); return; }
    if (!prev) head = cur->next;      /* deleting the first node */
    else prev->next = cur->next;
    free(cur);
    printf("Task #%d deleted.\n", id);
}

void deleteCompleted(void) {
    Task *cur = head, *prev = NULL;
    int removed = 0;
    while (cur) {
        if (cur->status) {
            Task *dead = cur;
            if (!prev) head = cur->next; else prev->next = cur->next;
            cur = cur->next;
            free(dead);
            removed++;
        } else { prev = cur; cur = cur->next; }
    }
    printf("%d completed task(s) deleted.\n", removed);
}

void module2_menu(void) {
    int ch;
    do {
        printf("\n--- MODULE 2 : TASK UPDATE & DELETION ---\n");
        printf("1. Edit a task\n2. Mark task as completed\n");
        printf("3. Delete a task\n4. Delete all completed tasks\n0. Back\n");
        ch = readInt("Choice: ", 0, 4);
        switch (ch) {
            case 1: editTask();        break;
            case 2: markCompleted();   break;
            case 3: deleteTask();      break;
            case 4: deleteCompleted(); break;
        }
    } while (ch != 0);
}

/* ============================================================
 *  MODULE 3 : TASK SORTING MODULE
 *  Bubble sort on the linked list (swaps node data, stable
 *  because we only swap when strictly out of order).
 * ============================================================ */

void swapData(Task *a, Task *b) {
    Task tmp = *a;
    a->id = b->id;  strcpy(a->title, b->title);
    a->priority = b->priority; strcpy(a->deadline, b->deadline);
    a->status = b->status;
    b->id = tmp.id; strcpy(b->title, tmp.title);
    b->priority = tmp.priority; strcpy(b->deadline, tmp.deadline);
    b->status = tmp.status;
}

/* mode: 1 = priority, 2 = deadline, 3 = title */
int outOfOrder(const Task *a, const Task *b, int mode) {
    switch (mode) {
        case 1:  return a->priority > b->priority;
        case 2:  return strcmp(a->deadline, b->deadline) > 0;
        default: return cmpIgnoreCase(a->title, b->title) > 0;
    }
}

void sortTasks(int mode) {
    if (!head || !head->next) { printf("Nothing to sort.\n"); return; }
    int swapped;
    Task *end = NULL;
    do {
        swapped = 0;
        Task *t = head;
        while (t->next != end) {
            if (outOfOrder(t, t->next, mode)) {
                swapData(t, t->next);
                swapped = 1;
            }
            t = t->next;
        }
        end = t;
    } while (swapped);
    printf("Tasks sorted by %s.\n",
           mode == 1 ? "priority (High to Low)" :
           mode == 2 ? "deadline (earliest first)" : "title (A to Z)");
    displayTasks(-1);
}

void module3_menu(void) {
    int ch;
    do {
        printf("\n--- MODULE 3 : TASK SORTING ---\n");
        printf("1. Sort by priority\n2. Sort by deadline\n");
        printf("3. Sort by title\n0. Back\n");
        ch = readInt("Choice: ", 0, 3);
        if (ch >= 1 && ch <= 3) sortTasks(ch);
    } while (ch != 0);
}

/* ============================================================
 *  MODULE 4 : TASK DISPLAY AND FILTER MODULE
 * ============================================================ */

void searchTask(void) {
    char key[TITLE_LEN];
    readLine("  Enter keyword: ", key, TITLE_LEN);
    int found = 0;
    printHeader();
    for (Task *t = head; t; t = t->next)
        if (containsIgnoreCase(t->title, key)) { printTask(t); found++; }
    if (!found) printf("No task matches \"%s\".\n", key);
    else printf("%d task(s) found.\n", found);
}

void showSummary(void) {
    int total = 0, done = 0;
    for (Task *t = head; t; t = t->next) { total++; if (t->status) done++; }
    printf("\nTotal: %d | Completed: %d | Pending: %d\n", total, done, total - done);
}

void module4_menu(void) {
    int ch;
    do {
        printf("\n--- MODULE 4 : TASK DISPLAY & FILTER ---\n");
        printf("1. Display all tasks\n2. Display pending tasks\n");
        printf("3. Display completed tasks\n4. Search task by keyword\n");
        printf("5. Summary\n0. Back\n");
        ch = readInt("Choice: ", 0, 5);
        switch (ch) {
            case 1: displayTasks(-1); break;
            case 2: displayTasks(0);  break;
            case 3: displayTasks(1);  break;
            case 4: searchTask();     break;
            case 5: showSummary();    break;
        }
    } while (ch != 0);
}

/* ============================================================
 *  MAIN
 * ============================================================ */

void freeAll(void) {
    while (head) { Task *t = head; head = head->next; free(t); }
}

int main(void) {
    int ch;
    printf("====================================\n");
    printf("   TO-DO LIST AND TASK MANAGER\n");
    printf("   (Singly Linked List in C)\n");
    printf("====================================\n");
    do {
        printf("\n========== MAIN MENU ==========\n");
        printf("1. Task Creation\n");
        printf("2. Task Update and Deletion\n");
        printf("3. Task Sorting\n");
        printf("4. Task Display and Filter\n");
        printf("0. Exit\n");
        ch = readInt("Enter choice: ", 0, 4);
        switch (ch) {
            case 1: module1_menu(); break;
            case 2: module2_menu(); break;
            case 3: module3_menu(); break;
            case 4: module4_menu(); break;
        }
    } while (ch != 0);
    freeAll();
    printf("Goodbye!\n");
    return 0;
}
