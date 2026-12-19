#include "tracker.h"

// STUDENT 1: Budget setup and expense entry

// Feature 1: Set monthly budget
float setBudget(void) {
    float budget;

    printf("Enter monthly budget: ");

    while (scanf("%f", &budget) != 1 || budget <= 0) {
        printf("Invalid budget! Enter a positive amount: ");

        // Clear incorrect input if the user entered text
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF) {
        }
    }

    printf("Budget set successfully!\n");
    return budget;
}

// Feature 2 and 3: Add and categorize an expense
void addExpense(struct Expense expenses[], int *count) {
    int choice;

    if (*count >= 100) {
        printf("Expense limit reached!\n");
        return;
    }

    printf("Enter expense amount: ");

    while (scanf("%f", &expenses[*count].amount) != 1 ||
           expenses[*count].amount <= 0) {
        printf("Enter a valid positive amount: ");

        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF) {
        }
    }

    printf("\nSelect Category:\n");
    printf("1. Food\n");
    printf("2. Transport\n");
    printf("3. Education\n");
    printf("4. Shopping\n");
    printf("5. Other\n");
    printf("Enter choice: ");

    while (scanf("%d", &choice) != 1 || choice < 1 || choice > 5) {
        printf("Invalid choice! Enter a number from 1 to 5: ");

        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF) {
        }
    }

    switch (choice) {
        case 1:
            strcpy(expenses[*count].category, "Food");
            break;
        case 2:
            strcpy(expenses[*count].category, "Transport");
            break;
        case 3:
            strcpy(expenses[*count].category, "Education");
            break;
        case 4:
            strcpy(expenses[*count].category, "Shopping");
            break;
        case 5:
            strcpy(expenses[*count].category, "Other");
            break;
    }

    printf("Enter date (DD/MM/YYYY): ");
    scanf("%14s", expenses[*count].date);

    (*count)++;

    printf("Expense added successfully!\n");
}
