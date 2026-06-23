#include <stdio.h>
#include <string.h>

#define MAX_SPELLS 101
#define MAX_LEN 20

int magicSpellSearch(char spells[][MAX_LEN + 1], int n, char target[])
{
    int left = 0;
    int right = n - 1;

    while (left <= right) {
        int mid = left + (right - left) / 2;
        int cmp = strcmp(spells[mid], target);

        if (cmp == 0) {
            return mid;
        } else if (cmp < 0) {
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }

    return -1;
}

int insertMagicSpell(char spells[][MAX_LEN + 1], int *n, char target[])
{
    int pos = 0;

    if (*n >= MAX_SPELLS) {
        return *n;
    }

    while (pos < *n && strcmp(spells[pos], target) < 0) {
        pos++;
    }

    if (pos < *n && strcmp(spells[pos], target) == 0) {
        return *n;
    }

    for (int i = *n; i > pos; i--) {
        strcpy(spells[i], spells[i - 1]);
    }

    strcpy(spells[pos], target);
    (*n)++;
    return *n;
}

void printSpells(char spells[][MAX_LEN + 1], int n)
{
    printf("[");
    for (int i = 0; i < n; i++) {
        printf("\"%s\"", spells[i]);
        if (i != n - 1) {
            printf(", ");
        }
    }
    printf("]");
}

int main(void)
{
    int n;
    char spells[MAX_SPELLS][MAX_LEN + 1];
    char target[MAX_LEN + 1];

    if (scanf("%d", &n) != 1) {
        return 0;
    }

    if (n < 0) {
        n = 0;
    }
    if (n > MAX_SPELLS - 1) {
        n = MAX_SPELLS - 1;
    }

    for (int i = 0; i < n; i++) {
        scanf("%20s", spells[i]);
    }

    if (scanf("%20s", target) != 1) {
        return 0;
    }

    int index = magicSpellSearch(spells, n, target);
    int newLength = insertMagicSpell(spells, &n, target);

    printf("查找返回的索引: %d\n", index);
    printf("插入后的咒语列表: ");
    printSpells(spells, n);
    printf(", 新长度为 %d。\n", newLength);

    return 0;
}
