#include <stdio.h>
#include <stdlib.h>
#include <conio.h>

#define SIZE 50

// Binary Tree Node
struct Node {
    int data;
    struct Node *left;
    struct Node *right;
};

// Queue structure for level-order traversal (iterative)
struct Queue {
    struct Node* data[SIZE];
    int front, rear;
};

// Queue functions
void initQueue(struct Queue *q) {
    q->front = q->rear = -1;
}

int isEmpty(struct Queue *q) {
    return q->front == -1;
}

void enqueue(struct Queue *q, struct Node* node) {
    if (q->rear == SIZE - 1) {
        printf("\nQueue Overflow");
        return;
    }
    if (isEmpty(q))
        q->front = q->rear = 0;
    else
        q->rear++;
    q->data[q->rear] = node;
}

struct Node* dequeue(struct Queue *q) {
    if (isEmpty(q)) {
        printf("\nQueue Underflow");
        return NULL;
    }
    struct Node* temp = q->data[q->front];
    if (q->front == q->rear)
        q->front = q->rear = -1;
    else
        q->front++;
    return temp;
}

// Function to create new node
struct Node* createNode(int value) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    newNode->data = value;
    newNode->left = newNode->right = NULL;
    return newNode;
}

// Iterative Insert
void insert(struct Node** root, int value) {
    struct Node* newNode = createNode(value);

    if (*root == NULL) {
        *root = newNode;
        return;
    }

    struct Queue q;
    initQueue(&q);
    enqueue(&q, *root);

    while (!isEmpty(&q)) {
        struct Node* temp = dequeue(&q);

        if (temp->left == NULL) {
            temp->left = newNode;
            return;
        } else {
            enqueue(&q, temp->left);
        }

        if (temp->right == NULL) {
            temp->right = newNode;
            return;
        } else {
            enqueue(&q, temp->right);
        }
    }
}

// Iterative Display (Level Order Traversal)
void display(struct Node* root) {
    if (root == NULL) {
        printf("\nTree is empty.");
        return;
    }

    struct Queue q;
    initQueue(&q);
    enqueue(&q, root);

    printf("\nTree (Level Order): ");
    while (!isEmpty(&q)) {
        struct Node* temp = dequeue(&q);
        printf("%d ", temp->data);

        if (temp->left != NULL)
            enqueue(&q, temp->left);
        if (temp->right != NULL)
            enqueue(&q, temp->right);
    }
    printf("\n");
}

// Function to delete the deepest node
void deleteDeepest(struct Node* root, struct Node* delNode) {
    struct Queue q;
    initQueue(&q);
    enqueue(&q, root);

    struct Node* temp;

    while (!isEmpty(&q)) {
        temp = dequeue(&q);

        if (temp->left) {
            if (temp->left == delNode) {
                temp->left = NULL;
                free(delNode);
                return;
            } else {
                enqueue(&q, temp->left);
            }
        }

        if (temp->right) {
            if (temp->right == delNode) {
                temp->right = NULL;
                free(delNode);
                return;
            } else {
                enqueue(&q, temp->right);
            }
        }
    }
}

// Delete Node with given key (Iterative)
void deleteNode(struct Node** root, int key) {
    if (*root == NULL) {
        printf("\nTree is empty.");
        return;
    }

    if ((*root)->left == NULL && (*root)->right == NULL) {
        if ((*root)->data == key) {
            free(*root);
            *root = NULL;
            return;
        } else {
            printf("\nNode not found.");
            return;
        }
    }

    struct Queue q;
    initQueue(&q);
    enqueue(&q, *root);

    struct Node* keyNode = NULL;
    struct Node* temp = NULL;

    while (!isEmpty(&q)) {
        temp = dequeue(&q);

        if (temp->data == key)
            keyNode = temp;

        if (temp->left)
            enqueue(&q, temp->left);
        if (temp->right)
            enqueue(&q, temp->right);
    }

    if (keyNode != NULL) {
        int x = temp->data;  // last node's data
        deleteDeepest(*root, temp);
        keyNode->data = x;
    } else {
        printf("\nNode not found.");
    }
}

// Main Function
void main() {
    struct Node* root = NULL;
    int choice, val;
    do {
        printf("\n----- Binary Tree Menu -----");
        printf("\n1. Insert");
        printf("\n2. Display (Level Order)");
        printf("\n3. Delete Node");
        printf("\n4. Exit");
        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter value to insert: ");
                scanf("%d", &val);
                insert(&root, val);
                break;
            case 2:
                display(root);
                break;
            case 3:
                printf("Enter value to delete: ");
                scanf("%d", &val);
                deleteNode(&root, val);
                break;
            case 4:
                printf("\nExiting...");
                break;
            default:
                printf("\nInvalid choice!");
        }
    } while (choice != 4);

    getch();
}
