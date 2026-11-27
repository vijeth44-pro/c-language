#include <stdio.h>

#define MAX 100

void copyStack(int src[], int srcTop, int dest[], int *destTop) {
    int aux[MAX], auxTop = -1;

    // Transfer from source to auxiliary stack (reverses order)
    for (int i = srcTop; i >= 0; i--) {
        aux[++auxTop] = src[i];
    }

    // Transfer from auxiliary to destination stack (restores original order)
    *destTop = -1;
    while (auxTop != -1) {
        dest[++(*destTop)] = aux[auxTop--];
    }
}

int main() {
    int src[MAX] = {10, 20, 30, 40}, srcTop = 3;
    int dest[MAX], destTop = -1;

    copyStack(src, srcTop, dest, &destTop);

    printf("Destination stack (top to bottom): ");
    for (int i = destTop; i >= 0; i--) printf("%d ", dest[i]);
    printf("\n");
    return 0;
}