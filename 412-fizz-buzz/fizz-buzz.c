#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/**
 * Note: The returned array must be malloced, assume caller calls free().
 */
char** fizzBuzz(int n, int* returnSize) {
    char** ans = (char**)malloc(n * sizeof(char*));
    if (ans == NULL) {
        *returnSize = 0;
        return NULL;
    }

    for (int i = 1; i <= n; i++) {
        if (i % 15 == 0) {
            ans[i - 1] = strdup("FizzBuzz");
        } else if (i % 3 == 0) {
            ans[i - 1] = strdup("Fizz");
        } else if (i % 5 == 0) {
            ans[i - 1] = strdup("Buzz");
        } else {
            // Max value of n is 10^4 (5 digits + null terminator = 6 bytes)
            ans[i - 1] = (char*)malloc(12 * sizeof(char));
            sprintf(ans[i - 1], "%d", i);
        }
    }

    *returnSize = n;
    return ans;
}