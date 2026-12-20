#include <stdio.h>

typedef struct
{
    int h;
    int m;
    int node;
    int requests;
    int failures;
} Event;

int main()
{
    Event events[50] = {
    { 14, 35, 101, 250, 12 },
    { 9, 20, 102, 180, 5 },
    { 16, 45, 103, 300, 18 }
    };

    int eventCount = 3;
    int additionalCount;

    printf("====================================\n");
    printf("      API AUTHORIZATION SERVICE\n");
    printf("====================================\n");

    printf("\nHow many new events do you want to add? ");

    if (scanf_s("%d", &additionalCount) != 1 ||
        additionalCount < 0 ||
        additionalCount > 50 - eventCount)
    {
        printf("Invalid number of events!\n");
        return 1;
    }

    for (int i = 0; i < additionalCount; i++)
    {
        printf("\nEnter data for Event %d:\n", eventCount + 1);

        printf("Hours: ");
        if (scanf_s("%d", &events[eventCount].h) != 1)
            return 1;

        printf("Minutes: ");
        if (scanf_s("%d", &events[eventCount].m) != 1)
            return 1;

        printf("Node: ");
        if (scanf_s("%d", &events[eventCount].node) != 1)
            return 1;

        printf("Requests: ");
        if (scanf_s("%d", &events[eventCount].requests) != 1)
            return 1;

        printf("Failures: ");
        if (scanf_s("%d", &events[eventCount].failures) != 1)
            return 1;

        eventCount++;
    }

    printf("\n====================================\n");
    printf("          ALL EVENTS\n");
    printf("====================================\n");

    for (int i = 0; i < eventCount; i++)
    {
        printf("\nEvent %d:\n", i + 1);

        printf("Time: %02d:%02d\n",
            events[i].h, events[i].m);

        printf("Node: %d\n", events[i].node);

        printf("Requests: %d\n", events[i].requests);

        printf("Failures: %d\n", events[i].failures);
    }

    printf("\nPress Enter to exit...");

    printf("\nPress Enter to exit...");

    return 0;
}