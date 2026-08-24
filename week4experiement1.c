#include <stdio.h>

#define N 5
#define MAXSIZE 100

typedef struct {
    int x;
    int y;
    int pre;   
} Node;

int maze[N][N] = {
    {0, 1, 0, 0, 0},
    {0, 1, 0, 1, 0},
    {0, 0, 0, 0, 0},
    {0, 1, 1, 1, 0},
    {0, 0, 0, 1, 0}
};

Node queue[MAXSIZE];

void printPath(int index) {
    if (index == -1) return;
    printPath(queue[index].pre);
    printf("(%d,%d) ", queue[index].x, queue[index].y);
}

int main(void) {
    int front = 0, rear = 0;
    int found = 0;
    int endIndex = -1;

    int dx[4] = {-1, 1, 0, 0};
    int dy[4] = {0, 0, -1, 1};

    if (maze[0][0] == 1) {
        printf("起点不可达！\n");
        return 0;
    }

    queue[rear].x = 0;
    queue[rear].y = 0;
    queue[rear].pre = -1;
    maze[0][0] = 2;  
    rear++;

    while (front < rear) {
        Node cur = queue[front];

        if (cur.x == N - 1 && cur.y == N - 1) {
            found = 1;
            endIndex = front;
            break;
        }

        for (int i = 0; i < 4; i++) {
            int nx = cur.x + dx[i];
            int ny = cur.y + dy[i];

            if (nx >= 0 && nx < N && ny >= 0 && ny < N && maze[nx][ny] == 0) {
                maze[nx][ny] = 2;  
                queue[rear].x = nx;
                queue[rear].y = ny;
                queue[rear].pre = front;
                rear++;
            }
        }

        front++;
    }

    if (found) {
        printf("找到最短路径：\n");
        printPath(endIndex);
        printf("\n");
    } else {
        printf("没有找到通路！\n");
    }

    return 0;
}
