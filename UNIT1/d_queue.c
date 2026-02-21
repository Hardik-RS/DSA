#include <stdio.h>
#include <conio.h> 
#define MAX 5

int deque[MAX];
int front = -1, rear = -1;

void insert_front() {
    int item;
    if ((front == 0 && rear == MAX - 1) || (front == rear + 1)) {
        printf("Deque is full\n");
        return;
    }
    printf("Enter item to insert at front: ");
    scanf("%d", &item);
    if (front == -1) {
        front = rear = 0;
    } else if (front == 0) {
        front = MAX - 1;
    } else {
        front--;
    }
    deque[front] = item;
    printf("Item inserted at front: %d\n", item);
}

void insert_rear() {
    int item;
    if ((front == 0 && rear == MAX - 1) || (front == rear + 1)) {
        printf("Deque is full\n");
        return;
    }
    printf("Enter item to insert at rear: ");
    scanf("%d", &item);
    if (front == -1) {
        front = rear = 0;
    } else if (rear == MAX - 1) {
        rear = 0;
    } else {
        rear++;
    }
    deque[rear] = item;
    printf("Item inserted at rear: %d\n", item);
}

void delete_front() {
    if (front == -1) {
        printf("Deque is empty\n");
        return;
    }
    printf("Item deleted from front: %d\n", deque[front]);
    if (front == rear) {
        front = rear = -1;
    } else if (front == MAX - 1) {
        front = 0;
    } else {
        front++;
    }
}

void delete_rear() {
    if (front == -1) {
        printf("Deque is empty\n");
        return;
    }
    printf("Item deleted from rear: %d\n", deque[rear]);
    if (front == rear) {
        front = rear = -1;
    } else if (rear == 0) {
        rear = MAX - 1;
    } else {
        rear--;
    }
}

void modify() {
    int old_item, new_item, i;
    printf("Enter old item: ");
    scanf("%d", &old_item);
    printf("Enter new item: ");
    scanf("%d", &new_item);

    if (front == -1) {
        printf("Deque is empty\n");
        return;
    }

    if (front <= rear) {
        for (i = front; i <= rear; i++) {
            if (deque[i] == old_item) {
                deque[i] = new_item;
                printf("Item modified: %d -> %d\n", old_item, new_item);
                return;
            }
        }
    } else {
        for (i = front; i < MAX; i++) {
            if (deque[i] == old_item) {
                deque[i] = new_item;
                printf("Item modified: %d -> %d\n", old_item, new_item);
                return;
            }
        }
        for (i = 0; i <= rear; i++) {
            if (deque[i] == old_item) {
                deque[i] = new_item;
                printf("Item modified: %d -> %d\n", old_item, new_item);
                return;
            }
        }
    }
    printf("Item not found in deque\n");
}

void display() {
    int i;
    if (front == -1) {
        printf("Deque is empty\n");
        return;
    }
    printf("Deque elements: ");
    if (front <= rear) {
        for (i = front; i <= rear; i++) {
            printf("%d ", deque[i]);
        }
    } else {
        for (i = front; i < MAX; i++) {
            printf("%d ", deque[i]);
        }
        for (i = 0; i <= rear; i++) {
            printf("%d ", deque[i]);
        }
    }
    printf("\n");
}

int main() {
    int choice;

    while (1) {
	clrscr();

	printf("\nDeque Operations Menu:\n");
	printf("1. Insert at front\n");
	printf("2. Insert at rear\n");
	printf("3. Delete from front\n");
	printf("4. Delete from rear\n");
	printf("5. Modify\n");
	printf("6. Display\n");
	printf("7. Exit\n");
	printf("Enter your choice: ");
	scanf("%d", &choice);

	switch (choice) {
	    case 1:
		insert_front();
		break;
	    case 2:
		insert_rear();
		break;
	    case 3:
		delete_front();
		break;
	    case 4:
		delete_rear();
		break;
	    case 5:
		modify();
		break;
	    case 6:
		display();
		break;
	    case 7:
		printf("\nExiting...\n");
		return 0;
	    default:
		printf("Invalid choice, please try again.\n");
	}
       // printf("Press any key to continue...");
        getch();  
    }
    return 0;
}
