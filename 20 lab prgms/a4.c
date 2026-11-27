#include <stdio.h>

#define MAX 100
int stack[MAX], top = -1;

void push(int x) {
    if (top < MAX - 1) stack[++top] = x;
}

int pop() {
    return (top >= 0) ? stack[top--] : -1;
}

void insertAtBottom(int x) {
    if (top == -1) {
        push(x);
        return;
    }
    int temp = pop();
    insertAtBottom(x);
    push(temp);
}

void display() {
    for (int i = top; i >= 0; i--) printf("%d ", stack[i]);
    printf("\n");
}

int main() {
    push(10); push(20); push(30);
    printf("Original stack (top to bottom): ");
    display();

    insertAtBottom(5);
    printf("After inserting 5 at bottom: ");
    display();
    return 0;
}