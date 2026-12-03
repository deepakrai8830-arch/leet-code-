#include <stdbool.h>
#include <stdlib.h>

static int compareInts(const void* a, const void* b) {
    int valA = *(const int*)a;
    int valB = *(const int*)b;
    // Avoid subtraction overflow since -10^9 <= nums[i] <= 10^9
    return (valA > valB) - (valA < valB);
}

bool containsDuplicate(int* nums, int numsSize) {
    if (nums == NULL || numsSize <= 1) {
        return false;
    }

    qsort(nums, numsSize, sizeof(int), compareInts);

    for (int i = 1; i < numsSize; i++) {
        if (nums[i] == nums[i - 1]) {
            return true;
        }
    }

    return false;
}