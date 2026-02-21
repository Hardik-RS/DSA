#include <stdio.h>
#include <conio.h>
#include <stdlib.h>

struct Node
{
    int data;
    struct Node *next;
};

struct Node *head = NULL;

void insert(int val)
{
    struct Node *newNode = (struct Node *)malloc(sizeof(struct Node));
    struct Node *temp;
    newNode->data = val;
    if (head == NULL)
    {
        head = newNode;
        head->next = head;  
    }
    else
    {
        temp = head;
        while (temp->next != head)  
        {
            temp = temp->next;
        }
        temp->next = newNode;
        newNode->next = head;  
    }
    printf("Inserted %d\n", val);
}

void delete(int val)
{
    struct Node *temp = head, *prev = NULL;
    if (head == NULL)
    {
        printf("List is Empty\n");
        return;
    }

    
    if (head->data == val && head->next == head)
    {
        free(head);
        head = NULL;
        printf("Deleted element: %d\n", val);
        return;
    }

    
    if (head->data == val)
    {
        prev = head;
        
        while (prev->next != head)
        {
            prev = prev->next;
        }
        prev->next = head->next;
        temp = head;
        head = head->next;
        free(temp);
        printf("Deleted element: %d\n", val);
        return;
    }

    
    prev = head;
    temp = head->next;
    while (temp != head && temp->data != val)
    {
        prev = temp;
        temp = temp->next;
    }
    if (temp == head)
    {
        printf("Element not found\n");
    }
    else
    {
        prev->next = temp->next;
        free(temp);
        printf("Deleted element: %d\n", val);
    }
}

void modify(int oldVal, int newVal)
{
    struct Node *temp = head;
    if (head == NULL)
    {
        printf("List is Empty\n");
        return;
    }
    do
    {
        if (temp->data == oldVal)
        {
            temp->data = newVal;
            printf("Modified element %d to %d\n", oldVal, newVal);
            return;
        }
        temp = temp->next;
    } while (temp != head);
    printf("Element not found\n");
}

void display()
{
    struct Node *temp = head;
    if (head == NULL)
    {
        printf("List is Empty\n");
        return;
    }
    printf("List elements: ");
    do
    {
        printf("%d ", temp->data);
        temp = temp->next;
    } while (temp != head);
    printf("\n");
}

void main()
{
    int choice, val, oldVal, newVal;
    clrscr();
    do
    {
        printf("\n--- Singly Circular Linked List Menu ---\n");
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
            printf("Enter value to insert: ");
            scanf("%d", &val);
            insert(val);
            break;

        case 2:
            printf("Enter value to delete: ");
            scanf("%d", &val);
            delete(val);
            break;

        case 3:
            printf("Enter value to modify: ");
            scanf("%d", &oldVal);
            printf("Enter new value: ");
            scanf("%d", &newVal);
            modify(oldVal, newVal);
            break;

        case 4:
            display();
            break;

        case 5:
            printf("Exiting program...\n");
            break;

        default:
            printf("Invalid Choice\n");
        }
    } while (choice != 5);
    getch();
}
