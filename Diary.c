#include <stdio.h>
#include <string.h>
#include <time.h>
#include "task.h"

/*
    Function: main
    Entry point of the program. Manages the user menu and delegates actions
    to the appropriate functions from the task module.
*/

int main() {
    Task* head = NULL;
    char input[MAX_DESC];
    char deadline[MAX_DATE];
    int choice, index;
    char confirm;

    loadTasks(&head, "tasks.txt");

    while (1) {
        printf("\n1. View All Tasks\n2. View Undone Tasks\n3. Add Task\n4. Delete Task\n5. Mark Task as Done\n6. Sort Alphabetically\n7. Sort by Done + Alphabetical\n8. Sort by Deadline\n9. Sort by Creation Date\n10. Edit Task\n11. Export to CSV\n12. Save & Exit\nYour choice: ");
        if (scanf_s("%d", &choice) != 1) {
            printf("Invalid input. Please enter a number.\n");
            while (getchar() != '\n');
            continue;
        }
        getchar();

        if ((choice >= 1 && choice <= 11) && countTasks(head) == 0 && choice != 3) {
            printf("\nThere are no tasks in the list. Please add a task first.\n");
            continue;
        }

        switch (choice) {
        case 1:
            printTasks(head);
            break;
        case 2:
            printUndoneTasks(head);
            break;
        case 3:
            printf("Enter description: ");
            fgets(input, MAX_DESC, stdin);
            input[strcspn(input, "\n")] = '\0';
            printf("Enter deadline date (YYYY-MM-DD): ");
            fgets(deadline, MAX_DATE, stdin);
            deadline[strcspn(deadline, "\n")] = '\0';

            addTask(&head, input, deadline);
            printf("Task added successfully.\n");
            break;
        case 4:
            printf("Enter task number to delete: ");
            if (scanf_s("%d", &index) != 1 || index < 1) {
                printf("Invalid index.\n");
                while (getchar() != '\n');
                break;
            }
            if (index > countTasks(head)) {
                printf("Task #%d does not exist. Please enter a valid task number.\n", index);
                break;
            }
            getchar();
            printf("Are you sure you want to delete task #%d? (y/n): ", index);
            scanf_s(" %c", &confirm, 1); getchar();
            if (confirm == 'y' || confirm == 'Y') {
                deleteTask(&head, index);
                printf("Task deleted successfully.\n");
            }
            else {
                printf("Deletion cancelled.\n");
            }
            break;
        case 5:
            printf("Enter task number to mark as done: ");
            if (scanf_s("%d", &index) != 1 || index < 1) {
                printf("Invalid index.\n");
                while (getchar() != '\n');
                break;
            }
            getchar();
            printf("Mark task #%d as done? (y/n): ", index);
            scanf_s(" %c", &confirm, 1); getchar();
            if (confirm == 'y' || confirm == 'Y') {
                markTaskDone(head, index);
                printf("Task marked as done.\n");
            }
            else {
                printf("Action cancelled.\n");
            }
            break;
        case 6:
            sortTasks(&head);
            printf("Tasks sorted alphabetically.\n");
            break;
        case 7:
            sortByDoneThenAlpha(&head);
            printf("Tasks sorted by done status and alphabetically.\n");
            break;
        case 8:
            sortByDeadline(&head);
            printf("Tasks sorted by deadline.\n");
            break;
        case 9:
            sortByCreationDate(&head);
            printf("Tasks sorted by creation date.\n");
            break;
        case 10:
            printf("Enter task number to edit: ");
            if (scanf_s("%d", &index) != 1 || index < 1) {
                printf("Invalid index.\n");
                while (getchar() != '\n');
                break;
            }
            if (index > countTasks(head)) {
                printf("Task #%d does not exist. Please enter a valid task number.\n", index);
                break;
            }
            getchar();
            printf("Are you sure you want to edit task #%d? (y/n): ", index);
            scanf_s(" %c", &confirm, 1); getchar();
            if (confirm == 'y' || confirm == 'Y') {
                printf("Enter description: ");
                fgets(input, MAX_DESC, stdin);
                input[strcspn(input, "\n")] = '\0';
                char newDeadline[MAX_DATE];
                printf("Enter new deadline (YYYY-MM-DD): ");
                fgets(newDeadline, MAX_DATE, stdin);
                newDeadline[strcspn(newDeadline, "\n")] = '\0';
                if (!isValidFutureDate(newDeadline)) {
                    printf("Invalid deadline. Must be a real future date.\n");
                    break;
                }
                editTask(head, index, input, newDeadline);
            }
            else {
                printf("Edit cancelled.\n");
            }
            break;
        case 11:
            exportToCSV(head, "tasks.csv");
            break;
        case 12:
            printf("Do you want to save changes before exiting? (y/n): ");
            scanf_s(" %c", &confirm, 1); getchar();
            if (confirm == 'y' || confirm == 'Y') {
                saveTasks(head, "tasks.txt");
                printf("Tasks saved. Exiting.\n");
            }
            else {
                printf("Changes not saved. Exiting anyway.\n");
            }
            freeTasks(head);
            return 0;
        }
    }
}

