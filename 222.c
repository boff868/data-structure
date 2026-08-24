#include <stdio.h>
#include <stdlib.h>

typedef struct LNode {
    int data;               
    struct LNode *next;     
} LNode, *LinkList;

void ReverseLinkList(LinkList L) {
    if (L == NULL || L->next == NULL || L->next->next == NULL) {
        return;  
    }
    
    LNode *p = L->next;      
    LNode *q = p->next;     
    LNode *r;               
    
    p->next = NULL;         
    
    while (q != NULL) {
        r = q->next;         
        q->next = p;         
        p = q;               
        q = r;               
    }
    
    L->next = p;             
}

LinkList CreateList(int arr[], int n) {
    LinkList L = (LinkList)malloc(sizeof(LNode));
    L->next = NULL;
    LNode *tail = L;
    
    for (int i = 0; i < n; i++) {
        LNode *newNode = (LNode*)malloc(sizeof(LNode));
        newNode->data = arr[i];
        newNode->next = NULL;
        tail->next = newNode;
        tail = newNode;
    }
    return L;
}

void PrintList(LinkList L) {
    LNode *p = L->next;
    if (p == NULL) {
        printf("链表为空\n");
        return;
    }
    while (p != NULL) {
        printf("%d ", p->data);
        p = p->next;
    }
    printf("\n");
}

void DestroyList(LinkList L) {
    LNode *p = L;
    LNode *temp;
    while (p != NULL) {
        temp = p;
        p = p->next;
        free(temp);
    }
}

int main(void) {
    int arr1[] = {1, 2, 3, 4, 5};
    LinkList L1 = CreateList(arr1, 5);
    printf("原链表: ");
    PrintList(L1);
    ReverseLinkList(L1);
    printf("逆置后: ");
    PrintList(L1);
    DestroyList(L1);
    return 0;
}
