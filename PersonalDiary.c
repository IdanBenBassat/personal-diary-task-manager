#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include "task.h"

/*
    Function: addTask
    Adds a new task to the end of the task list.
    Parameters:
        head - pointer to the head of the task list
        desc - description of the task
*/
void addTask(Task** head, const char* desc, const char* deadline) {
    Task* newTask = (Task*)malloc(sizeof(Task));
    strcpy_s(newTask->description, MAX_DESC, desc);

    time_t now = time(NULL);
    struct tm* t = localtime(&now);
    strftime(newTask->creationDate, MAX_DATE, "%Y-%m-%d", t);

    strcpy_s(newTask->deadlineDate, MAX_DATE, deadline);
    newTask->done = 0;
    newTask->next = *head;
    *head = newTask;
}

/*
    Function: deleteTask
    Removes a task from the linked list based on its position (index).
*/
void deleteTask(Task** head, int index) {
    if (index <= 0 || !*head) return;
    Task* temp = *head;
    if (index == 1) {
        *head = temp->next;
        free(temp);
        return;
    }
    for (int i = 1; temp && i < index - 1; i++) {
        temp = temp->next;
    }
    if (!temp || !temp->next) return;
    Task* toDelete = temp->next;
    temp->next = toDelete->next;
    free(toDelete);
}

/*
    Function: compareIgnoreCase
    Compares two strings alphabetically, ignoring case.
    Used for alphabetical sorting of task descriptions.
*/
int compareIgnoreCase(const char* a, const char* b) 
{
    while (*a && *b) 
    {
        char ca = tolower((unsigned char)*a);
        char cb = tolower((unsigned char)*b);
        if (ca != cb)
            return ca - cb;
        a++;
        b++;
    }
    return tolower((unsigned char)*a) - tolower((unsigned char)*b);
}

/*
    Function: printTasks
    Displays the task list with status and creation date.
    Uses color coding: green for done, red for undone.
*/
void printTasks(Task* head) {
    int index = 1;
    Task* current = head;
    while (current) {
        const char* color = current->done ? COLOR_GREEN : COLOR_RED;
        printf("%s%d. [%c] %s (Created: %s | Deadline: %s)%s\n",
            color,
            index++,
            current->done ? 'X' : ' ',
            current->description,
            current->creationDate,
            current->deadlineDate,
            COLOR_RESET);
        current = current->next;
    }
    if (index == 1) {
        printf("No tasks found.\n");
    }
    printSummary(head);
}

/*
    Function: markTaskDone
    Marks a specific task as completed (done = 1).
*/
void markTaskDone(Task* head, int index) {
    int i = 1;
    while (head) {
        if (i == index) {
            head->done = 1;
            return;
        }
        head = head->next;
        i++;
    }
}

/*
    Function: saveTasks
    Saves the task list into a text file.
*/
void saveTasks(Task* head, const char* filename) {
    FILE* file = fopen(filename, "w");
    if (!file) {
        perror("Error opening file for writing");
        return;
    }
    Task* current = head;
    while (current) {
        fprintf(file, "%d|%s|%s|%s\n", current->done, current->description, current->creationDate, current->deadlineDate);
        current = current->next;
    }
    fclose(file);
}

/*
    Function: loadTasks
    Loads tasks from a text file and populates the linked list.
*/
void loadTasks(Task** head, const char* filename) {
    FILE* file = fopen(filename, "r");
    if (!file) return;

    char line[600];
    while (fgets(line, sizeof(line), file)) {
        int done;
        char desc[MAX_DESC];
        char date[MAX_DATE];
        char deadline[MAX_DATE];

        if (sscanf_s(line, "%d|%255[^|]|%19[^|]|%19[^\n]", &done, desc, (unsigned)_countof(desc), date, (unsigned)_countof(date), deadline, (unsigned)_countof(deadline)) == 4) {
            Task* newTask = (Task*)malloc(sizeof(Task));
            strcpy_s(newTask->description, MAX_DESC, desc);
            strcpy_s(newTask->creationDate, MAX_DATE, date);
            strcpy_s(newTask->deadlineDate, MAX_DATE, deadline);
            newTask->done = done;
            newTask->next = *head;
            *head = newTask;
        }
    }
    fclose(file);
}

/*
    Function: freeTasks
    Frees memory used by the linked list.
*/
void freeTasks(Task* head) {
    while (head) {
        Task* temp = head;
        head = head->next;
        free(temp);
    }
}

/*
    Function: sortTasks
    Sorts tasks by default criteria (alphabetical).
*/
void sortTasks(Task** head) {
    if (!head || !*head) return;
    int swapped;
    Task** ptr;

    do {
        swapped = 0;
        ptr = head;

        while ((*ptr)->next) {
            Task* a = *ptr;
            Task* b = a->next;
            if (compareIgnoreCase(a->description, b->description) > 0) {
                a->next = b->next;
                b->next = a;
                *ptr = b;
                swapped = 1;
            }
            ptr = &(*ptr)->next;
        }
    } while (swapped);
}
/*
    Function: printUndoneTasks
    Displays only tasks that are NOT marked as done.
    Useful for users who want to focus on what still needs to be done.
*/
void printUndoneTasks(Task* head) {
    int index = 1;
    Task* current = head;
    while (current) {
        if (!current->done) {
            printf("%s%d. [ ] %s (Created: %s | Deadline: %s)%s\n",
                COLOR_RED,
                index,
                current->description,
                current->creationDate,
                current->deadlineDate,
                COLOR_RESET);
        }
        current = current->next;
        index++;
    }
}

/*
    Function: sortByDoneThenAlpha
    Sorts the list by 'done' status (done first), then alphabetically (case-insensitive).
*/
void sortByDoneThenAlpha(Task** head) 
{
    if (!head || !*head) 
        return;
    int swapped;
    Task** ptr;

    do {
        swapped = 0;
        ptr = head;

        while ((*ptr)->next) 
        {
            Task* a = *ptr;
            Task* b = a->next;

            int cmpDone = a->done < b->done ? -1 : (a->done > b->done ? 1 : 0);
            int cmpAlpha = compareIgnoreCase(a->description, b->description);

            int shouldSwap = 0;
            if (cmpDone > 0) shouldSwap = 1;
            else if (cmpDone == 0 && cmpAlpha > 0) shouldSwap = 1;

            if (shouldSwap)
            {
                a->next = b->next;
                b->next = a;
                *ptr = b;
                swapped = 1;
            }
            ptr = &(*ptr)->next;
        }
    } while (swapped);
}

/*
    Function: printSummary
    מציגה סיכום מספרי של המשימות: כמה יש, כמה בוצעו וכמה לא.
*/
void printSummary(Task* head) {
    int total = 0, done = 0;
    Task* current = head;
    while (current) {
        total++;
        if (current->done) done++;
        current = current->next;
    }
    printf("\nTotal Tasks: %d | Done: %d | Undone: %d\n", total, done, total - done);
}

/*
    Function: forceSortBeforeSave
    Utility function that ensures tasks are sorted before saving to file.
    Helps maintain consistent ordering in saved data.

void forceSortBeforeSave(Task** head) 
{
    sortByDoneThenAlpha(head);
} 
*/

/*
    Function: sortByDeadline
    Sorts tasks in ascending order by deadline date.
*/
void sortByDeadline(Task** head) {
    if (!head || !*head) return;
    int swapped;
    Task** ptr;

    do {
        swapped = 0;
        ptr = head;

        while ((*ptr)->next) {
            Task* a = *ptr;
            Task* b = a->next;

            if (compareDate(a->deadlineDate, b->deadlineDate) > 0) {
                a->next = b->next;
                b->next = a;
                *ptr = b;
                swapped = 1;
            }
            ptr = &(*ptr)->next;
        }
    } while (swapped);
}

/*
    Function: compareDate
    Compares two date strings in format YYYY-MM-DD.
    Returns a value < 0 if a < b, 0 if equal, > 0 if a > b.
*/
int compareDate(const char* a, const char* b) {
    return strcmp(a, b);
}

/*
    Function: sortByCreationDate
    Sorts tasks in ascending order by creation date.
*/
void sortByCreationDate(Task** head) {
    if (!head || !*head) return;
    int swapped;
    Task** ptr;

    do {
        swapped = 0;
        ptr = head;

        while ((*ptr)->next) {
            Task* a = *ptr;
            Task* b = a->next;

            if (compareDate(a->creationDate, b->creationDate) > 0) {
                a->next = b->next;
                b->next = a;
                *ptr = b;
                swapped = 1;
            }
            ptr = &(*ptr)->next;
        }
    } while (swapped);
}

/*
    Function: editTask
    Updates a specific task's description and deadline date.
    Parameters:
    - head: pointer to the start of the task list
    - index: the position (1-based) of the task to edit
    - newDescription: updated task text
    - newDeadline: updated deadline date in format YYYY-MM-DD
*/
void editTask(Task* head, int index, const char* newDescription, const char* newDeadline) {
    int current = 1;
    while (head && current < index) {
        head = head->next;
        current++;
    }
    if (head) {
        strcpy_s(head->description, MAX_DESC, newDescription);
        strcpy_s(head->deadlineDate, MAX_DATE, newDeadline);
        printf("Task #%d updated with new description and deadline.\n", index);
    }
}

/*
    Function: exportToCSV
    Exports all tasks to a .csv file that can be opened in Excel.
*/
void exportToCSV(Task* head, const char* filename) {
    FILE* f;
    fopen_s(&f, filename, "w");
    if (!f) {
        printf("Error creating CSV file.\n");
        return;
    }
    fprintf(f, "Description,CreationDate,Deadline,Status\n");
    Task* current = head;
    while (current) {
        fprintf(f, "\"%s\",%s,%s,%s\n", current->description, current->creationDate, current->deadlineDate, current->done ? "Done" : "Undone");
        current = current->next;
    }
    fclose(f);
    printf("Exported to %s\n", filename);
}

/*
    Function: countTasks
    Returns the total number of tasks in the list.
*/
int countTasks(Task* head) {
    int count = 0;
    while (head) {
        count++;
        head = head->next;
    }
    return count;
}

/*
    Function: isValidDateFormat
    Checks if the given string is a valid date in format YYYY-MM-DD.

int isValidDateFormat(const char* dateStr) {
    int year, month, day;
    return sscanf_s(dateStr, "%4d-%2d-%2d", &year, &month, &day) == 3;
}
*/

/*
    Function: isValidFutureDate
    Validates if the date is both real and occurs in the future (from today).
*/
int isValidFutureDate(const char* dateStr) {
    int year, month, day;
    if (sscanf_s(dateStr, "%4d-%2d-%2d", &year, &month, &day) != 3) return 0;

    if (month < 1 || month > 12 || day < 1 || day > 31) return 0;
    int daysInMonth[] = { 31,28,31,30,31,30,31,31,30,31,30,31 };
    if ((year % 4 == 0 && year % 100 != 0) || year % 400 == 0) daysInMonth[1] = 29;
    if (day > daysInMonth[month - 1]) return 0;

    struct tm tm = { 0 };
    tm.tm_year = year - 1900;
    tm.tm_mon = month - 1;
    tm.tm_mday = day;

    time_t deadlineTime = mktime(&tm);
    time_t now = time(NULL);
    double diff = difftime(deadlineTime, now);

    return (diff >= 86400);
}