#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define N 20
#define MIN_LEN 5
#define MAX_LEN 14

char *generateRandomString(void) {
    int len = MIN_LEN + rand() % (MAX_LEN - MIN_LEN + 1);

    char *str = (char *)malloc((len + 1) * sizeof(char));
    if (str == NULL) {
        printf("内存分配失败！\n");
        exit(1);
    }

    for (int i = 0; i < len; i++) {
        str[i] = 'a' + rand() % 26;
    }

    str[len] = '\0';
    return str;
}

void swap(char **a, char **b) {
    char *temp = *a;
    *a = *b;
    *b = temp;
}

int partition(char *arr[], int low, int high) {
    char *pivot = arr[high];   

    printf("本次分区选择的基准值：%s\n", pivot);

    int i = low - 1;

    for (int j = low; j < high; j++) {
        if (strcmp(arr[j], pivot) <= 0) {
            i++;
            swap(&arr[i], &arr[j]);
        }
    }

    swap(&arr[i + 1], &arr[high]);

    return i + 1;
}

void quickSort(char *arr[], int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);

        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}

void printArray(char *arr[], int n) {
    for (int i = 0; i < n; i++) {
        printf("%s\n", arr[i]);
    }
}

int main(void) {
    char *arr[N];

    srand((unsigned int)time(NULL));

    for (int i = 0; i < N; i++) {
        arr[i] = generateRandomString();
    }

    printf("排序前的字符串数组：\n");
    printArray(arr, N);

    printf("\n快速排序过程：\n");
    quickSort(arr, 0, N - 1);

    printf("\n排序后的字符串数组：\n");
    printArray(arr, N);

    for (int i = 0; i < N; i++) {
        free(arr[i]);
    }

    return 0;
}
