#include <stdio.h>

#define MAX_N 105
#define MAX_D 15

int main(void) {
    int n, d;
    scanf("%d%d", &n, &d);

    int Q[MAX_N][MAX_D], K[MAX_N][MAX_D], V[MAX_N][MAX_D];
    int W[MAX_N];


    for (int i = 0; i < n; i++) {
        for (int j = 0; j < d; j++) {
            scanf("%d", &Q[i][j]);
        }
    }

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < d; j++) {
            scanf("%d", &K[i][j]);
        }
    }

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < d; j++) {
            scanf("%d", &V[i][j]);
        }
    }

    for (int i = 0; i < n; i++) {
        scanf("%d", &W[i]);
    }


    long long temp[MAX_N][MAX_N] = {0};
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            long long sum = 0;
            for (int k = 0; k < d; k++) {
                sum += (long long)Q[i][k] * K[j][k];
            }
            temp[i][j] = sum;
        }
    }


    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            temp[i][j] *= W[i];
        }
    }


    long long ans[MAX_N][MAX_D] = {0};
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < d; j++) {
            long long sum = 0;
            for (int k = 0; k < n; k++) {
                sum += temp[i][k] * V[k][j];
            }
            ans[i][j] = sum;
        }
    }


    for (int i = 0; i < n; i++) {
        for (int j = 0; j < d; j++) {
            printf("%lld", ans[i][j]);
            if (j != d - 1) printf(" ");
        }
        printf("\n");
    }

    return 0;
}
