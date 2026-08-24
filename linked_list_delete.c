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

Node* deleteRange(Node *head, int mink, int maxk) {
    if (head == NULL) return NULL;
    Node *pre = NULL, *tail = head, *p;
    while (tail != NULL && tail->data < mink) {
        pre = tail;
        tail = tail->next;
    }
    p = tail;
    while (p != NULL && p->data <= maxk) {
        p = p->next;
    }
    if (pre == NULL) {
        head = p;
    } else {
        pre->next = p;
    }
    Node *temp;
    while (tail != p) {
        temp = tail;
        tail = tail->next;
        free(temp);
    }
    return head;
}

void printList(Node *head) {
    Node *p = head;
    while (p != NULL) {
        printf("%d", p->data);
        if (p->next != NULL) printf(" ");
        p = p->next;
    }
    printf("\n");
}

int main(void) {
    printf("please input the length and all the elements and the element to be deleted\n ");
    int n, mink, maxk;
    scanf("%d", &n);
    if(n == 0) {
        return 0;
    }
    Node *head = createList(n);
    scanf("%d %d", &mink, &maxk);
    head = deleteRange(head, mink, maxk);
    printList(head);
    return 0;
}
