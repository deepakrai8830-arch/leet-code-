#include <stdlib.h>

static int compareInts(const void* a, const void* b) {
    int valA = *(const int*)a;
    int valB = *(const int*)b;
    return (valA > valB) - (valA < valB);
}

/**
 * Return an array of arrays of size *returnSize.
 * The sizes of the arrays are returned as *returnColumnSizes array.
 * Note: Both returned array and *columnSizes array must be malloced, assume caller calls free().
 */
int** threeSum(int* nums, int numsSize, int* returnSize, int** returnColumnSizes) {
    *returnSize = 0;
    *returnColumnSizes = NULL;

    if (nums == NULL || numsSize < 3) {
        return NULL;
    }

    qsort(nums, numsSize, sizeof(int), compareInts);

    int capacity = 64;
    int** result = (int**)malloc((size_t)capacity * sizeof(int*));
    int* colSizes = (int*)malloc((size_t)capacity * sizeof(int));
    if (result == NULL || colSizes == NULL) {
        free(result);
        free(colSizes);
        return NULL;
    }

    int count = 0;

    for (int i = 0; i < numsSize - 2; i++) {
        // Since nums is sorted, no triplet starting with a positive number can sum to 0
        if (nums[i] > 0) {
            break;
        }

        // Skip duplicate anchor elements
        if (i > 0 && nums[i] == nums[i - 1]) {
            continue;
        }

        int left = i + 1;
        int right = numsSize - 1;

        while (left < right) {
            long long sum = (long long)nums[i] + (long long)nums[left] + (long long)nums[right];

            if (sum == 0) {
                if (count == capacity) {
                    capacity *= 2;
                    int** newResult = (int**)realloc(result, (size_t)capacity * sizeof(int*));
                    int* newColSizes = (int*)realloc(colSizes, (size_t)capacity * sizeof(int));
                    if (newResult == NULL || newColSizes == NULL) {
                        for (int k = 0; k < count; k++) {
                            free(result[k]);
                        }
                        free(result);
                        free(colSizes);
                        *returnSize = 0;
                        return NULL;
                    }
                    result = newResult;
                    colSizes = newColSizes;
                }

                int* triplet = (int*)malloc(3 * sizeof(int));
                if (triplet == NULL) {
                    for (int k = 0; k < count; k++) {
                        free(result[k]);
                    }
                    free(result);
                    free(colSizes);
                    *returnSize = 0;
                    return NULL;
                }

                triplet[0] = nums[i];
                triplet[1] = nums[left];
                triplet[2] = nums[right];

                result[count] = triplet;
                colSizes[count] = 3;
                count++;

                left++;
                right--;

                // Skip duplicate values for left and right pointers
                while (left < right && nums[left] == nums[left - 1]) {
                    left++;
                }
                while (left < right && nums[right] == nums[right + 1]) {
                    right--;
                }
            } else if (sum < 0) {
                left++;
            } else {
                right--;
            }
        }
    }

    *returnSize = count;
    *returnColumnSizes = colSizes;
    return result;
}