#include "tracker.h"

int main() {
    struct Expense expenses[100];

    float budget = 0;
    int count = 0;
    int choice;

    // Load previously saved information
    count = loadData(expenses, &budget);

    do {
        printf("\n=================================\n");
        printf("  STUDENT EXPENSE & BUDGET TRACKER\n");
        printf("=================================\n");

        printf("1. Set Monthly Budget\n");
        printf("2. Add New Expense\n");
        printf("3. View All Expenses\n");
        printf("4. View Category Spending\n");
        printf("5. Check Remaining Budget\n");
        printf("6. Save and Exit\n");

        printf("\nEnter your choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Please enter a number.\n");

            // Clear the incorrect input
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) {
            }

            continue;
        }

        switch (choice) {
            case 1:
                budget = setBudget();
                break;

            case 2:
                addExpense(expenses, &count);

                if (budget > 0 &&
                    totalSpending(expenses, count) > budget) {
                    printf("\nWARNING! Budget exceeded!\n");
                }
                break;

            case 3:
                displayExpenses(expenses, count);
                printf("\nTotal Spending: %.2f\n",
                       totalSpending(expenses, count));
                break;

            case 4:
                categorySpending(expenses, count);
                break;

            case 5:
                checkBudget(budget, totalSpending(expenses, count));
                break;

            case 6:
                saveData(expenses, count, budget);
                printf("Goodbye!\n");
                break;

            default:
                printf("Invalid choice! Try again.\n");
        }

    } while (choice != 6);

    return 0;
}
