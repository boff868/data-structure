//time complexity: O(n) 
#include <stdio.h>
#include <stdlib.h>

typedef struct LNode {
    int data;             
    struct LNode *next;     
} LNode, *LinkList;

void DeleteRange(LinkList L, int mink, int maxk) {
    if (L == NULL || L->next == NULL) {
        return;  
    }
    
    LNode *p = L;           
    LNode *q = L->next;     
    
    while (q != NULL && q->data <= mink) {
        p = q;
        q = q->next;
    }
    
    if (q == NULL || q->data >= maxk) {
        return;
    }
    
    LNode *start = q;
    
    while (q != NULL && q->data < maxk) {
        q = q->next;
    }
    
    p->next = q;
    
    LNode *temp;
    while (start != q) {
        temp = start;
        start = start->next;
        free(temp);
    }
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
    int arr1[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    LinkList L1 = CreateList(arr1, 10);
    printf("原链表: ");
    PrintList(L1);
    DeleteRange(L1, 3, 7);
    printf("删除(3,7)后: ");
    PrintList(L1);
    DestroyList(L1);
    return 0;
}
