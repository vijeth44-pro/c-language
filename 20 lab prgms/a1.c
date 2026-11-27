#include <stdio.h>
#include <string.h>

void removeConsecutiveDuplicates(char *str) {
    int n = strlen(str);
    char stack[1000];
    int top = -1;

    for (int i = 0; i < n; i++) {
        if (top != -1 && stack[top] == str[i]) {
            top--; // Pop duplicate
        } else {
            stack[++top] = str[i]; // Push unique
        }
    }
    stack[++top] = '\0';
    printf("Resulting string: %s\n", stack);
}

int main() {
    char str[1000];
    printf("Enter string: ");
    scanf("%s", str);
    removeConsecutiveDuplicates(str);
    return 0;
}