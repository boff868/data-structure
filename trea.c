#include <stdio.h>
#include <stdlib.h>

typedef struct BiTNode {
    char data;
    struct BiTNode *lchild, *rchild;
} BiTNode, *BiTree;

void PrintTree(BiTree T, int level) {
    if (!T) return;
    PrintTree(T->rchild, level + 1);
    for (int i = 0; i < level; i++)
        printf("    ");
    printf("%c\n", T->data);
    PrintTree(T->lchild, level + 1);
}

BiTree CreateBiNode(char data) {
    BiTree node = (BiTree)malloc(sizeof(BiTNode));
    node->data = data;
    node->lchild = node->rchild = NULL;
    return node;
}

int main(void) {
    BiTree A = CreateBiNode('A');
    BiTree B = CreateBiNode('B');
    BiTree C = CreateBiNode('C');
    BiTree D = CreateBiNode('D');
    BiTree E = CreateBiNode('E');
    BiTree F = CreateBiNode('F');

    A->lchild = B;
    A->rchild = C;
    B->rchild = D;
    C->lchild = E;
    E->rchild = F;

    printf("二叉树树形打印结果：\n");
    PrintTree(A, 0);

    return 0;
}
