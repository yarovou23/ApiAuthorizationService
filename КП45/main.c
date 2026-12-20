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
        Event newEvent;

        printf("\nEnter data for Event %d:\n", eventCount + 1);

        printf("Hours: ");
        if (scanf_s("%d", &newEvent.h) != 1)
            return 1;

        printf("Minutes: ");
        if (scanf_s("%d", &newEvent.m) != 1)
            return 1;

        printf("Node: ");
        if (scanf_s("%d", &newEvent.node) != 1)
            return 1;

        printf("Requests: ");
        if (scanf_s("%d", &newEvent.requests) != 1)
            return 1;

        printf("Failures: ");
        if (scanf_s("%d", &newEvent.failures) != 1)
            return 1;

        if (newEvent.h < 0 || newEvent.h > 23 ||
            newEvent.m < 0 || newEvent.m > 59 ||
            newEvent.node <= 0 ||
            newEvent.requests < 0 ||
            newEvent.failures < 0 ||
            newEvent.failures > newEvent.requests)
        {
            printf("\nInvalid event data!\n");
            printf("Event was not added.\n");
            return 1;
        }

        events[eventCount] = newEvent;
        eventCount++;

        printf("\nEvent successfully added!\n");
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

    return 0;
}