#include <stdio.h>
#include <stdlib.h>

#define MAX 10

struct Block {
    int size;
    int allocated;
};

struct Block memory[MAX];
int n;  


void createBlocks() {
    int i = 0;            

    printf("Enter number of memory blocks: ");
    scanf("%d", &n);

    for (i = 0; i < n; i++) {
        printf("Enter size of block %d: ", i + 1);
        scanf("%d", &memory[i].size);
        memory[i].allocated = 0;
    }
}

void displayBlocks() {
    int i = 0;   // initialize variables at start

    printf("\nBlock No.\tSize\tStatus\n");
    for (i = 0; i < n; i++) {
        printf("%d\t\t%d\t%s\n",
               i + 1,
               memory[i].size,
               memory[i].allocated ? "Allocated" : "Free");
    }
}

void allocate() {
    int processSize = 0;  
    int bestIdx = -1;
    int i = 0;        

    printf("Enter size of process to allocate: ");
    scanf("%d", &processSize);

    for (i = 0; i < n; i++) {
        if (memory[i].allocated == 0 && memory[i].size >= processSize) {
            if (bestIdx == -1 || memory[i].size < memory[bestIdx].size) {
                bestIdx = i;
            }
        }
    }

    if (bestIdx == -1) {
        printf("No suitable block found for process size %d!\n", processSize);
        return;
    }

    printf("Process allocated to block %d (block size = %d)\n",
           bestIdx + 1, memory[bestIdx].size);

    memory[bestIdx].allocated = 1;
    memory[bestIdx].size -= processSize;

    if (memory[bestIdx].size == 0)
        printf("Block %d fully used.\n", bestIdx + 1);
    else
        printf("Remaining size in block %d: %d\n",
               bestIdx + 1, memory[bestIdx].size);
}

void deallocate() {
    int blockNum = 0;
    int restoredSize = 0;

    printf("Enter block number to deallocate: ");
    scanf("%d", &blockNum);

    if (blockNum < 1 || blockNum > n) {
        printf("Invalid block number!\n");
        return;
    }

    if (memory[blockNum - 1].allocated == 0) {
        printf("Block %d is already free!\n", blockNum);
        return;
    }

    printf("Enter size to restore to block %d: ", blockNum);
    scanf("%d", &restoredSize);

    memory[blockNum - 1].allocated = 0;
    memory[blockNum - 1].size += restoredSize;

    printf("Block %d deallocated and restored size = %d\n",
           blockNum, memory[blockNum - 1].size);
}

int main() {
    int choice = 0;   // initialize variables at start

    while (1) {
        printf("\n--- Best-Fit Storage Allocation Menu ---\n");
        printf("1. Create Memory Blocks\n");
        printf("2. Allocate\n");
        printf("3. Deallocate\n");
        printf("4. Display\n");
        printf("5. Exit\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: createBlocks(); break;
            case 2: allocate(); break;
            case 3: deallocate(); break;
            case 4: displayBlocks(); break;
            case 5: exit(0);
            default: printf("Invalid choice! Try again.\n");
        }
    }

    return 0;
}

