
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Expense {
    int id;
    char date[11];
    char category[30];
    float amount;
    char note[100];
};

void clearInput() {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF);
}

// Add a new expense
void addExpense() {
    FILE *fp;
    struct Expense e;
    int id = 1;

    fp = fopen("expenses.dat", "ab+");

    if (fp == NULL) {
        printf("File error!\n");
        return;
    }

    rewind(fp);
    struct Expense temp;

    while (fread(&temp, sizeof(temp), 1, fp) == 1) {
        if (temp.id >= id)
            id = temp.id + 1;
    }

    e.id = id;

    printf("\nEnter date (DD/MM/YYYY): ");
    scanf("%10s", e.date);

    printf("Enter category (Food/Travel/Shopping/Bills): ");
    scanf("%29s", e.category);

    printf("Enter amount: ");
    scanf("%f", &e.amount);

    clearInput();

    printf("Enter description: ");
    fgets(e.note, sizeof(e.note), stdin);
    e.note[strcspn(e.note, "\n")] = '\0';

    if (e.amount <= 0) {
        printf("Invalid amount!\n");
        fclose(fp);
        return;
    }

    fseek(fp, 0, SEEK_END);
    fwrite(&e, sizeof(e), 1, fp);

    fclose(fp);

    printf("\nExpense added successfully!\n");
}

// Display all expenses
void viewExpenses() {
    FILE *fp;
    struct Expense e;

    fp = fopen("expenses.dat", "rb");

    if (fp == NULL) {
        printf("\nNo expenses found!\n");
        return;
    }

    printf("\n----------- EXPENSE HISTORY -----------\n");
    printf("ID\tDate\t\tCategory\tAmount\n");

    while (fread(&e, sizeof(e), 1, fp) == 1) {
        printf("%d\t%s\t%-12s\t%.2f\n",
               e.id, e.date, e.category, e.amount);
        printf("Description: %s\n", e.note);
    }

    fclose(fp);
}

// Calculate total expenses
void totalExpenses() {
    FILE *fp;
    struct Expense e;
    float total = 0;

    fp = fopen("expenses.dat", "rb");

    if (fp == NULL) {
        printf("\nNo expenses found!\n");
        return;
    }

    while (fread(&e, sizeof(e), 1, fp) == 1) {
        total += e.amount;
    }

    printf("\nTotal Expenses = Rs. %.2f\n", total);

    fclose(fp);
}

// Search expenses by category
void searchCategory() {
    FILE *fp;
    struct Expense e;
    char category[30];
    int found = 0;

    fp = fopen("expenses.dat", "rb");

    if (fp == NULL) {
        printf("\nNo expenses found!\n");
        return;
    }

    printf("\nEnter category to search: ");
    scanf("%29s", category);

    while (fread(&e, sizeof(e), 1, fp) == 1) {
        if (strcmp(e.category, category) == 0) {
            printf("\nID: %d | Date: %s | Amount: Rs. %.2f\n",
                   e.id, e.date, e.amount);
            printf("Description: %s\n", e.note);
            found = 1;
        }
    }

    if (!found)
        printf("\nNo expenses in this category!\n");

    fclose(fp);
}

// Category-wise expense summary
void categorySummary() {
    FILE *fp;
    struct Expense e;

    char categories[5][30] = {
        "Food", "Travel", "Shopping", "Bills", "Other"
    };

    float totals[5] = {0};

    fp = fopen("expenses.dat", "rb");

    if (fp == NULL) {
        printf("\nNo expenses found!\n");
        return;
    }

    while (fread(&e, sizeof(e), 1, fp) == 1) {
        for (int i = 0; i < 5; i++) {
            if (strcmp(e.category, categories[i]) == 0) {
                totals[i] += e.amount;
                break;
            }
        }
    }

    printf("\n------- CATEGORY SUMMARY -------\n");

    for (int i = 0; i < 5; i++) {
        printf("%-12s Rs. %.2f\n", categories[i], totals[i]);
    }

    fclose(fp);
}

// Set a budget and check spending
void budgetCheck() {
    float budget, total = 0;
    FILE *fp;
    struct Expense e;

    printf("\nEnter your monthly budget: Rs. ");
    scanf("%f", &budget);

    if (budget <= 0) {
        printf("Invalid budget!\n");
        return;
    }

    fp = fopen("expenses.dat", "rb");

    if (fp != NULL) {
        while (fread(&e, sizeof(e), 1, fp) == 1) {
            total += e.amount;
        }
        fclose(fp);
    }

    printf("\nBudget: Rs. %.2f\n", budget);
    printf("Total recorded expenses: Rs. %.2f\n", total);
    printf("Remaining budget: Rs. %.2f\n", budget - total);

    if (total > budget)
        printf("WARNING: You have exceeded your budget!\n");
    else
        printf("You are within your budget!\n");
}

int main() {
    int choice;

    do {
        printf("\n=================================\n");
        printf("     PERSONAL EXPENSE TRACKER\n");
        printf("=================================\n");

        printf("1. Add Expense\n");
        printf("2. View All Expenses\n");
        printf("3. Calculate Total Expenses\n");
        printf("4. Search by Category\n");
        printf("5. Category-wise Summary\n");
        printf("6. Check Monthly Budget\n");
        printf("7. Exit\n");

        printf("\nEnter your choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input!\n");
            clearInput();
            continue;
        }

        switch (choice) {
            case 1:
                addExpense();
                break;

            case 2:
                viewExpenses();
                break;

            case 3:
                totalExpenses();
                break;

            case 4:
                searchCategory();
                break;

            case 5:
                categorySummary();
                break;

            case 6:
                budgetCheck();
                break;

            case 7:
                printf("\nThank you for using Expense Tracker!\n");
                break;

            default:
                printf("\nInvalid choice! Try again.\n");
        }

    } while (choice != 7);

    return 0;
}
