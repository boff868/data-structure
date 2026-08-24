#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

typedef struct LNode {
    char data;              
    struct LNode *next;     
} LNode, *LinkList;


void SplitToCircular(LinkList L, LinkList *Letter, LinkList *Digit, LinkList *Other) {
    if (L == NULL || L->next == NULL) {
        *Letter = *Digit = *Other = NULL;
        return;
    }
    

    *Letter = (LinkList)malloc(sizeof(LNode));
    *Digit = (LinkList)malloc(sizeof(LNode));
    *Other = (LinkList)malloc(sizeof(LNode));
    
    
    (*Letter)->next = *Letter;
    (*Digit)->next = *Digit;
    (*Other)->next = *Other;
    
    LNode *tailLetter = *Letter;
    LNode *tailDigit = *Digit;
    LNode *tailOther = *Other;
    
    LNode *p = L->next;
    LNode *temp;
    
    while (p != NULL) {
        temp = p->next;     
        if (isalpha(p->data)) {
            p->next = tailLetter->next;  
            tailLetter->next = p;         
            tailLetter = p;               
        } 
        else if (isdigit(p->data)) {
            
            p->next = tailDigit->next;
            tailDigit->next = p;
            tailDigit = p;
        } 
        else {

            p->next = tailOther->next;
            tailOther->next = p;
            tailOther = p;
        }
        
        p = temp;
    }
    
    
    free(L);
}

LinkList CreateListFromString(char *str) {
    LinkList L = (LinkList)malloc(sizeof(LNode));
    L->next = NULL;
    LNode *tail = L;
    
    for (int i = 0; str[i] != '\0'; i++) {
        LNode *newNode = (LNode*)malloc(sizeof(LNode));
        newNode->data = str[i];
        newNode->next = NULL;
        tail->next = newNode;
        tail = newNode;
    }
    return L;
}


void PrintCircularList(LinkList L, char *name) {
    if (L == NULL || L->next == L) {
        printf("%s: 空\n", name);
        return;
    }
    
    printf("%s: ", name);
    LNode *p = L->next;
    while (p != L) {
        printf("%c ", p->data);
        p = p->next;
    }
    printf("(循环)\n");
}

void DestroyCircularList(LinkList L) {
    if (L == NULL) return;
    
    LNode *p = L->next;
    LNode *temp;
    
    while (p != L) {
        temp = p;
        p = p->next;
        free(temp);
    }
    
    free(L);
}

int main(void) {
    
    char str1[] = "a1b2c3d4e5f6";
    LinkList L1 = CreateListFromString(str1);
    
    printf("原链表: ");
    LNode *p = L1->next;
    while (p != NULL) {
        printf("%c ", p->data);
        p = p->next;
    }
    printf("\n");
    
    LinkList Letter, Digit, Other;
    SplitToCircular(L1, &Letter, &Digit, &Other);
    
    printf("\n分割后的三个循环链表:\n");
    PrintCircularList(Letter, "字母链表");
    PrintCircularList(Digit, "数字链表");
    PrintCircularList(Other, "其他字符链表");
    
    DestroyCircularList(Letter);
    DestroyCircularList(Digit);
    DestroyCircularList(Other);
    return 0;
}
