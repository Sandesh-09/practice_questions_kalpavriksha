#include <stdio.h>
#include <stdlib.h>

typedef struct
{
    int pid;
    int freq;
} Hashmap;

int hashFunction(int pid, int m)
{
    return pid % m;
}

void initialize_hash_table(Hashmap *hashTable, int m)
{
    for (int i = 0; i < m; i++)
    {
        hashTable[i].pid = -1;
        hashTable[i].freq = 0;
    }
}

void insert(Hashmap *hashTable, int pid, int m)
{
    int idx = hashFunction(pid, m);

    for (int i = 0; i < m; i++)
    {
        int cur = (idx + i) % m;

        if (hashTable[cur].pid == pid)
        {
            hashTable[cur].freq++;
            return;
        }

        if (hashTable[cur].pid == -1)
        {
            hashTable[cur].pid = pid;
            hashTable[cur].freq = 1;
            return;
        }
    }
}

int searchProduct(Hashmap *hashTable, int pid, int m)
{
    int idx = hashFunction(pid, m);

    for (int i = 0; i < m; i++)
    {
        int cur = (idx + i) % m;

        if (hashTable[cur].pid == -1)
        {
            return -1;
        }

        if (hashTable[cur].pid == pid)
        {
            return cur;
        }
    }
    return -1;
}

void most_scanned(Hashmap *hashTable, int m)
{
    int maxFreq = 0;
    int pid = -1;

    for (int i = 0; i < m; i++)
    {
        if (hashTable[i].pid != -1)
        {

            if (hashTable[i].freq > maxFreq)
            {
                maxFreq = hashTable[i].freq;
                pid = hashTable[i].pid;
            }
            else if (hashTable[i].freq == maxFreq &&
                     hashTable[i].pid < pid)
            {
                pid = hashTable[i].pid;
            }
        }
    }

    if (pid == -1)
    {
        printf("Inventory is empty\n");
    }
    else
    {
        printf("\nMost Frequent Product: ", pid, maxFreq);
    }
}

void display(Hashmap *hashTable, int m)
{
    Hashmap *temp = malloc(m * sizeof(Hashmap));

    if (temp == NULL)
    {
        printf("Memory allocation failed\n");
        return;
    }

    int count = 0;

    for (int i = 0; i < m; i++)
    {
        if (hashTable[i].pid != -1)
        {
            temp[count++] = hashTable[i];
        }
    }

    for (int i = 0; i < count - 1; i++)
    {
        for (int j = 0; j < count - i - 1; j++)
        {

            if (temp[j].pid > temp[j + 1].pid)
            {
                Hashmap swap = temp[j];
                temp[j] = temp[j + 1];
                temp[j + 1] = swap;
            }
        }
    }

    for (int i = 0; i < count; i++)
    {
        printf("%d -> %d\n", temp[i].pid, temp[i].freq);
    }

    free(temp);
}

void freeMemory(Hashmap *hashTable)
{
    free(hashTable);
}

int main()
{
    int n, m, q;

    if (scanf("%d %d", &n, &m) != 2 || n < 0 || m <= 0)
    {
        printf("Invalid input\n");
        return 1;
    }

    Hashmap *hashTable = malloc(m * sizeof(Hashmap));

    if (hashTable == NULL)
    {
        printf("Memory allocation failed\n");
        return 1;
    }

    initialize_hash_table(hashTable, m);

    for (int i = 0; i < n; i++)
    {
        int pid;

        if (scanf("%d", &pid) != 1)
        {
            printf("Invalid input\n");
            freeMemory(hashTable);
            return 1;
        }

        insert(hashTable, pid, m);
    }

    if (scanf("%d", &q) != 1 || q < 0)
    {
        printf("Invalid query count\n");
        freeMemory(hashTable);
        return 1;
    }

    for (int i = 0; i < q; i++)
    {
        int pid;

        if (scanf("%d", &pid) != 1)
        {
            printf("Invalid input\n");
            freeMemory(hashTable);
            return 1;
        }

        int pos = searchProduct(hashTable, pid, m);

        if (pos != -1)
        {
            printf("%d found with frequency %d\n",
                   pid, hashTable[pos].freq);
        }
        else
        {
            printf("Product Not Found\n");
        }
    }

    most_scanned(hashTable, m);
    display(hashTable, m);
    freeMemory(hashTable);

    return 0;
}
