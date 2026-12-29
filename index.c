
#include <stdio.h>
#include <string.h>
#include <math.h>

// Shared structure used by all 3 students
struct Expense {
    float amount;
    char category[20];
    char date[15];
};

// =====================================
// STUDENT 1: BUDGET AND EXPENSE ENTRY
// =====================================

// Feature 1: Set monthly budget
float setBudget() {
    float budget;

    printf("Enter monthly budget: ");
    scanf("%f", &budget);

    while (budget <= 0) {
        printf("Invalid budget! Enter again: ");
        scanf("%f", &budget);
    }

    printf("Budget set successfully!\n");

    return budget;
}

// Feature 2 and 3: Add and categorize expense
void addExpense(struct Expense expenses[], int *count) {

    if (*count >= 100) {
        printf("Expense limit reached!\n");
        return;
    }

    printf("Enter expense amount: ");
    scanf("%f", &expenses[*count].amount);

    while (expenses[*count].amount <= 0) {
        printf("Enter a valid amount: ");
        scanf("%f", &expenses[*count].amount);
    }

    int choice;

    printf("\nSelect Category:\n");
    printf("1. Food\n");
    printf("2. Transport\n");
    printf("3. Education\n");
    printf("4. Shopping\n");
    printf("5. Other\n");

    printf("Enter choice: ");
    scanf("%d", &choice);

    while (choice < 1 || choice > 5) {
        printf("Invalid choice! Enter again: ");
        scanf("%d", &choice);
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

// =====================================
// STUDENT 2: DISPLAY AND CALCULATIONS
// =====================================

// Feature 4: Display all expenses
void displayExpenses(struct Expense expenses[], int count) {

    if (count == 0) {
        printf("No expenses found!\n");
        return;
    }

    printf("\n----- All Expenses -----\n");

    printf("%-5s %-12s %-15s %-10s\n",
           "No.", "Date", "Category", "Amount");

    for (int i = 0; i < count; i++) {

        printf("%-5d %-12s %-15s %.2f\n",
               i + 1,
               expenses[i].date,
               expenses[i].category,
               expenses[i].amount);
    }
}

// Feature 5: Calculate total spending
float totalSpending(struct Expense expenses[], int count) {

    float total = 0;

    for (int i = 0; i < count; i++) {
        total = total + expenses[i].amount;
    }

    return total;
}

// Feature 6: Calculate category-wise spending
void categorySpending(struct Expense expenses[], int count) {

    float food = 0;
    float transport = 0;
    float education = 0;
    float shopping = 0;
    float other = 0;

    for (int i = 0; i < count; i++) {

        if (strcmp(expenses[i].category, "Food") == 0) {
            food += expenses[i].amount;
        }

        else if (strcmp(expenses[i].category, "Transport") == 0) {
            transport += expenses[i].amount;
        }

        else if (strcmp(expenses[i].category, "Education") == 0) {
            education += expenses[i].amount;
        }

        else if (strcmp(expenses[i].category, "Shopping") == 0) {
            shopping += expenses[i].amount;
        }

        else {
            other += expenses[i].amount;
        }
    }

    printf("\n----- Category Spending -----\n");

    printf("Food: %.2f\n", food);
    printf("Transport: %.2f\n", transport);
    printf("Education: %.2f\n", education);
    printf("Shopping: %.2f\n", shopping);
    printf("Other: %.2f\n", other);
}

// =====================================
// STUDENT 3: BUDGET ALERTS AND FILES
// =====================================

// Feature 7 and 8: Remaining budget and alert
void checkBudget(float budget, float spent) {

    if (budget == 0) {
        printf("Please set your monthly budget first!\n");
        return;
    }

    float remaining = budget - spent;

    printf("\n----- Budget Summary -----\n");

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
