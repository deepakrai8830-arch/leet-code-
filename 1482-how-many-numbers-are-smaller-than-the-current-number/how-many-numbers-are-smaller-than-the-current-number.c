#include <stdlib.h>

/**
 * Note: The returned array must be malloced, assume caller calls free().
 */
int* smallerNumbersThanCurrent(int* nums, int numsSize, int* returnSize) {
    int count[102] = {0};

    // Count frequency of each number (0 <= nums[i] <= 100)
    for (int i = 0; i < numsSize; i++) {
        count[nums[i] + 1]++;
    }

    // Prefix sum: count[v] becomes the total count of numbers strictly less than (v - 1)
    for (int i = 1; i <= 101; i++) {
        count[i] += count[i - 1];
    }

    int* ans = (int*)malloc(numsSize * sizeof(int));
    if (ans == NULL) {
        *returnSize = 0;
        return NULL;
    }

    for (int i = 0; i < numsSize; i++) {
        ans[i] = count[nums[i]];
    }

    *returnSize = numsSize;
    return ans;
}