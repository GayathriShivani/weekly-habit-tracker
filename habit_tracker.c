#include <stdio.h>

char habitNames[25][35];
int habitDays[25][7];
int habitCount = 0;

void addHabit()
{
    int i;

    if (habitCount >= 25)
    {
        printf("Maximum number of habits reached!\n");
        return;
    }

    printf("Enter habit name: ");
    scanf(" %34[^\n]", habitNames[habitCount]);

    for (i = 0; i < 7; i++)
    {
        habitDays[habitCount][i] = 0;
    }

    habitCount++;

    printf("Habit added successfully!\n");
}

void updateHabit()
{
    int h, day, value;

    if (habitCount == 0)
    {
        printf("No habits added yet!\n");
        return;
    }

    printf("Enter habit number (1-%d): ", habitCount);
    if (scanf("%d", &h) != 1)
    {
        printf("Invalid input!\n");
        while (getchar() != '\n');
        return;
    }

    if (h < 1 || h > habitCount)
    {
        printf("Invalid habit number!\n");
        return;
    }

    printf("Enter day index (0-Mon to 6-Sun): ");
    if (scanf("%d", &day) != 1)
    {
        printf("Invalid input!\n");
        while (getchar() != '\n');
        return;
    }

    if (day < 0 || day > 6)
    {
        printf("Invalid day index!\n");
        return;
    }

    printf("Enter 1 for Done or 0 for Missed: ");
    if (scanf("%d", &value) != 1)
    {
        printf("Invalid input!\n");
        while (getchar() != '\n');
        return;
    }

    if (value != 0 && value != 1)
    {
        printf("Enter only 0 or 1!\n");
        return;
    }

    habitDays[h - 1][day] = value;

    printf("Completion updated successfully!\n");
}

void weeklyReport()
{
    int i, j, total;
    int max = -1, best = 0;
    float percentage;

    if (habitCount == 0)
    {
        printf("No habits available!\n");
        return;
    }

    printf("\n===== WEEKLY REPORT =====\n");

    for (i = 0; i < habitCount; i++)
    {
        total = 0;

        for (j = 0; j < 7; j++)
        {
            total = total + habitDays[i][j];
        }

        percentage = (total / 7.0) * 100;

        printf("\nHabit: %s\n", habitNames[i]);
        printf("Days completed: %d/7\n", total);
        printf("Weekly percentage: %.2f%%\n", percentage);

        if (total >= 5)
        {
            printf("*** Target Achieved! ***\n");
        }
        else
        {
            printf("Target Not Achieved!\n");
        }

        if (total > max)
        {
            max = total;
            best = i;
        }
    }

    printf("\nMost Consistent Habit: %s\n", habitNames[best]);
    printf("Completed %d out of 7 days.\n", max);
}

int main()
{
    int choice;

    do
    {
        printf("\n===== WEEKLY HABIT TRACKER =====\n");
        printf("1. Add Habit\n");
        printf("2. Update Completion\n");
        printf("3. View Weekly Report\n");
        printf("4. Exit\n");

        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1)
        {
            printf("Invalid input! Enter a number.\n");
            while (getchar() != '\n');
            continue;
        }

        switch (choice)
        {
            case 1:
                addHabit();
                break;

            case 2:
                updateHabit();
                break;

            case 3:
                weeklyReport();
                break;

            case 4:
                printf("Thank you for using Habit Tracker!\n");
                break;

            default:
                printf("Invalid choice! Try again.\n");
        }

    } while (choice != 4);

    return 0;
}
