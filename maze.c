#include <stdio.h>
#include <stdlib.h>

#define N 10

int maze[N][N] = {
    {1,1,1,1,1,1,1,1,1,1},
    {0,0,0,1,0,0,0,1,0,1},
    {1,1,0,1,0,0,0,1,0,1},
    {1,0,0,0,0,1,1,0,0,1},
    {1,0,1,1,1,0,0,0,0,1},
    {1,0,0,0,1,0,0,0,0,0},
    {1,0,1,0,0,0,1,0,0,1},
    {1,0,1,1,1,0,1,1,0,1},
    {1,1,0,0,0,0,0,0,0,1},
    {1,1,1,1,1,1,1,1,1,1}
};

int path[N][N];
int dx[4] = {0, -1, 0, 1}; 
int dy[4] = {1, 0, -1, 0};
int pathCount = 0;

void printMaze(int mark[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf("%d ", mark[i][j]);
        }
        printf("\n");
    }
}

void dfs(int x, int y, int endx, int endy) {
    if (x == endx && y == endy) {
        pathCount++;
        printf("路径 %d 找到：\n", pathCount);
        printMaze(path);
        printf("---\n");
        return;
    }

    for (int k = 0; k < 4; k++) {
        int nx = x + dx[k];
        int ny = y + dy[k];

        if (nx < 0 || nx >= N || ny < 0 || ny >= N) continue;
        if (maze[nx][ny] == 1) continue;
        if (path[nx][ny] != 0) continue; 

        path[nx][ny] = 2;
        dfs(nx, ny, endx, endy);
        path[nx][ny] = 0;
    }
}

int main(void) {
    int sx = 1, sy = 0;
    int ex = 5, ey = 9;

    if (maze[sx][sy] == 1 || maze[ex][ey] == 1) {
        printf("起点或终点被墙阻塞，无法求解。\n");
        return 1;
    }

    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            path[i][j] = maze[i][j] == 1 ? 1 : 0;
        }
    }

    path[sx][sy] = 2;

    printf("迷宫求解：从(%d,%d)到(%d,%d)\n", sx, sy, ex, ey);
    dfs(sx, sy, ex, ey);

    if (pathCount == 0) {
        printf("未找到路径。\n");
    } else {
        printf("共找到 %d 条路径。\n", pathCount);
    }

    return 0;
}
