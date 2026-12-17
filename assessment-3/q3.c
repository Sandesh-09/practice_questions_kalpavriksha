#include <stdio.h>
#include <stdlib.h>

typedef struct QueueNode
{
    int vehicleID;
    struct QueueNode *next;
} QueueNode;

QueueNode *front = NULL;
QueueNode *rear = NULL;

int queueCount = 0;

int **initializeParking(int R, int C)
{

    int **parking = malloc(R * sizeof(int *));

    if (parking == NULL)
    {
        return NULL;
    }

    for (int i = 0; i < R; i++)
    {

        parking[i] = malloc(C * sizeof(int));

        if (parking[i] == NULL)
        {

            for (int j = 0; j < i; j++)
            {
                free(parking[j]);
            }

            free(parking);
            return NULL;
        }
    }

    return parking;
}

int isWaiting(int id)
{

    QueueNode *cur = front;

    while (cur != NULL)
    {

        if (cur->vehicleID == id)
        {
            return 1;
        }

        cur = cur->next;
    }

    return 0;
}

int isParked(int **parking, int R, int C, int id)
{

    for (int i = 0; i < R; i++)
    {

        for (int j = 0; j < C; j++)
        {

            if (*(*(parking + i) + j) == id)
            {
                return 1;
            }
        }
    }

    return 0;
}

void enqueue(int id, int **parking, int R, int C, int Q)
{

    if (isWaiting(id) || isParked(parking, R, C, id))
    {
        return;
    }

    if (queueCount == Q)
    {
        return;
    }

    QueueNode *newNode = malloc(sizeof(QueueNode));

    if (newNode == NULL)
    {
        printf("Memory allocation failed\n");
        return;
    }

    newNode->vehicleID = id;
    newNode->next = NULL;

    if (front == NULL)
    {
        front = rear = newNode;
    }
    else
    {
        rear->next = newNode;
        rear = newNode;
    }

    queueCount++;

    printf("Vehicle %d added to queue\n", id);
}

int dequeue(int *id)
{

    if (front == NULL)
    {
        return 0;
    }

    QueueNode *temp = front;

    *id = temp->vehicleID;
    front = front->next;

    if (front == NULL)
    {
        rear = NULL;
    }

    free(temp);
    queueCount--;
    return 1;
}

void parkVehicle(int **parking, int R, int C)
{

    if (front == NULL)
    {
        return;
    }

    for (int i = 0; i < R; i++)
    {

        for (int j = 0; j < C; j++)
        {

            if (*(*(parking + i) + j) == 0)
            {

                int id = front->vehicleID;

                *(*(parking + i) + j) = id;

                dequeue(&id);

                printf("Vehicle %d parked at (%d,%d)\n",
                       id, i, j);

                return;
            }
        }
    }

    printf("PARKING FULL\n");
}

void exitVehicle(int **parking, int R, int C, int id)
{

    for (int i = 0; i < R; i++)
    {
        for (int j = 0; j < C; j++)
        {
            if (*(*(parking + i) + j) == id)
            {

                *(*(parking + i) + j) = 0;

                printf("Vehicle %d exited from (%d,%d)\n",
                       id, i, j);

                return;
            }
        }
    }
}

void displayParking(int **parking, int R, int C)
{

    for (int i = 0; i < R; i++)
    {

        for (int j = 0; j < C; j++)
        {

            int value = *(*(parking + i) + j);

            if (value > 0)
            {
                printf("1");
            }
            else
            {
                printf("%d", value);
            }

            if (j < C - 1)
            {
                printf(" ");
            }
        }

        printf("\n");
    }
}

void displayQueue()
{

    if (front == NULL)
    {
        return;
    }

    QueueNode *cur = front;

    while (cur != NULL)
    {

        printf("%d", cur->vehicleID);

        if (cur->next != NULL)
        {
            printf(" ");
        }

        cur = cur->next;
    }
}

void blockSlot(int **parking, int R, int C, int row, int col)
{

    int *slot = *(parking + row) + col;

    if (*slot == 0)
    {

        *slot = -1;

        printf("Slot (%d,%d) blocked\n", row, col);
    }
    else if (*slot == -1)
    {

        printf("slot blocked\n");
    }
    else
    {

        printf("slot occupied\n");
    }
}

void freeMemory(int **parking, int R)
{

    for (int i = 0; i < R; i++)
    {
        free(parking[i]);
    }

    free(parking);

    QueueNode *cur;

    while (front != NULL)
    {

        cur = front;
        front = front->next;

        free(cur);
    }

    rear = NULL;
    queueCount = 0;
}

int main()
{

    int R, C, Q, N;

    scanf("%d %d", &R, &C);

    int **parking = initializeParking(R, C);

    if (parking == NULL)
    {
        printf("Memory allocation failed\n");
        return 1;
    }

    for (int i = 0; i < R; i++)
    {

        for (int j = 0; j < C; j++)
        {

            scanf("%d", *(parking + i) + j);
        }
    }

    scanf("%d", &Q);
    scanf("%d", &N);

    for (int i = 0; i < N; i++)
    {

        char command[15];

        scanf("%14s", command);

        if (command[0] == 'E' && command[1] == 'N')
        {

            int id;

            scanf("%d", &id);

            enqueue(id, parking, R, C, Q);
        }

        else if (command[0] == 'P')
        {

            parkVehicle(parking, R, C);
        }

        else if (command[0] == 'E' && command[1] == 'X')
        {

            int id;

            scanf("%d", &id);

            exitVehicle(parking, R, C, id);
        }

        else if (command[0] == 'D')
        {

            displayParking(parking, R, C);
        }

        else if (command[0] == 'W')
        {

            displayQueue();
        }

        else if (command[0] == 'B')
        {

            int row, col;

            scanf("%d %d", &row, &col);

            blockSlot(parking, R, C, row, col);
        }
    }
    freeMemory(parking, R);
    return 0;
}
