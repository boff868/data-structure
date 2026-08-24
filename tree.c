#include <stdio.h>
#include <stdlib.h>

#define MAXN 15

typedef struct TreeNode {
    int data;
    struct TreeNode *left;
    struct TreeNode *right;
} TreeNode;

typedef struct QueueNode {
    TreeNode *treeNode;
    struct QueueNode *next;
} QueueNode;

typedef struct Queue {
    QueueNode *front;
    QueueNode *rear;
} Queue;

Queue* createQueue(void) {
    Queue *q = (Queue*)malloc(sizeof(Queue));
    q->front = q->rear = NULL;
    return q;
}

void enqueue(Queue *q, TreeNode *t) {
    QueueNode *newNode = (QueueNode*)malloc(sizeof(QueueNode));
    newNode->treeNode = t;
    newNode->next = NULL;
    if (q->rear == NULL) {
        q->front = q->rear = newNode;
    } else {
        q->rear->next = newNode;
        q->rear = newNode;
    }
}

TreeNode* dequeue(Queue *q) {
    if (q->front == NULL) return NULL;
    QueueNode *temp = q->front;
    TreeNode *t = temp->treeNode;
    q->front = q->front->next;
    if (q->front == NULL) {
        q->rear = NULL;
    }
    free(temp);
    return t;
}

int isQueueEmpty(Queue *q) {
    return q->front == NULL;
}

TreeNode* createTreeNode(int data) {
    TreeNode *node = (TreeNode*)malloc(sizeof(TreeNode));
    node->data = data;
    node->left = node->right = NULL;
    return node;
}

int charToIndex(char *s) {
    if (s[0] == '-') return -1;
    return atoi(s);
}

int main(void) {
    int n;
    scanf("%d", &n);

    int leftChild[MAXN], rightChild[MAXN];
    int isChild[MAXN] = {0}; 

    for (int i = 0; i < n; i++) {
        char l[5], r[5];
        scanf("%s %s", l, r);
        leftChild[i] = charToIndex(l);
        rightChild[i] = charToIndex(r);
        if (leftChild[i] != -1) {
            isChild[leftChild[i]] = 1;
        }
        if (rightChild[i] != -1) {
            isChild[rightChild[i]] = 1;
        }
    }

    int rootIndex = -1;
    for (int i = 0; i < n; i++) {
        if (!isChild[i]) {
            rootIndex = i;
            break;
        }
    }

    TreeNode *nodes[MAXN];
    for (int i = 0; i < n; i++) {
        nodes[i] = createTreeNode(i);
    }
    for (int i = 0; i < n; i++) {
        if (leftChild[i] != -1) {
            nodes[i]->left = nodes[leftChild[i]];
        }
        if (rightChild[i] != -1) {
            nodes[i]->right = nodes[rightChild[i]];
        }
    }

    Queue *q = createQueue();
    enqueue(q, nodes[rootIndex]);

    int leaves[MAXN], cnt = 0;

    while (!isQueueEmpty(q)) {
        TreeNode *cur = dequeue(q);
        if (cur->left == NULL && cur->right == NULL) {
            leaves[cnt++] = cur->data;
        }
        if (cur->left != NULL) {
            enqueue(q, cur->left);
        }
        if (cur->right != NULL) {
            enqueue(q, cur->right);
        }
    }

    for (int i = 0; i < cnt; i++) {
        if (i > 0) printf(" ");
        printf("%d", leaves[i]);
    }
    printf("\n");

    while (!isQueueEmpty(q)) dequeue(q);
    free(q);
    for (int i = 0; i < n; i++) {
        free(nodes[i]);
    }

    return 0;
}
