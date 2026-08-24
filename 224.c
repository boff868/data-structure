#include <stdio.h>
#include <stdlib.h>

typedef struct LNode {
    int data;               
    struct LNode *next;     
} LNode, *LinkList;

LinkList MergeToDesc(LinkList A, LinkList B) {
    if (A == NULL || B == NULL) {
        return NULL;
    }
    
    
    LinkList C = A;
    
    LNode *pa = A->next;
    LNode *pb = B->next;
    
    C->next = NULL;
    
    LNode *temp; 
    
    while (pa != NULL && pb != NULL) {
        if (pa->data <= pb->data) {
            temp = pa->next;      
            pa->next = C->next;  
            C->next = pa;
            pa = temp;            
        } else {
            temp = pb->next;     
            pb->next = C->next;   
            C->next = pb;
            pb = temp;            
        }
    }
  
    while (pa != NULL) {
        temp = pa->next;
        pa->next = C->next;
        C->next = pa;
        pa = temp;
    }
    
    while (pb != NULL) {
        temp = pb->next;
        pb->next = C->next;
        C->next = pb;
        pb = temp;
    }
    
  
    free(B);
    
    return C;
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
    if (L == NULL) {
        printf("链表为空\n");
        return;
    }
    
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
    if (L == NULL) return;
    
    LNode *p = L;
    LNode *temp;
    while (p != NULL) {
        temp = p;
        p = p->next;
        free(temp);
    }
}


int main(void) {
    int arrA[] = {1, 3, 5, 7, 9};
    int arrB[] = {2, 4, 6, 8, 10};
    
    LinkList A = CreateList(arrA, 5);
    LinkList B = CreateList(arrB, 5);
    
    printf("链表A(递增): ");
    PrintList(A);
    printf("链表B(递增): ");
    PrintList(B);
    
    LinkList C = MergeToDesc(A, B);
    printf("合并后C(递减): ");
    PrintList(C);
    
    DestroyList(C);
    
    return 0;
}
