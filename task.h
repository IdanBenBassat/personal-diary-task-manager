#ifndef TASK_H
#define TASK_H

#define _CRT_SECURE_NO_WARNINGS
#define MAX_DESC 256
#define MAX_DATE 20

// צבעים לקונסול (Windows בלבד)
#define COLOR_RESET   "\x1B[0m"
#define COLOR_GREEN   "\x1B[32m"
#define COLOR_RED     "\x1B[31m"
//#define COLOR_GRAY    "\x1B[90m"

typedef struct Task {
    char description[MAX_DESC];
    char creationDate[MAX_DATE];
    char deadlineDate[MAX_DATE];
    int done;
    struct Task* next;
} Task;

void addTask(Task** head, const char* desc, const char* deadline);
void deleteTask(Task** head, int index);
void editTask(Task* head, int index, const char* newDescription, const char* newDeadline); //  עריכת משימה
void exportToCSV(Task* head, const char* filename); //  ייצוא לקובץ CSV
void printTasks(Task* head);
void printUndoneTasks(Task* head);
void markTaskDone(Task* head, int index);
void saveTasks(Task* head, const char* filename);
void loadTasks(Task** head, const char* filename);
void freeTasks(Task* head);
void sortTasks(Task** head);  // מיון לפי ABC
void sortByDoneThenAlpha(Task** head);
void sortByDeadline(Task** head);  // מיון לפי תאריך יעד
void sortByCreationDate(Task** head); // מיון לפי תאריך יצירה
void printSummary(Task* head);
int countTasks(Task* head); // ספירת משימות קיימות
int isValidFutureDate(const char* dateStr);
int isValidDateFormat(const char* dateStr);


#endif
