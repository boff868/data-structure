#include <stdio.h>

int Sum(int L[], int n)
{
    if (n == 0)
        return 0;

    return Sum(L, n - 1) + L[n - 1];
}

int main(void)
{
    int L[] = {3, 8, 2, 10, 5};
    int n = sizeof(L) / sizeof(L[0]);

    printf("表中 n 个整数之和是：%d\n", Sum(L, n));

    return 0;
}
