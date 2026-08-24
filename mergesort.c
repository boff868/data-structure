#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 50

// 定义单向链表节点
typedef struct Node {
    int data;
    struct Node *next;
} Node;

// 创建新节点
Node* createNode(int value) {
    Node *newNode = (Node*)malloc(sizeof(Node));
    if (newNode == NULL) {
        printf("内存分配失败！\n");
        exit(1);
    }

    newNode->data = value;
    newNode->next = NULL;
    return newNode;
}

// 尾插法创建链表
Node* createList(int n) {
    Node *head = NULL;
    Node *tail = NULL;

    for (int i = 0; i < n; i++) {
        int value = rand() % 100;   // 生成 0~99 的随机整数
        Node *newNode = createNode(value);

        if (head == NULL) {
            head = newNode;
            tail = newNode;
        } else {
            tail->next = newNode;
            tail = newNode;
        }
    }

    return head;
}

// 输出链表
void printList(Node *head) {
    Node *p = head;

    while (p != NULL) {
        printf("%d ", p->data);
        p = p->next;
    }

    printf("\n");
}

// 使用快慢指针将链表分成两部分
Node* splitList(Node *head) {
    if (head == NULL || head->next == NULL) {
        return NULL;
    }

    Node *slow = head;
    Node *fast = head->next;

    while (fast != NULL && fast->next != NULL) {
        slow = slow->next;
        fast = fast->next->next;
    }

    Node *second = slow->next;
    slow->next = NULL;

    return second;
}

// 合并两个已经有序的链表
Node* mergeList(Node *left, Node *right) {
    Node dummy;
    Node *tail = &dummy;
    dummy.next = NULL;

    while (left != NULL && right != NULL) {
        if (left->data <= right->data) {
            tail->next = left;
            left = left->next;
        } else {
            tail->next = right;
            right = right->next;
        }

        tail = tail->next;
    }

    if (left != NULL) {
        tail->next = left;
    } else {
        tail->next = right;
    }

    return dummy.next;
}

// 归并排序
Node* mergeSort(Node *head) {
    if (head == NULL || head->next == NULL) {
        return head;
    }

    Node *second = splitList(head);

    Node *left = mergeSort(head);
    Node *right = mergeSort(second);

    return mergeList(left, right);
}

// 释放链表内存
void freeList(Node *head) {
    Node *p = head;

    while (p != NULL) {
        Node *temp = p;
        p = p->next;
        free(temp);
    }
}

int main(void) {
    srand((unsigned int)time(NULL));

    Node *head = createList(N);

    printf("排序前的链表：\n");
    printList(head);

    head = mergeSort(head);

    printf("\n排序后的链表：\n");
    printList(head);

    freeList(head);

    return 0;
}
