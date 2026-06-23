#include <stdio.h>

#define MAX_N 100

typedef long long ll;

typedef struct {
    ll x;
    ll y;
    ll w;
    ll h;
} Oasis;

ll leftArea(Oasis a[], int n, ll lineX)
{
    ll area = 0;

    for (int i = 0; i < n; i++) {
        ll coveredWidth;

        if (lineX <= a[i].x) {
            coveredWidth = 0;
        } else if (lineX >= a[i].x + a[i].w) {
            coveredWidth = a[i].w;
        } else {
            coveredWidth = lineX - a[i].x;
        }

        area += coveredWidth * a[i].h;
    }

    return area;
}

int main(void)
{
    int n;
    Oasis a[MAX_N];
    ll totalArea = 0;
    ll minX = 0;
    ll maxX = 0;

    if (scanf("%d", &n) != 1) {
        return 0;
    }

    if (n <= 0) {
        printf("0\n");
        return 0;
    }
    if (n > MAX_N) {
        n = MAX_N;
    }

    for (int i = 0; i < n; i++) {
        scanf("%lld %lld %lld %lld", &a[i].x, &a[i].y, &a[i].w, &a[i].h);

        totalArea += a[i].w * a[i].h;
        if (i == 0 || a[i].x < minX) {
            minX = a[i].x;
        }
        if (i == 0 || a[i].x + a[i].w > maxX) {
            maxX = a[i].x + a[i].w;
        }
    }

    ll need = (totalArea + 1) / 2;
    ll left = minX;
    ll right = maxX;

    while (left < right) {
        ll mid = left + (right - left) / 2;

        if (leftArea(a, n, mid) >= need) {
            right = mid;
        } else {
            left = mid + 1;
        }
    }

    printf("%lld\n", left);
    return 0;
}
