
#include <stdio.h>
#include <string.h>

#define MAX 20

int adj[MAX][MAX];
char device[MAX][30];
int n = 0;
int visited[MAX];

// Add a new computer/device
void addDevice()
{
    if (n == MAX)
    {
        printf("\nNetwork is full!\n");
        return;
    }

    printf("Enter device name: ");
    scanf("%29s", device[n]);

    n++;
    printf("Device added successfully!\n");
}

// Add connection between two devices
void addConnection()
{
    int a, b;

    if (n < 2)
    {
        printf("Add at least two devices first.\n");
        return;
    }

    printf("Enter device numbers (0 to %d): ", n - 1);
    scanf("%d %d", &a, &b);

    if (a < 0 || b < 0 || a >= n || b >= n || a == b)
    {
        printf("Invalid device numbers!\n");
        return;
    }

    adj[a][b] = 1;
    adj[b][a] = 1;

    printf("Connection added successfully!\n");
}

// Display adjacency matrix
void displayMatrix()
{
    int i, j;

    printf("\nADJACENCY MATRIX\n\n");

    printf("     ");
    for (i = 0; i < n; i++)
        printf("%-5d", i);

    printf("\n");

    for (i = 0; i < n; i++)
    {
        printf("%-5d", i);

        for (j = 0; j < n; j++)
            printf("%-5d", adj[i][j]);

        printf("\n");
    }

    printf("\nDEVICE LIST\n");
    for (i = 0; i < n; i++)
        printf("%d - %s\n", i, device[i]);
}

// Breadth First Search
void BFS(int start)
{
    int queue[MAX];
    int front = 0, rear = 0;
    int i, current;

    for (i = 0; i < n; i++)
        visited[i] = 0;

    queue[rear++] = start;
    visited[start] = 1;

    printf("\nBFS Traversal: ");

    while (front < rear)
    {
        current = queue[front++];
        printf("%s ", device[current]);

        for (i = 0; i < n; i++)
        {
            if (adj[current][i] == 1 && !visited[i])
            {
                queue[rear++] = i;
                visited[i] = 1;
            }
        }
    }

    printf("\n");
}

// Depth First Search
void DFS(int vertex)
{
    int i;

    visited[vertex] = 1;
    printf("%s ", device[vertex]);

    for (i = 0; i < n; i++)
    {
        if (adj[vertex][i] == 1 && !visited[i])
        {
            DFS(i);
        }
    }
}

// Check connectivity using BFS
int isConnected(int source, int destination)
{
    int queue[MAX];
    int front = 0, rear = 0;
    int i, current;

    for (i = 0; i < n; i++)
        visited[i] = 0;

    queue[rear++] = source;
    visited[source] = 1;

    while (front < rear)
    {
        current = queue[front++];

        if (current == destination)
            return 1;

        for (i = 0; i < n; i++)
        {
            if (adj[current][i] == 1 && !visited[i])
            {
                visited[i] = 1;
                queue[rear++] = i;
            }
        }
    }

    return 0;
}

// Find disconnected network components
void findComponents()
{
    int i, count = 0;

    for (i = 0; i < n; i++)
        visited[i] = 0;

    printf("\nNETWORK COMPONENTS:\n");

    for (i = 0; i < n; i++)
    {
        if (!visited[i])
        {
            count++;
            printf("Component %d: ", count);

            // BFS for each component
            int queue[MAX];
            int front = 0, rear = 0;

            queue[rear++] = i;
            visited[i] = 1;

            while (front < rear)
            {
                int current = queue[front++];
                printf("%s ", device[current]);

                for (int j = 0; j < n; j++)
                {
                    if (adj[current][j] == 1 && !visited[j])
                    {
                        visited[j] = 1;
                        queue[rear++] = j;
                    }
                }
            }

            printf("\n");
        }
    }

    printf("\nTotal Network Components: %d\n", count);
}

// Main function
int main()
{
    int choice, start, source, destination;

    do
    {
        printf("\n====================================\n");
        printf(" COMPUTER NETWORK CONNECTIVITY ANALYZER\n");
        printf("====================================\n");

        printf("1. Add Device\n");
        printf("2. Add Network Connection\n");
        printf("3. Display Adjacency Matrix\n");
        printf("4. BFS Traversal\n");
        printf("5. DFS Traversal\n");
        printf("6. Check Connectivity\n");
        printf("7. Find Network Components\n");
        printf("8. Exit\n");

        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                addDevice();
                break;

            case 2:
                addConnection();
                break;

            case 3:
                displayMatrix();
                break;

            case 4:
                if (n == 0)
                {
                    printf("No devices available!\n");
                    break;
                }

                printf("Enter starting device number: ");
                scanf("%d", &start);

                if (start >= 0 && start < n)
                    BFS(start);
                else
                    printf("Invalid device number!\n");

                break;

            case 5:
                if (n == 0)
                {
                    printf("No devices available!\n");
                    break;
                }

                printf("Enter starting device number: ");
                scanf("%d", &start);

                if (start >= 0 && start < n)
                {
                    for (int i = 0; i < n; i++)
                        visited[i] = 0;

                    printf("\nDFS Traversal: ");
                    DFS(start);
                    printf("\n");
                }
                else
                    printf("Invalid device number!\n");

                break;

            case 6:
                if (n < 2)
                {
                    printf("Add at least two devices first.\n");
                    break;
                }

                printf("Enter source and destination numbers: ");
                scanf("%d %d", &source, &destination);

                if (source < 0 || destination < 0 ||
                    source >= n || destination >= n)
                {
                    printf("Invalid device numbers!\n");
                }
                else if (isConnected(source, destination))
                {
                    printf("YES! Devices are connected.\n");
                }
                else
                {
                    printf("NO! Devices are not connected.\n");
                }

                break;

            case 7:
                if (n == 0)
                    printf("No devices available!\n");
                else
                    findComponents();

                break;

            case 8:
                printf("\nThank you for using the analyzer!\n");
                break;

            default:
                printf("Invalid choice! Try again.\n");
        }

    } while (choice != 8);

    return 0;
}
