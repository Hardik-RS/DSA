#include <stdio.h>
#include <stdlib.h>

typedef struct node {
    int data;
    struct node *right;
    struct node *down;
} NODE;

NODE* createMatrix(int rows, int cols) {
    int i, j;
    NODE *head = NULL;
    NODE *rowStart = NULL;
    NODE *prevRowStart = NULL;
    NODE *temp = NULL;
    NODE *prev = NULL;
    NODE *up = NULL;

    for (i = 0; i < rows; i++) {
        prev = NULL;
        rowStart = NULL;
        up = prevRowStart;

        for (j = 0; j < cols; j++) {

            temp = (NODE*)malloc(sizeof(NODE));
            printf("Enter value for [%d][%d]: ", i, j);
            scanf("%d", &temp->data);
            temp->right = NULL;
            temp->down = NULL;

            if (rowStart == NULL)
                rowStart = temp;

            if (prev != NULL)
                prev->right = temp;

            prev = temp;

            /* LINK VERTICAL (DOWN POINTERS) */
            if (up != NULL) {
                up->down = temp;
                up = up->right;
            }
        }

        if (head == NULL)
            head = rowStart;

        prevRowStart = rowStart;
    }

    return head;
}

void displayMatrix(NODE *head) {
    NODE *row;
    NODE *col;

    if (head == NULL) {
        printf("\nMatrix is empty!\n");
        return;
    }

    printf("\nMatrix:\n");

    row = head;
    while (row != NULL) {
        col = row;
        while (col != NULL) {
            printf("%d ", col->data);
            col = col->right;
        }
        printf("\n");
        row = row->down;
    }
}

int main() {
    int choice;
    int rows, cols;
    NODE *head = NULL;

    while (1) {
        printf("\n--- MENU ---\n");
        printf("1. Create Matrix\n");
        printf("2. Display Matrix\n");
        printf("3. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter rows: ");
                scanf("%d", &rows);
                printf("Enter cols: ");
                scanf("%d", &cols);
                head = createMatrix(rows, cols);
                break;

            case 2:
                displayMatrix(head);
                break;

            case 3:
                printf("Exiting...\n");
                exit(0);

            default:
                printf("Invalid choice!\n");
        }
    }

    return 0;
}

