#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Process
{
    int pid;
    char name[30];
    int priority;
    int burstTime;
    int status;
    struct Process *next;
} Process;

typedef struct HashNode
{
    Process *process;
    struct HashNode *next;
} HashNode;

typedef struct QueueNode
{
    int pid;
    struct QueueNode *next;
} QueueNode;

typedef struct StackNode
{
    int pid;
    struct StackNode *next;
} StackNode;

int hashFunction(int pid, int M)
{
    return pid % M;
}

Process *searchProcess(HashNode **hashTable, int pid, int M)
{
    int index = hashFunction(pid, M);
    HashNode *cur = hashTable[index];

    while (cur != NULL)
    {
        if (cur->process->pid == pid)
        {
            return cur->process;
        }
        cur = cur->next;
    }

    return NULL;
}

void insertHashMap(HashNode **hashTable, HashNode *newNode,
                   Process *process, int M)
{
    int index = hashFunction(process->pid, M);

    newNode->process = process;
    newNode->next = hashTable[index];
    hashTable[index] = newNode;
}

void enqueueNode(QueueNode **front, QueueNode **rear,
                 QueueNode *newNode, int *queueCount)
{
    newNode->next = NULL;

    if (*front == NULL)
    {
        *front = *rear = newNode;
    }
    else
    {
        (*rear)->next = newNode;
        *rear = newNode;
    }

    (*queueCount)++;
}

int dequeue(QueueNode **front, QueueNode **rear,
            int *queueCount, int *pid)
{
    if (*front == NULL)
    {
        return 0;
    }

    QueueNode *temp = *front;
    *pid = temp->pid;

    *front = (*front)->next;

    if (*front == NULL)
    {
        *rear = NULL;
    }

    free(temp);
    (*queueCount)--;

    return 1;
}

int push(StackNode **top, int pid)
{
    StackNode *newNode = malloc(sizeof(StackNode));

    if (newNode == NULL)
    {
        return 0;
    }

    newNode->pid = pid;
    newNode->next = *top;
    *top = newNode;

    return 1;
}

int pop(StackNode **top, int *pid)
{
    if (*top == NULL)
    {
        return 0;
    }

    StackNode *temp = *top;
    *pid = temp->pid;
    *top = (*top)->next;

    free(temp);

    return 1;
}

void createProcess(Process **head, Process **tail,
                   HashNode **hashTable,
                   QueueNode **front, QueueNode **rear,
                   int *queueCount, int queueCapacity,
                   int pid, char name[],
                   int priority, int burstTime, int M)
{

    if (searchProcess(hashTable, pid, M) != NULL)
    {
        printf("process already exists\n");
        return;
    }

    if (*queueCount >= queueCapacity)
    {
        printf("ready queue full\n");
        return;
    }

    Process *newProcess = malloc(sizeof(Process));
    HashNode *newHashNode = malloc(sizeof(HashNode));
    QueueNode *newQueueNode = malloc(sizeof(QueueNode));

    if (newProcess == NULL || newHashNode == NULL ||
        newQueueNode == NULL)
    {
        free(newProcess);
        free(newHashNode);
        free(newQueueNode);

        printf("memory allocation failed\n");
        return;
    }

    newProcess->pid = pid;
    strcpy(newProcess->name, name);
    newProcess->priority = priority;
    newProcess->burstTime = burstTime;
    newProcess->status = 0;
    newProcess->next = NULL;

    newQueueNode->pid = pid;

    if (*head == NULL)
    {
        *head = *tail = newProcess;
    }
    else
    {
        (*tail)->next = newProcess;
        *tail = newProcess;
    }

    insertHashMap(hashTable, newHashNode, newProcess, M);
    enqueueNode(front, rear, newQueueNode, queueCount);

    printf("process %d created successfully\n", pid);
}

void executeProcess(QueueNode **front, QueueNode **rear,
                    int *queueCount, StackNode **top,
                    HashNode **hashTable, int M)
{

    if (*front == NULL)
    {
        printf("no ready process\n");
        return;
    }

    int pid = (*front)->pid;
    Process *process = searchProcess(hashTable, pid, M);

    if (process == NULL)
    {
        return;
    }

    if (!push(top, pid))
    {
        printf("memory allocation failed\n");
        return;
    }

    dequeue(front, rear, queueCount, &pid);

    process->status = 1;

    printf("executing: %d %s\n", process->pid, process->name);

    process->status = 2;

    printf("process %d completed\n", pid);
}

void rollback(StackNode **top,
              QueueNode **front, QueueNode **rear,
              int *queueCount, int queueCapacity,
              HashNode **hashTable, int M)
{

    if (*top == NULL)
    {
        printf("no completed process to restore\n");
        return;
    }

    if (*queueCount >= queueCapacity)
    {
        printf("ready queue full\n");
        return;
    }

    int pid = (*top)->pid;
    Process *process = searchProcess(hashTable, pid, M);

    if (process == NULL)
    {
        return;
    }

    QueueNode *newNode = malloc(sizeof(QueueNode));

    if (newNode == NULL)
    {
        printf("memory allocation failed\n");
        return;
    }

    pop(top, &pid);

    process->status = 0;
    newNode->pid = pid;

    enqueueNode(front, rear, newNode, queueCount);

    printf("rollback successful: %d\n", pid);
}

void displaySearchResult(HashNode **hashTable, int pid, int M)
{
    Process *process = searchProcess(hashTable, pid, M);

    if (process == NULL)
    {
        printf("process not found\n");
        return;
    }

    printf("process found:\n");
    printf("pid: %d\n", process->pid);
    printf("name: %s\n", process->name);
    printf("priority: %d\n", process->priority);
    printf("burst time: %d\n", process->burstTime);

    if (process->status == 0)
    {
        printf("status: ready\n");
    }
    else if (process->status == 1)
    {
        printf("status: running\n");
    }
    else
    {
        printf("status: completed\n");
    }
}

void displayProcesses(Process *head)
{
    if (head == NULL)
    {
        printf("no registered processes\n");
        return;
    }

    printf("process registry:\n");

    Process *cur = head;

    while (cur != NULL)
    {
        char *status;

        if (cur->status == 0)
        {
            status = "ready";
        }
        else if (cur->status == 1)
        {
            status = "running";
        }
        else
        {
            status = "completed";
        }

        printf("%d %s %d %d %s\n",
               cur->pid, cur->name, cur->priority,
               cur->burstTime, status);

        cur = cur->next;
    }
}

void displayReadyQueue(QueueNode *front)
{
    printf("ready queue:\n");

    if (front == NULL)
    {
        printf("ready queue empty\n");
        return;
    }

    QueueNode *cur = front;

    while (cur != NULL)
    {
        printf("%d", cur->pid);

        if (cur->next != NULL)
        {
            printf(" ");
        }

        cur = cur->next;
    }

    printf("\n");
}

void freeMemory(Process **head, HashNode **hashTable, int M,
                QueueNode **front, StackNode **top)
{

    while (*head != NULL)
    {
        Process *temp = *head;
        *head = (*head)->next;
        free(temp);
    }

    for (int i = 0; i < M; i++)
    {
        HashNode *cur = hashTable[i];

        while (cur != NULL)
        {
            HashNode *temp = cur;
            cur = cur->next;
            free(temp);
        }
    }

    free(hashTable);

    while (*front != NULL)
    {
        QueueNode *temp = *front;
        *front = (*front)->next;
        free(temp);
    }

    while (*top != NULL)
    {
        StackNode *temp = *top;
        *top = (*top)->next;
        free(temp);
    }
}

int main()
{
    int M, queueCapacity, N;

    Process *head = NULL;
    Process *tail = NULL;

    QueueNode *front = NULL;
    QueueNode *rear = NULL;
    int queueCount = 0;

    StackNode *top = NULL;

    if (scanf("%d %d", &M, &queueCapacity) != 2 ||
        M <= 0 || queueCapacity <= 0)
    {
        return 1;
    }

    HashNode **hashTable = calloc(M, sizeof(HashNode *));

    if (hashTable == NULL)
    {
        printf("memory allocation failed\n");
        return 1;
    }

    if (scanf("%d", &N) != 1 || N < 0)
    {
        free(hashTable);
        return 1;
    }

    for (int i = 0; i < N; i++)
    {
        char command[15];

        if (scanf("%14s", command) != 1)
        {
            break;
        }

        if (strcmp(command, "CREATE") == 0)
        {
            int pid, priority, burstTime;
            char name[31];

            if (scanf("%d %30s %d %d",
                      &pid, name, &priority, &burstTime) != 4)
            {
                break;
            }

            createProcess(&head, &tail, hashTable,
                          &front, &rear, &queueCount, queueCapacity,
                          pid, name, priority, burstTime, M);
        }
        else if (strcmp(command, "EXECUTE") == 0)
        {
            executeProcess(&front, &rear, &queueCount,
                           &top, hashTable, M);
        }
        else if (strcmp(command, "ROLLBACK") == 0)
        {
            rollback(&top, &front, &rear, &queueCount,
                     queueCapacity, hashTable, M);
        }
        else if (strcmp(command, "SEARCH") == 0)
        {
            int pid;

            if (scanf("%d", &pid) != 1)
            {
                break;
            }

            displaySearchResult(hashTable, pid, M);
        }
        else if (strcmp(command, "DISPLAY") == 0)
        {
            displayProcesses(head);
        }
        else if (strcmp(command, "READY") == 0)
        {
            displayReadyQueue(front);
        }
        else if (strcmp(command, "EXIT") == 0)
        {
            break;
        }
    }

    freeMemory(&head, hashTable, M, &front, &top);

    return 0;
}
