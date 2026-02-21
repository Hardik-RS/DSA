#include <stdio.h>
#include <conio.h>

#define MAX 5

int queue[MAX];
int front = -1, rear = -1;
int i;

void insert()
{
    int item;
    if ((rear + 1) % MAX == front)
    {
        printf("Queue is full\n");
        return;
    }
    printf("Enter item to insert: ");
    scanf("%d", &item);
    if (front == -1)
    {
        front = 0;
        rear = 0;
    }
    else
    {
        rear = (rear + 1) % MAX;
    }
    queue[rear] = item;
    printf("Item inserted: %d\n", item);
}

void delete()
{
    if (front == -1)
    {
        printf("Queue is empty\n");
        return;
    }
    printf("Item deleted: %d\n", queue[front]);
    if (front == rear)
    {
        front = -1;
        rear = -1;
    }
    else
    {
        front = (front + 1) % MAX;
    }
}

void modify()
{
    int old_item, new_item, i;
    printf("Enter old item: ");
    scanf("%d", &old_item);
    printf("Enter new item: ");
    scanf("%d", &new_item);

    if (front == -1)
    {
        printf("Queue is empty\n");
        return;
    }

    if (front <= rear)
    {
        for (i = front; i <= rear; i++)
        {
            if (queue[i] == old_item)
            {
                queue[i] = new_item;
                printf("Item modified: %d -> %d\n", old_item, new_item);
                return;
            }
        }
    }
    else
    {
        for (i = front; i < MAX; i++)
        {
            if (queue[i] == old_item)
            {
                queue[i] = new_item;
                printf("Item modified: %d -> %d\n", old_item, new_item);
                return;
            }
        }
        for (i = 0; i <= rear; i++)
        {
            if (queue[i] == old_item)
            {
                queue[i] = new_item;
                printf("Item modified: %d -> %d\n", old_item, new_item);
                return;
            }
        }
    }
    printf("Item not found in queue\n");
}

void display()
{
    if (front == -1)
    {
        printf("Queue is empty\n");
        return;
    }
    printf("Queue elements: ");
    if (front <= rear)
    {
        for (i = front; i <= rear; i++)
        {
            printf("%d ", queue[i]);
        }
    }
    else
    {
        for (i = front; i < MAX; i++)
        {
            printf("%d ", queue[i]);
        }
        for (i = 0; i <= rear; i++)
        {
            printf("%d ", queue[i]);
        }
    }
    printf("\n");
}

int main()
{

    int choice;
    while (1)
    {
        clrscr();

        printf("\nCircular Queue Operations Menu:\n");
        printf("1. Insert\n");
        printf("2. Delete\n");
        printf("3. Modify\n");
        printf("4. Display\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
        case 1:
            insert();
            break;
        case 2:
            delete ();
            break;
        case 3:
            modify();
            break;
        case 4:
            display();
            break;
        case 5:
            printf("Exiting...\n");
            return 0;
        default:
            printf("Invalid choice. Please try again.\n");
        }

        // printf("\nPress any key to continue...");
        getch();
    }
    return 0;
}
