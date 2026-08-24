#include <stdio.h>
#include <stdlib.h>

#define MAXSIZE 100

typedef struct {
    int data[MAXSIZE];
    int top[2];   
} DblStack;

void initstack(DblStack *tws) {
    tws->top[0] = -1;       
    tws->top[1] = MAXSIZE;  
}

int push(DblStack *tws, int i, int x) {
    if (tws->top[0] + 1 == tws->top[1]) {
        return 0;   
    }

    if (i == 0) {
        tws->data[++(tws->top[0])] = x;
    } else if (i == 1) {
        tws->data[--(tws->top[1])] = x;
    } else {
        return 0;   
    }

    return 1;
}

int pop(DblStack *tws, int i, int *x) {
    if (i == 0) {
        if (tws->top[0] == -1) {
            return 0;  
        }
        *x = tws->data[(tws->top[0])--];
    } else if (i == 1) {
        if (tws->top[1] == MAXSIZE) {
            return 0;   
        }
        *x = tws->data[(tws->top[1])++];
    } else {
        return 0;  
    }

    return 1;
}

int main(void) {
    DblStack s;
    int x;

    initstack(&s);

    push(&s, 0, 10);
    push(&s, 0, 20);
    push(&s, 1, 100);
    push(&s, 1, 200);

    if (pop(&s, 0, &x))
        printf("从左栈弹出: %d\n", x);

    if (pop(&s, 1, &x))
        printf("从右栈弹出: %d\n", x);

    return 0;
}
