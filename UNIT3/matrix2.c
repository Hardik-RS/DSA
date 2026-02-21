#include <stdio.h>
#include <stdlib.h>

typedef struct node {
    int data;
    struct node *right;
    struct node *down;
} NODE;

NODE* createMatrix(int r, int c) {
    NODE *head;
    NODE *prevRow;
    NODE *rowStart;
    NODE *prev;
    NODE *up;
    NODE *temp;
    int i, j;

    head = NULL;
    prevRow = NULL;

    for (i = 0; i < r; i++) {
        rowStart = NULL;
        prev = NULL;
        up = prevRow;

        for (j = 0; j < c; j++) {
            temp = (NODE*)malloc(sizeof(NODE));
            printf("Enter value [%d][%d]: ", i, j);
            scanf("%d", &temp->data);
            temp->right = NULL;
            temp->down = NULL;

            if (prev == NULL)
                rowStart = temp;
            else
                prev->right = temp;

            if (up != NULL) {
                up->down = temp;
                up = up->right;
            }

            prev = temp;
        }

        if (head == NULL)
            head = rowStart;

        prevRow = rowStart;
    }

    return head;
}

// ------------------ DISPLAY MATRIX ------------------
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

// ------------------ MATRIX ADDITION ------------------
NODE* matrixAddition(NODE *A, NODE *B, int r, int c) {
    NODE *result;
    NODE *prevRow;
    NODE *rowStart;
    NODE *prev;
    NODE *upa;
    NODE *ca;
    NODE *cb;
    NODE *temp;

    int i, j;

    result = NULL;
    prevRow = NULL;

    for (i = 0; i < r; i++) {
        rowStart = NULL;
        prev = NULL;
        upa = prevRow;

        ca = A;
        cb = B;

        for (j = 0; j < c; j++) {
            temp = (NODE*)malloc(sizeof(NODE));
            temp->data = ca->data + cb->data;
            temp->right = NULL;
            temp->down = NULL;

            if (prev == NULL)
                rowStart = temp;
            else
                prev->right = temp;

            if (upa != NULL) {
                upa->down = temp;
                upa = upa->right;
            }

            prev = temp;
            ca = ca->right;
            cb = cb->right;
        }

        if (result == NULL)
            result = rowStart;

        prevRow = rowStart;
        A = A->down;
        B = B->down;
    }

    return result;
}

// ------------------ MATRIX MULTIPLICATION ------------------
NODE* matrixMultiply(NODE *A, NODE *B, int r1, int c1, int c2) {
    NODE *result;
    NODE *prevRow;
    NODE *pRow;
    NODE *qCol;
    NODE *rowStart;
    NODE *prev;
    NODE *up;
    NODE *p;
    NODE *q;
    NODE *temp;

    int i, j, k, x, y;
    int sum;

    result = NULL;
    prevRow = NULL;

    for (i = 0; i < r1; i++) {

        pRow = A;
        for (x = 0; x < i; x++)
            pRow = pRow->down;

        rowStart = NULL;
        prev = NULL;
        up = prevRow;

        for (j = 0; j < c2; j++) {

            qCol = B;
            for (y = 0; y < j; y++)
                qCol = qCol->right;

            sum = 0;
            p = pRow;
            q = qCol;

            for (k = 0; k < c1; k++) {
                sum += p->data * q->data;
                p = p->right;
                q = q->down;
            }

            temp = (NODE*)malloc(sizeof(NODE));
            temp->data = sum;
            temp->right = NULL;
            temp->down = NULL;

            if (prev == NULL)
                rowStart = temp;
            else
                prev->right = temp;

            if (up != NULL) {
                up->down = temp;
                up = up->right;
            }

            prev = temp;
        }

        if (result == NULL)
            result = rowStart;

        prevRow = rowStart;
    }

    return result;
}

// ------------------ MAIN MENU ------------------
int main() {
    int choice;
    int r1, c1, r2, c2;
    NODE *A;
    NODE *B;
    NODE *C;

    A = NULL;
    B = NULL;
    C = NULL;

    while (1) {
        printf("\n--- MENU ---\n");
        printf("1. Create Matrix A\n");
        printf("2. Create Matrix B\n");
        printf("3. Add A + B\n");
        printf("4. Multiply A * B\n");
        printf("5. Display A\n");
        printf("6. Display B\n");
        printf("7. Display Result\n");
        printf("8. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            printf("Enter rows and cols for A: ");
            scanf("%d %d", &r1, &c1);
            A = createMatrix(r1, c1);
        }
        else if (choice == 2) {
            printf("Enter rows and cols for B: ");
            scanf("%d %d", &r2, &c2);
            B = createMatrix(r2, c2);
        }
        else if (choice == 3) {
            if (r1 == r2 && c1 == c2) {
                C = matrixAddition(A, B, r1, c1);
                printf("\nMatrix Addition Done.\n");
            } else {
                printf("\nAddition NOT possible! Dimensions mismatch.\n");
            }
        }
        else if (choice == 4) {
            if (c1 == r2) {
                C = matrixMultiply(A, B, r1, c1, c2);
                printf("\nMatrix Multiplication Done.\n");
            } else {
                printf("\nMultiplication NOT possible! (c1 must equal r2)\n");
            }
        }
        else if (choice == 5) {
            displayMatrix(A);
        }
        else if (choice == 6) {
            displayMatrix(B);
        }
        else if (choice == 7) {
            displayMatrix(C);
        }
        else if (choice == 8) {
            exit(0);
        }
        else {
            printf("Invalid choice!\n");
        }
    }

    return 0;
}

