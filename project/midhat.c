// STUDENT 3: BUDGET ALERTS AND FILES


// Feature 7 and 8: Remaining budget and alert
void checkBudget(float budget, float spent) {
    if (budget == 0) {
        printf("Please set your monthly budget first!\n");
        return;
    }

    float remaining = budget - spent;

    printf("\nBudget Summary \n");
    printf("Total Budget: %.2f\n", budget);
    printf("Total Spent: %.2f\n", spent);
    printf("Remaining Budget: %.2f\n", remaining);

    if (remaining < 0) {
        printf("WARNING! You have exceeded your budget by %.2f!\n",
               fabs(remaining));
    }
    else if (remaining == 0) {
        printf("You have used your full budget!\n");
    }
    else {
        printf("You are within your budget.\n");
    }
}

// Feature 9A: Save data in file
void saveData(struct Expense expenses[], int count, float budget) {
    FILE *file;

    file = fopen("budget_data.txt", "w");

    if (file == NULL) {
        printf("File could not be opened!\n");
        return;
    }

    fprintf(file, "%.2f %d\n", budget, count);

    for (int i = 0; i < count; i++) {
        fprintf(file, "%.2f %s %s\n",
                expenses[i].amount,
                expenses[i].category,
                expenses[i].date);
    }

    fclose(file);
    printf("Data saved successfully!\n");
}

// Feature 9B: Load data from file
int loadData(struct Expense expenses[], float *budget) {
    FILE *file;

    file = fopen("budget_data.txt", "r");

    if (file == NULL) {
        return 0;
    }

    int count;

    if (fscanf(file, "%f %d", budget, &count) != 2 ||
        count < 0 || count > 100 ||
        *budget < 0 || !isfinite(*budget)) {
        printf("Saved data is incorrect!\n");
        fclose(file);
        *budget = 0;
        return 0;
    }

    int i;

    for (i = 0; i < count; i++) {
        if (fscanf(file, "%f %19s %14s",
                   &expenses[i].amount,
                   expenses[i].category,
                   expenses[i].date) != 3) {
            break;
        }
    }

    fclose(file);
    printf("%d previous expenses loaded!\n", i);

    return i;
}

// =====================================
// MAIN FUNCTION
// =====================================

int main() {
    struct Expense expenses[100];

    float budget = 0;
    int count = 0;
    int choice;

    // Load previous data
    count = loadData(expenses, &budget);

    do {
      
        printf("  STUDENT EXPENSE & BUDGET TRACKER\n");
       
        printf("1. Set Monthly Budget\n");
        printf("2. Add New Expense\n");
        printf("3. View All Expenses\n");
        printf("4. View Category Spending\n");
        printf("5. Check Remaining Budget\n");
        printf("6. Save and Exit\n");

        printf("\nEnter your choice: ");
        scanf("%d", &choice);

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
                checkBudget(budget,
                            totalSpending(expenses, count));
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