#include <stdio.h>
#include <string.h>

int same(int a[], int b[]) {
    for (int i = 0; i < 256; i++) {
        if (a[i] != b[i])
            return 0;
    }
    return 1;
}

int main() {
    char str[1000], pattern[1000];

    scanf("%s", str);
    scanf("%s", pattern);

    int n = strlen(str);
    int m = strlen(pattern);

    if (m > n) {
        printf("No anagrams found");
        return 0;
    }

    int patternCount[256] = {0};
    int windowCount[256] = {0};

    // Create frequency arrays
    for (int i = 0; i < m; i++) {
        patternCount[(unsigned char)pattern[i]]++;
        windowCount[(unsigned char)str[i]]++;
    }

    printf("Anagrams found at indices: ");

    // Sliding window
    for (int i = 0; i <= n - m; i++) {

        if (same(patternCount, windowCount)) {
            printf("%d ", i);
        }

        // Move window
        if (i < n - m) {
            windowCount[(unsigned char)str[i]]--;
            windowCount[(unsigned char)str[i + m]]++;
        }
    }

    return 0;
}