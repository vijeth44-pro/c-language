#include <stdio.h>

#define MAX 100

void sortStack(int stack[], int *top) {
    int tempStack[MAX], tempTop = -1;

    while (*top != -1) {
        int curr = stack[(*top)--];
        // Pop elements from tempStack greater than curr (so largest stays on top of tempStack)
        while (tempTop != -1 && tempStack[tempTop] > curr) {
            stack[++(*top)] = tempStack[tempTop--];
        }
        tempStack[++tempTop] = curr;
    }

    // Transfer back so smallest is on top (ascending order from top to bottom)
    while (tempTop != -1) {
        stack[++(*top)] = tempStack[tempTop--];
    }
}

int main() {
    int stack[MAX] = {34, 3, 31, 98, 92, 23};
    int top = 5;

    sortStack(stack, &top);
    printf("Sorted stack (top to bottom): ");
    while (top != -1) {
        printf("%d ", stack[top--]);
    }
    printf("\n");
    return 0;
}