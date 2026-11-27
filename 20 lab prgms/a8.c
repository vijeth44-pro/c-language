#include <stdio.h>
#include <string.h>

#define MAX 1000

void generateBinary(int n) {
    char queue[MAX][35];
    int front = 0, rear = 0;

    strcpy(queue[rear++], "1");

    for (int i = 1; i <= n; i++) {
        char curr[35];
        strcpy(curr, queue[front++]);
        printf("%s ", curr);

        char s1[35], s2[35];
        sprintf(s1, "%s0", curr);
        sprintf(s2, "%s1", curr);

        strcpy(queue[rear++], s1);
        strcpy(queue[rear++], s2);
    }
    printf("\n");
}

int main() {
    int n;
    printf("Enter N: ");
    scanf("%d", &n);
    generateBinary(n);
    return 0;
}
