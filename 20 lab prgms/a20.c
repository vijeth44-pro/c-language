#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char* shortestPalindrome(char* s) {
    int n = strlen(s);
    if (n <= 1) return s;

    // Create rev = reverse(s)
    char* rev = (char*)malloc((n + 1) * sizeof(char));
    for (int i = 0; i < n; i++) rev[i] = s[n - 1 - i];
    rev[n] = '\0';

    // Build combined string: s + '#' + rev
    int totalLen = 2 * n + 1;
    char* combined = (char*)malloc((totalLen + 1) * sizeof(char));
    sprintf(combined, "%s#%s", s, rev);

    // KMP LPS array to find longest palindromic prefix of s
    int* lps = (int*)calloc(totalLen, sizeof(int));
    for (int i = 1; i < totalLen; i++) {
        int len = lps[i - 1];
        while (len > 0 && combined[i] != combined[len]) {
            len = lps[len - 1];
        }
        if (combined[i] == combined[len]) len++;
        lps[i] = len;
    }

    int palPrefixLen = lps[totalLen - 1];
    int addLen = n - palPrefixLen;

    char* ans = (char*)malloc((n + addLen + 1) * sizeof(char));
    strncpy(ans, rev, addLen);
    strcpy(ans + addLen, s);

    free(rev);
    free(combined);
    free(lps);
    return ans;
}

int main() {
    char s1[] = "aacecaaa";
    char s2[] = "abcd";
    printf("Input: %s -> Output: %s\n", s1, shortestPalindrome(s1));
    printf("Input: %s -> Output: %s\n", s2, shortestPalindrome(s2));
    return 0;
}