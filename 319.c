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

bool isLeftBracket(char c) {
    return c == '(' || c == '[' || c == '{';
}

bool isRightBracket(char c) {
    return c == ')' || c == ']' || c == '}';
}

char matchBracket(char right) {
    switch (right) {
        case ')': return '(';
        case ']': return '[';
        case '}': return '{';
        default: return '\0';
    }
}

bool checkBrackets(char *expr) {
    Stack s;
    initStack(&s);
    
    for (int i = 0; expr[i] != '\0'; i++) {
        char ch = expr[i];
        
        if (isLeftBracket(ch)) {
            push(&s, ch);
        } else if (isRightBracket(ch)) {
            if (isEmpty(&s)) {
                return false;
            }
            char top = pop(&s);
            if (top != matchBracket(ch)) {
                return false;
            }
        }
    }
    
    return isEmpty(&s);
}

int main(void) {
    char expr[MAXSIZE];
    
    printf("请输入表达式：");
    fgets(expr, MAXSIZE, stdin);
    
    int i = 0;
    while (expr[i] != '\n' && expr[i] != '\0') {
        i++;
    }
    expr[i] = '\0';
    
    if (checkBrackets(expr)) {
        printf("括号配对正确\n");
    } else {
        printf("括号配对错误\n");
    }
    
    return 0;
}
