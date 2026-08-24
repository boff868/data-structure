#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    struct Node *next;
} Node;

Node* createList(int n) {
    if (n == 0) return NULL;
    Node *head, *p, *tail;
    head = (Node*)malloc(sizeof(Node));
    scanf("%d", &head->data);
    head->next = NULL;
    tail = head;
    for (int i = 1; i < n; i++) {
        p = (Node*)malloc(sizeof(Node));
        scanf("%d", &p->data);
        p->next = NULL;
        tail->next = p;
        tail = p;
    }
    return head;
}

int findMax(Node *head) {
    if (head == NULL) return 0;
    Node *pmax = head;
    Node *p = head->next;
    while (p != NULL) {
        if (p->data > pmax->data) {
            pmax = p;
        }
        p = p->next;
    }
    return pmax->data;
}

int main(void) {
    printf("please input the length and all the elements\n ");
    int n;
    scanf("%d", &n);
    if(n==0){
        return 0;
    }
    Node *head = createList(n);
    printf("the max is %d\n", findMax(head));
    return 0;
}
