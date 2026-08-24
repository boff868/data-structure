#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAXSIZE 100

typedef struct {
    char data[MAXSIZE];
    int top;
} Stack;

void initStack(Stack *s) {
    s->top = -1;
}

bool isEmpty(Stack *s) {
    return s->top == -1;
}

bool isFull(Stack *s) {
    return s->top == MAXSIZE - 1;
}

void push(Stack *s, char c) {
    if (isFull(s)) {
        printf("栈满！\n");
        exit(1);
    }
    s->data[++(s->top)] = c;
}

char pop(Stack *s) {
    if (isEmpty(s)) {
        printf("栈空！\n");
        exit(1);
    }
    return s->data[(s->top)--];
}

char getTop(Stack *s) {
    if (isEmpty(s)) {
        return '\0';
    }
    return s->data[s->top];
}

bool recognizePattern(void) {
    Stack s;
    initStack(&s);
    char ch;
    bool isSequence1 = true;
    
    printf("请输入字符序列（以@结束）：");
    
    while ((ch = getchar()) != '@') {
        if (ch == '&') {
            if (isSequence1 == false) {
                return false;
            }
            isSequence1 = false;
            continue;
        }
        
        if (isSequence1) {
            push(&s, ch);
        } else {
            if (isEmpty(&s)) {
                return false;
            }
            char topChar = pop(&s);
            if (topChar != ch) {
                return false;
            }
        }
    }
    
    if (!isSequence1 && isEmpty(&s)) {
        return true;
    }
    
    return false;
}

int main(void) {
    if (recognizePattern()) {
        printf("符合模式\n");
    } else {
        printf("不符合模式\n");
    }
    return 0;
}
