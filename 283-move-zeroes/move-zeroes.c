void moveZeroes(int* nums, int numsSize) {
    int writePos = 0;

    for (int readPos = 0; readPos < numsSize; readPos++) {
        if (nums[readPos] != 0) {
            if (readPos != writePos) {
                int temp = nums[writePos];
                nums[writePos] = nums[readPos];
                nums[readPos] = temp;
            }
            writePos++;
        }
    }
}