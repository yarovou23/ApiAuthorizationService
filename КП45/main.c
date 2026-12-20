
#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>

#define BUFFER_SIZE 50
#define MAX_MESSAGES 10000
#define MAX_ARCHIVE 20000

typedef struct
{
    int h;
    int m;
    int node;
    int requests;
    int failures;
} Event;

// Check whether an event is a duplicate
int isDuplicate(Event event,
    Event archive[],
    int archiveCount,
    Event buffer[],
    int bufferCount)
{
    int i;

    for (i = 0; i < archiveCount; i++)
    {
        if (archive[i].node == event.node &&
            archive[i].requests == event.requests)
        {
            return 1;
        }
    }

    for (i = 0; i < bufferCount; i++)
    {
        if (buffer[i].node == event.node &&
            buffer[i].requests == event.requests)
        {
            return 1;
        }
    }

    return 0;
}

// Sort events by failures in descending order
void sortEvents(Event events[], int count)
{
    int i, j;

    for (i = 0; i < count - 1; i++)
    {
        for (j = 0; j < count - i - 1; j++)
        {
            if (events[j].failures < events[j + 1].failures)
            {
                Event temp = events[j];
                events[j] = events[j + 1];
                events[j + 1] = temp;
            }
        }
    }
}

// Process and archive one buffer
int processBuffer(
    Event buffer[],
    int* bufferCount,
    Event archive[],
    int* archiveCount,
    FILE* file,
    int* writtenCount)
{
    int i;

    sortEvents(buffer, *bufferCount);

    for (i = 0; i < *bufferCount; i++)
    {
        if (*archiveCount >= MAX_ARCHIVE)
        {
            printf("Archive capacity exceeded!\n");
            return 0;
        }

        if (fprintf(file, "%02d:%02d %d %d %d\n",
            buffer[i].h,
            buffer[i].m,
            buffer[i].node,
            buffer[i].requests,
            buffer[i].failures) < 0)
        {
            printf("Error writing archive!\n");
            return 0;
        }

        archive[*archiveCount] = buffer[i];
        (*archiveCount)++;
        (*writtenCount)++;
    }

    if (fflush(file) != 0)
    {
        printf("Error flushing archive!\n");
        return 0;
    }

    *bufferCount = 0;

    return 1;
}

int main()
{
    Event buffer[BUFFER_SIZE];

    static Event archive[MAX_ARCHIVE];

    int bufferCount = 0;
    int archiveCount = 0;

    int receivedCount = 0;
    int duplicateCount = 0;
    int writtenCount = 0;
    int invalidCount = 0;

    int messageCount;
    int searchThreshold;

    char line[256];

    FILE* file = NULL;

    printf("====================================\n");
    printf("      API AUTHORIZATION SERVICE\n");
    printf("====================================\n");

    // Load previously archived events

    FILE* oldFile = NULL;

    if (fopen_s(&oldFile, "events_archive.txt", "r") == 0
        && oldFile != NULL)
    {
        while (fgets(line, sizeof(line), oldFile) != NULL)
        {
            Event event;

            if (sscanf_s(line, "%d:%d %d %d %d",
                &event.h,
                &event.m,
                &event.node,
                &event.requests,
                &event.failures) == 5)
            {
                if (archiveCount >= MAX_ARCHIVE)
                {
                    fclose(oldFile);
                    printf("Archive is too large!\n");
                    return 1;
                }

                archive[archiveCount] = event;
                archiveCount++;
            }
        }

        fclose(oldFile);
    }

    printf("\nPreviously archived events: %d\n",
        archiveCount);

    // Input message count

    printf("\nHow many messages do you want to receive? ");

    if (scanf_s("%d", &messageCount) != 1 ||
        messageCount < 0 ||
        messageCount > MAX_MESSAGES)
    {
        printf("Invalid message count!\n");
        return 1;
    }

    // Input search threshold

    printf("\nEnter requests search threshold: ");

    if (scanf_s("%d", &searchThreshold) != 1 ||
        searchThreshold < 0)
    {
        printf("Invalid threshold!\n");
        return 1;
    }

    // Clear input buffer

    int ch;

    while ((ch = getchar()) != '\n' && ch != EOF)
    {
    }

    // Open archive for appending

    if (fopen_s(&file, "events_archive.txt", "a") != 0
        || file == NULL)
    {
        printf("Cannot open archive file!\n");
        return 1;
    }

    // Receive and process messages

    for (int i = 0; i < messageCount; i++)
    {
        Event event;
        char extra;

        printf("\nMessage %d\n", i + 1);

        printf("Enter message (HH:MM node requests failures):\n");

        if (fgets(line, sizeof(line), stdin) == NULL)
        {
            printf("Input error!\n");
            fclose(file);
            return 1;
        }

        receivedCount++;

        // Parse message

        if (sscanf_s(line, "%d:%d %d %d %d %c",
            &event.h,
            &event.m,
            &event.node,
            &event.requests,
            &event.failures,
            &extra) != 5)
        {
            printf("Invalid message format!\n");
            invalidCount++;
        }
        else if (
            event.h < 0 || event.h > 23 ||
            event.m < 0 || event.m > 59 ||
            event.node <= 0 ||
            event.requests < 0 ||
            event.failures < 0 ||
            event.failures > event.requests)
        {
            printf("Invalid event data!\n");
            invalidCount++;
        }
        else if (isDuplicate(
            event,
            archive,
            archiveCount,
            buffer,
            bufferCount))
        {
            printf("Duplicate event rejected!\n");
            duplicateCount++;
        }
        else
        {
            buffer[bufferCount] = event;
            bufferCount++;

            printf("Event accepted!\n");
        }

        // Archive every 50 received messages

        if ((i + 1) % BUFFER_SIZE == 0)
        {
            printf("\n--- ARCHIVING BUFFER ---\n");

            if (!processBuffer(
                buffer,
                &bufferCount,
                archive,
                &archiveCount,
                file,
                &writtenCount))
            {
                fclose(file);
                return 1;
            }

            printf("Buffer archived successfully!\n");
        }
    }

    // Archive remaining messages

    if (bufferCount > 0)
    {
        printf("\n--- FINAL BUFFER ARCHIVING ---\n");

        if (!processBuffer(
            buffer,
            &bufferCount,
            archive,
            &archiveCount,
            file,
            &writtenCount))
        {
            fclose(file);
            return 1;
        }
    }

    fclose(file);

    // Sort complete archive

    sortEvents(archive, archiveCount);

    // Rewrite archive in sorted order

    if (fopen_s(&file, "events_archive.txt", "w") != 0
        || file == NULL)
    {
        printf("Cannot update archive file!\n");
        return 1;
    }

    for (int i = 0; i < archiveCount; i++)
    {
        fprintf(file, "%02d:%02d %d %d %d\n",
            archive[i].h,
            archive[i].m,
            archive[i].node,
            archive[i].requests,
            archive[i].failures);
    }

    fclose(file);

    // Search events by requests threshold

    printf("\n====================================\n");
    printf("           SEARCH RESULTS\n");
    printf("====================================\n");

    int foundCount = 0;

    for (int i = 0; i < archiveCount; i++)
    {
        if (archive[i].requests > searchThreshold)
        {
            printf("\nTime: %02d:%02d\n",
                archive[i].h,
                archive[i].m);

            printf("Node: %d\n", archive[i].node);
            printf("Requests: %d\n", archive[i].requests);
            printf("Failures: %d\n", archive[i].failures);

            foundCount++;
        }
    }

    if (foundCount == 0)
    {
        printf("No matching events found.\n");
    }

    // Final statistics

    printf("\n====================================\n");
    printf("          FINAL STATISTICS\n");
    printf("====================================\n");

    printf("Received messages: %d\n", receivedCount);
    printf("Invalid messages: %d\n", invalidCount);
    printf("Duplicate messages: %d\n", duplicateCount);
    printf("Written to archive: %d\n", writtenCount);
    printf("Total archive records: %d\n", archiveCount);
    printf("Found by search: %d\n", foundCount);

    printf("\n====================================\n");
    printf("          END OF REPORT\n");
    printf("====================================\n");

    printf("\nArchive saved to events_archive.txt\n");

    return 0;
}
