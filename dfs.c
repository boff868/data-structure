#include <stdio.h>
#include <stdlib.h>

#define MAXN 20010  

typedef struct EdgeNode {
    int to;
    struct EdgeNode *next;
} EdgeNode;

typedef struct {
    EdgeNode *head;
} AdjList;

AdjList adj[MAXN];
int maxDistNode, maxDist;

void addEdge(int u, int v) {
    EdgeNode *e = (EdgeNode*)malloc(sizeof(EdgeNode));
    e->to = v;
    e->next = adj[u].head;
    adj[u].head = e;

    e = (EdgeNode*)malloc(sizeof(EdgeNode));
    e->to = u;
    e->next = adj[v].head;
    adj[v].head = e;
}

void dfs(int u, int parent, int dist) {
    if (dist > maxDist) {
        maxDist = dist;
        maxDistNode = u;
    }
    for (EdgeNode *p = adj[u].head; p; p = p->next) {
        int v = p->to;
        if (v != parent) {
            dfs(v, u, dist + 1);
        }
    }
}

void freeAdj(int size) {
    for (int i = 1; i <= size; i++) {
        EdgeNode *p = adj[i].head;
        while (p) {
            EdgeNode *tmp = p;
            p = p->next;
            free(tmp);
        }
        adj[i].head = NULL;
    }
}

int main(void) {
    int n, m;
    scanf("%d %d", &n, &m);

    int i;
    for (i = 2; i <= n; i++) {
        int parent;
        scanf("%d", &parent);
        addEdge(i, parent);
    }

    for (i = 1; i <= m; i++) {
        int sw;
        scanf("%d", &sw);
        addEdge(n + i, sw);
    }

    maxDist = -1;
    dfs(1, -1, 0);
    int A = maxDistNode;

    maxDist = -1;
    dfs(A, -1, 0);
    printf("%d\n", maxDist);

    freeAdj(n + m);
    return 0;
}
