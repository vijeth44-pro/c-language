#include <stdio.h>

void decimalToBinary(int n) {
    if (n == 0) {
        printf("Binary: 0\n");
        return;
    }
    int stack[64], top = -1;
    while (n > 0) {
        stack[++top] = n % 2;
        n /= 2;
    }
    printf("Binary: ");
    while (top != -1) {
        printf("%d", stack[top--]);
    }
    printf("\n");
}

int main() {
    int num;
    printf("Enter decimal number: ");
    scanf("%d", &num);
    decimalToBinary(num);
    return 0;
}