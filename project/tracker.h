#ifndef TRACKER_H
#define TRACKER_H

#include <stdio.h>
#include <string.h>
#include <math.h>

struct Expense {
    float amount;
    char category[20];
    char date[15];
};

/* Student 1 functions */
float setBudget(void);
void addExpense(struct Expense expenses[], int *count);

/* Student 2 functions */
void displayExpenses(struct Expense expenses[], int count);
float totalSpending(struct Expense expenses[], int count);
void categorySpending(struct Expense expenses[], int count);

/* Student 3 functions */
void checkBudget(float budget, float spent);
void saveData(struct Expense expenses[], int count, float budget);
int loadData(struct Expense expenses[], float *budget);

#endif
