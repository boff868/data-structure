#include <stdio.h>

#define MAXSIZE 100

typedef struct {
    char data[MAXSIZE];
    int top;
} Stack;

void InitStack(Stack *s) {
    s->top = -1;
}

int StackEmpty(Stack *s) {
    return s->top == -1;
}

int Push(Stack *s, char x) {
    if (s->top == MAXSIZE - 1) {
        return 0;
    }
    s->data[++(s->top)] = x;
    return 1;
}

int Pop(Stack *s, char *x) {
    if (StackEmpty(s)) {
        return 0;
    }
    *x = s->data[(s->top)--];
    return 1;
}

void TrainArrange(char a[], int n) {
    Stack s;
    char x;
    int i;

    InitStack(&s);

    printf("调度操作序列如下：\n");

    for (i = 0; i < n; i++) {
        Push(&s, a[i]);
        printf("IN(%c)\n", a[i]);
        while (!StackEmpty(&s) && s.data[s.top] == 'H') {
            Pop(&s, &x);
            printf("OUT(%c)\n", x);
        }
    }

    while (!StackEmpty(&s)) {
        Pop(&s, &x);
        printf("OUT(%c)\n", x);
    }
}

int main(void) {
    int n, i;
    char a[MAXSIZE];

    printf("请输入车厢数量 n：");
    scanf("%d", &n);

    printf("请依次输入 %d 节车厢类型(H 或 S)：\n", n);
    for (i = 0; i < n; i++) {
        scanf(" %c", &a[i]);
    }

    TrainArrange(a, n);

    return 0;
}
