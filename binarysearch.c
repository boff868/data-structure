#include <stdio.h>


int searchInsert(int* nums, int numsSize, int target) {
    int left = 0;
    int right = numsSize - 1;

    while (left <= right) {

        int mid = left + (right - left) / 2;

        if (nums[mid] == target) {

            return mid;
        } else if (nums[mid] < target) {

            left = mid + 1;
        } else {

            right = mid - 1;
        }
    }


    return left;
}

int main(void) {

    int nums1[] = {1, 3, 5, 6};
    int size1 = sizeof(nums1) / sizeof(nums1[0]);
    int target1 = 5;
    printf("示例1结果:%d\n", searchInsert(nums1, size1, target1)); 

    int nums2[] = {1, 3, 5, 6};
    int size2 = sizeof(nums2) / sizeof(nums2[0]);
    int target2 = 2;
    printf("示例2结果:%d\n", searchInsert(nums2, size2, target2)); 

    int nums3[] = {1, 3, 5, 6};
    int size3 = sizeof(nums3) / sizeof(nums3[0]);
    int target3 = 7;
    printf("示例3结果:%d\n", searchInsert(nums3, size3, target3)); 

    return 0;
}
