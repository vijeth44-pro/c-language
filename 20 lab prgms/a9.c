#include <stdio.h>
#include <string.h>

void firstNonRepeating(char *stream) {
    int freq[26] = {0};
    char queue[1000];
    int front = 0, rear = 0;

    for (int i = 0; stream[i] != '\0'; i++) {
        char ch = stream[i];
        freq[ch - 'a']++;
        queue[rear++] = ch;

        while (front < rear && freq[queue[front] - 'a'] > 1) {
            front++;
        }

        if (front == rear)
            printf("-1 ");
        else
            printf("%c ", queue[front]);
    }
    printf("\n");
}

int main() {
    char stream[1000];
    printf("Enter lowercase character stream: ");
    scanf("%s", stream);
    firstNonRepeating(stream);
    return 0;
}