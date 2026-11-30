int isSorted(int nums[], int size) {
    for (int i = 0; i < size - 1; i++) {
        if (nums[i] > nums[i + 1]) {
            return 0;
        }
    }
    return 1;
}

int minimumPairRemoval(int* nums, int numsSize) {
    int operations = 0;

    while (!isSorted(nums, numsSize)) {

        int smallestIndex = 0;
        int smallestSum = nums[0] + nums[1];

        for (int i = 1; i < numsSize - 1; i++) {
            int sum = nums[i] + nums[i + 1];
            if (sum < smallestSum) {
                smallestSum = sum;
                smallestIndex = i;
            }
        }

        nums[smallestIndex] = smallestSum;

        for (int i = smallestIndex + 1; i < numsSize - 1; i++) {
            nums[i] = nums[i + 1];
        }

        numsSize--;
        operations++;
    }

    return operations;
}