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
    Event testEvent = { 14, 35, 101, 250, 12 };

    printf("====================================\n");
    printf("      API AUTHORIZATION SERVICE\n");
    printf("====================================\n");

    printf("\nTest event:\n");

    printf("Time: %02d:%02d\n", testEvent.h, testEvent.m);
    printf("Node: %d\n", testEvent.node);
    printf("Requests: %d\n", testEvent.requests);
    printf("Failures: %d\n", testEvent.failures);

    printf("\nPress Enter to exit...");

    getchar();

    return 0;
}
