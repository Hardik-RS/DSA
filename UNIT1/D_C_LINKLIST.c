#include <stdio.h>
#include <conio.h>
#include <stdlib.h>
#include <string.h>

struct Student
{
    int roll;
    char name[30];
    float marks;
    struct Student *prev, *next;
};

struct Student *head = NULL;

void insert(int roll, char name[], float marks)
{
    struct Student *newNode;
    struct Student *last;

    newNode = (struct Student *)malloc(sizeof(struct Student));
    newNode->roll = roll;
    strcpy(newNode->name, name);
    newNode->marks = marks;

    if (head == NULL)
    {
        head = newNode;
        head->next = head;
        head->prev = head;
    }
    else
    {
        last = head->prev;
        last->next = newNode;
        newNode->prev = last;
        newNode->next = head;
        head->prev = newNode;
    }
    printf("Inserted Roll No: %d\n", roll);
}

void delete(int roll)
{
    struct Student *temp;

    if (head == NULL)
    {
        printf("List is Empty\n");
        return;
    }

    temp = head;
    do
    {
        if (temp->roll == roll)
        {
            if (temp->next == temp)  
            {
                free(temp);
                head = NULL;
            }
            else
            {
                temp->prev->next = temp->next;
                temp->next->prev = temp->prev;
                if (temp == head)
                    head = temp->next;
                free(temp);
            }
            printf("Deleted Roll No: %d\n", roll);
            return;
        }
        temp = temp->next;
    } while (temp != head);

    printf("Student with Roll No %d not found\n", roll);
}

void modify(int roll, char newName[], float newMarks)
{
    struct Student *temp;

    if (head == NULL)
    {
        printf("List is Empty\n");
        return;
    }

    temp = head;
    do
    {
        if (temp->roll == roll)
        {
            strcpy(temp->name, newName);
            temp->marks = newMarks;
            printf("Modified Roll No %d\n", roll);
            return;
        }
        temp = temp->next;
    } while (temp != head);

    printf("Student with Roll No %d not found\n", roll);
}

void display()
{
    struct Student *temp;

    if (head == NULL)
    {
        printf("List is Empty\n");
        return;
    }

    temp = head;
    printf("\n--- Student Records ---\n");
    do
    {
        printf("Roll: %d, Name: %s, Marks: %.2f\n", temp->roll, temp->name, temp->marks);
        temp = temp->next;
    } while (temp != head);
}

void main()
{
    int choice, roll;
    char name[30];
    float marks;

    clrscr();

    do
    {
        printf("\n--- Doubly Circular Linked List Menu ---\n");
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
                printf("Enter Roll No: ");
                scanf("%d", &roll);
                printf("Enter Name: ");
                scanf("%s", name);
                printf("Enter Marks: ");
                scanf("%f", &marks);
                insert(roll, name, marks);
                break;

            case 2:
                printf("Enter Roll No to delete: ");
                scanf("%d", &roll);
                delete(roll);
                break;

            case 3:
                printf("Enter Roll No to modify: ");
                scanf("%d", &roll);
                printf("Enter New Name: ");
                scanf("%s", name);
                printf("Enter New Marks: ");
                scanf("%f", &marks);
                modify(roll, name, marks);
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
