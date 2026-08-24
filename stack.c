#include <stdio.h>
#include <stdlib.h>

#define N 5

int maze[N][N] = {
    {0,1,1,1,1},
    {0,0,0,1,1},
    {1,1,0,1,1},
    {1,0,0,0,1},
    {1,1,1,0,9}
};

int visited[N][N] = {0};
int pathX[N * N];
int pathY[N * N];
int pathLen = 0;
int targetX = -1, targetY = -1;

int dx[4] = {0, 1, 0, -1}; 
int dy[4] = {1, 0, -1, 0};

void printPath(void) {
    printf("输出路径为: ");
    for (int i = 0; i < pathLen; i++) {
        printf("(%d,%d)", pathX[i], pathY[i]);
        if (i < pathLen - 1) printf(" -> ");
    }
    printf("\n");
}

int dfs(int x, int y) {
    if (x < 0 || x >= N || y < 0 || y >= N) return 0;
    if (visited[x][y]) return 0;
    if (maze[x][y] == 1) return 0;

    pathX[pathLen] = x;
    pathY[pathLen] = y;
    pathLen++;
    visited[x][y] = 1;

    if (maze[x][y] == 9) {
        printPath();
        return 1; 
    }

    for (int k = 0; k < 4; k++) {
        int nx = x + dx[k];
        int ny = y + dy[k];
        if (dfs(nx, ny)) {
            return 1; 
        }
    }

   
    pathLen--;
    visited[x][y] = 0;
    return 0;
}

int main(void) {
    if (maze[0][0] == 1) {
        printf("起点被障碍物挡住，无解。\n");
        return 0;
    }

    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (maze[i][j] == 9) {
                targetX = i;
                targetY = j;
            }
        }
    }
    if (targetX == -1) {
        printf("未找到终点9。\n");
        return 0;
    }

    printf("迷宫搜索开始: 从(0,0) 到 (%d,%d) 9。\n", targetX, targetY);
    if (!dfs(0, 0)) {
        printf("没有路径到达终点。\n");
        return 0;
    }
    return 0;
}
