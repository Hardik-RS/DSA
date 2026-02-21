#include <stdio.h>
#include <conio.h>  // Only needed for Turbo C++ users

#define MAX 10

void push(int value, int *top, int stack[]);
int pop(int *top, int stack[]);
int peep(int *top, int stack[]);
void display(int *top, int stack[]);

void main() {
    int top = -1;
    int stack[MAX];
    int topValue;
    int poppedValue;

    // Push elements
    push(5, &top, stack);
    push(10, &top, stack);
    push(15, &top, stack);

    printf("Stack after pushes:\n");
    display(&top, stack);

    // peep at top element
    topValue = peep(&top, stack);
    if (topValue != -1)
        printf("\nTop value (using peep): %d\n", topValue);

    // Pop top element
    poppedValue = pop(&top, stack);
    if (poppedValue != -1)
        printf("Popped value: %d\n", poppedValue);

    printf("\nStack after pop:\n");
    display(&top, stack);

    getch();  // Keeps the output screen open in Turbo C++
}

void push(int value, int *top, int stack[]) {
    if (*top < MAX - 1) {
        (*top)++;
        stack[*top] = value;
    } else {
        printf("Stack Overflow\n");
    }
}

int pop(int *top, int stack[]) {
    int val;
    if (*top >= 0) {
        val = stack[*top];
        (*top)--;
        return val;
    } else {
        printf("Stack Underflow\n");
        return -1;
    }
}

int peep(int *top, int stack[]) {
    if (*top >= 0) {
        return stack[*top];
    } else {
        printf("Stack is empty\n");
        return -1;
    }
}

void display(int *top, int stack[]) {
    int i;
    if (*top >= 0) {
        for (i = *top; i >= 0; i--) {
            printf("stack[%d] = %d\n", i, stack[i]);
        }
    } else {
        printf("Stack is empty\n");
    }
}
