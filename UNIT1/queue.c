#include <stdio.h>
#define MAX 5

int queue[MAX];
int front = -1, rear = -1;

void insert() {
    int item;
    if (rear == MAX - 1) {
	printf("Queue is full\n");
	return;
    }
    printf("Enter item to insert: ");
    scanf("%d", &item);
    if (front == -1) {
	front = 0;
    }
    queue[++rear] = item;
    printf("Item inserted: %d\n", item);
}

void delete() {
    if (front == -1 || front > rear) {
	printf("Queue is empty\n");
	return;
    }
    printf("Item deleted: %d\n", queue[front]);
    front++;
    if (front > rear) {
	front = rear = -1;
    }
}

void modify() {
    int old_item, new_item, i;
    printf("Enter old item: ");
    scanf("%d", &old_item);
    printf("Enter new item: ");
    scanf("%d", &new_item);
    for (i = front; i <= rear; i++) {
	if (queue[i] == old_item) {
	    queue[i] = new_item;
	    printf("Item modified: %d -> %d\n", old_item, new_item);
	    return;
	}
    }
    printf("Item not found in queue\n");
}

void display() {
    int i;
    if (front == -1 || front > rear) {
	printf("Queue is empty\n");
	return;
    }
    printf("Queue elements: ");
    for (i = front; i <= rear; i++) {
	printf("%d ", queue[i]);
    }
    printf("\n");
}

int main() {

    int choice;
    while (1) {
	clrscr();
	printf("\nQueue Operations Menu:\n");
	printf("1. Insert\n");
	printf("2. Delete\n");
	printf("3. Modify\n");
	printf("4. Display\n");
	printf("5. Exit\n");
	printf("Enter your choice: ");
	scanf("%d", &choice);

	switch (choice) {
	    case 1:
		insert();
		break;
	    case 2:
		delete();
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
    }
    return 0;
}
