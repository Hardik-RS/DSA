#include <stdio.h>

#define MAX 20

int blockSize[MAX];
int blockCount;
int allocated[MAX];

void allocate(int pid, int size) {
    int bestIdx;
    int i;

    bestIdx = -1;

    for (i = 0; i < blockCount; i++) {
        if (allocated[i] == -1 && blockSize[i] >= size) {
            if (bestIdx == -1 || blockSize[i] < blockSize[bestIdx]) {
                bestIdx = i;
            }
        }
    }

    if (bestIdx == -1) {
        printf("\nNo suitable block found for Process %d!\n", pid);
    } else {
        allocated[bestIdx] = pid;
        printf("\nProcess %d allocated to Block %d (Block Size = %d)\n",
               pid, bestIdx, blockSize[bestIdx]);
    }
}

void deallocate(int pid) {
    int i;
    int found;

    found = 0;

    for (i = 0; i < blockCount; i++) {
        if (allocated[i] == pid) {
            allocated[i] = -1;
            printf("\nProcess %d deallocated from Block %d\n", pid, i);
            found = 1;
            break;
        }
    }

    if (!found)
        printf("\nProcess %d not found in memory!\n", pid);
}

void display() {
    int i;

    printf("\nBlock\tSize\tStatus\n");
    printf("------------------------------\n");

    for (i = 0; i < blockCount; i++) {
        if (allocated[i] == -1)
            printf("%d\t%d\tFree\n", i, blockSize[i]);
        else
            printf("%d\t%d\tAllocated(PID=%d)\n", i, blockSize[i], allocated[i]);
    }
}

int main() {
    int choice;
    int pid;
    int size;
    int i;

    printf("Enter number of memory blocks: ");
    scanf("%d", &blockCount);

    printf("Enter size of each block:\n");
    for (i = 0; i < blockCount; i++) {
        printf("Block %d Size: ", i);
        scanf("%d", &blockSize[i]);
        allocated[i] = -1;
    }

    while (1) {
        printf("\n----- MENU -----\n");
        printf("1. Allocate Memory (Best-Fit)\n");
        printf("2. Deallocate Memory\n");
        printf("3. Display Memory Blocks\n");
        printf("4. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {

        case 1:
            printf("Enter Process ID: ");
            scanf("%d", &pid);
            printf("Enter Memory Size: ");
            scanf("%d", &size);
            allocate(pid, size);
            break;

        case 2:
            printf("Enter Process ID to Deallocate: ");
            scanf("%d", &pid);
            deallocate(pid);
            break;

        case 3:
            display();
            break;

        case 4:
            return 0;

        default:
            printf("Invalid choice!\n");
        }
    }

    return 0;
}

