#include <stdio.h>

int main() {
    int n;
    scanf("%d", &n);

    if (n < 0) {
        printf("Square root not possible");
        return 0;
    }

    int ans = 0;

    for (int i = 0; i <= n; i++) {
        if ((long long)i * i <= n)
            ans = i;
        else
            break;
    }

    printf("Square root = %d", ans);

    return 0;
}