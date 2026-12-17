#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Task
{
    int id;
    char name[31];
    int status;
    struct Task *next;
} Task;

typedef struct QueueNode
{
    int id;
    struct QueueNode *next;
} QueueNode;

typedef struct StackNode
{
    int id;
    struct StackNode *next;
} StackNode;

QueueNode *front = NULL;
QueueNode *rear = NULL;

StackNode *top = NULL;

Task *findTask(Task *head, int id)
{

    Task *cur = head;

    while (cur != NULL)
    {

        if (cur->id == id)
        {
            return cur;
        }

        cur = cur->next;
    }

    return NULL;
}

int enqueue(int id)
{

    QueueNode *newNode = malloc(sizeof(QueueNode));

    if (newNode == NULL)
    {
        return 0;
    }

    newNode->id = id;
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

    return 1;
}

int dequeue(int *id)
{

    if (front == NULL)
    {
        return 0;
    }

    QueueNode *temp = front;

    *id = temp->id;

    front = front->next;

    if (front == NULL)
    {
        rear = NULL;
    }

    free(temp);

    return 1;
}

int push(int id)
{

    StackNode *newNode = malloc(sizeof(StackNode));

    if (newNode == NULL)
    {
        return 0;
    }

    newNode->id = id;
    newNode->next = top;

    top = newNode;

    return 1;
}

int pop(int *id)
{

    if (top == NULL)
    {
        return 0;
    }

    StackNode *temp = top;

    *id = temp->id;

    top = top->next;

    free(temp);

    return 1;
}

void addTask(Task **head, Task **tail, int id, char name[])
{

    if (findTask(*head, id) != NULL)
    {
        return;
    }

    Task *new_task = malloc(sizeof(Task));

    if (new_task == NULL)
    {
        return;
    }

    new_task->id = id;
    strcpy(new_task->name, name);
    new_task->status = 0;
    new_task->next = NULL;

    if (!enqueue(id))
    {
        free(new_task);
        return;
    }

    if (*head == NULL)
    {
        *head = *tail = new_task;
    }
    else
    {
        (*tail)->next = new_task;
        *tail = new_task;
    }
}

void processTask(Task *head)
{

    if (front == NULL)
    {
        return;
    }

    int id = front->id;

    Task *task = findTask(head, id);

    if (task == NULL)
    {
        return;
    }

    if (!push(id))
    {
        return;
    }

    dequeue(&id);

    task->status = 1;

    printf("Processed: %d %s\n", task->id, task->name);
}

void undoTask(Task *head)
{

    if (top == NULL)
    {
        return;
    }

    int id = top->id;

    Task *task = findTask(head, id);

    if (task == NULL)
    {
        return;
    }

    if (!enqueue(id))
    {
        return;
    }

    pop(&id);

    task->status = 0;

    printf("Undo successful: %d\n", id);
}

void displayStatus(Task *head, int id)
{

    Task *task = findTask(head, id);

    if (task == NULL)
    {
        return;
    }

    printf("%d %s %s\n",
           task->id,
           task->name,
           task->status == 0 ? "WAITING" : "COMPLETED");
}

void displayTasks(Task *head)
{

    if (head == NULL)
    {
        return;
    }

    Task *cur = head;

    while (cur != NULL)
    {

        printf("%d %s %s\n",
               cur->id,
               cur->name,
               cur->status == 0 ? "WAITING" : "COMPLETED");

        cur = cur->next;
    }
}

void freeAll(Task *head)
{

    Task *cur;

    while (head != NULL)
    {

        cur = head;
        head = head->next;

        free(cur);
    }

    QueueNode *qtemp;

    while (front != NULL)
    {

        qtemp = front;
        front = front->next;

        free(qtemp);
    }

    rear = NULL;

    StackNode *temp;

    while (top != NULL)
    {

        temp = top;
        top = top->next;

        free(temp);
    }
}

int main()
{

    Task *head = NULL;
    Task *tail = NULL;

    int C;

    scanf("%d", &C);

    for (int i = 0; i < C; i++)
    {

        char command[10];

        scanf("%9s", command);

        if (strcmp(command, "ADD") == 0)
        {

            int id;
            char name[31];

            scanf("%d %30s", &id, name);

            addTask(&head, &tail, id, name);
        }

        else if (strcmp(command, "PROCESS") == 0)
        {

            processTask(head);
        }

        else if (strcmp(command, "UNDO") == 0)
        {

            undoTask(head);
        }

        else if (strcmp(command, "STATUS") == 0)
        {

            int id;

            scanf("%d", &id);

            displayStatus(head, id);
        }

        else if (strcmp(command, "DISPLAY") == 0)
        {

            displayTasks(head);
        }

        else if (strcmp(command, "EXIT") == 0)
        {

            break;
        }
    }

    freeAll(head);

    return 0;
}
