#include <stdio.h>
#include <string.h>

// Encode 10-letter DNA string into a 20-bit integer (A=0, C=1, G=2, T=3)
int encode(char c) {
    switch (c) {
        case 'A': return 0;
        case 'C': return 1;
        case 'G': return 2;
        case 'T': return 3;
    }
    return 0;
}

void findRepeatedDnaSequences(char *s) {
    int n = strlen(s);
    if (n <= 10) return;

    // 4^10 = 1,048,576 possible 10-letter DNA combinations
    static unsigned char count[1048576];
    memset(count, 0, sizeof(count));

    int hash = 0;
    int mask = (1 << 20) - 1; // Keep only lower 20 bits

    for (int i = 0; i < n; i++) {
        hash = ((hash << 2) | encode(s[i])) & mask;
        if (i >= 9) {
            if (count[hash] == 1) {
                char sub[11];
                strncpy(sub, s + i - 9, 10);
                sub[10] = '\0';
                printf("%s\n", sub);
            }
            if (count[hash] < 2) count[hash]++;
        }
    }
}

int main() {
    char s[] = "AAAAACCCCCAAAAACCCCCCAAAAAGGGTTT";
    printf("Repeated 10-letter DNA sequences:\n");
    findRepeatedDnaSequences(s);
    return 0;
}