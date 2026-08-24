#include <stdio.h>

#define ROW 6
#define COL 6
#define MAXSIZE 100

typedef struct {
    int x;
    int y;
} Point;

int image[ROW][COL] = {
    {1, 1, 1, 1, 1, 1},
    {1, 0, 0, 1, 0, 1},
    {1, 0, 0, 0, 0, 1},
    {1, 1, 1, 0, 0, 1},
    {1, 0, 1, 1, 1, 1},
    {1, 1, 1, 1, 1, 1}
};

void printImage(void) {
    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            printf("%d ", image[i][j]);
        }
        printf("\n");
    }
}

void floodFill(int startX, int startY, int newColor) {
    Point queue[MAXSIZE];
    int front = 0, rear = 0;

    int oldColor = image[startX][startY];

    if (oldColor == newColor) return;

    int dx[4] = {-1, 1, 0, 0};
    int dy[4] = {0, 0, -1, 1};

    image[startX][startY] = newColor;
    queue[rear].x = startX;
    queue[rear].y = startY;
    rear++;

    while (front < rear) {
        Point cur = queue[front];
        front++;

        for (int i = 0; i < 4; i++) {
            int nx = cur.x + dx[i];
            int ny = cur.y + dy[i];

            if (nx >= 0 && nx < ROW && ny >= 0 && ny < COL && image[nx][ny] == oldColor) {
                image[nx][ny] = newColor;
                queue[rear].x = nx;
                queue[rear].y = ny;
                rear++;
            }
        }
    }
}

int main(void) {
    int startX = 2, startY = 2;
    int newColor = 2;

    printf("填充前图像：\n");
    printImage();

    floodFill(startX, startY, newColor);

    printf("\n填充后图像：\n");
    printImage();

    return 0;
}
