#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Node
{
    int x, y;
    int g, h, f;
    struct Node *parent;
} Node;

// 方向及对应字符
int dx[4] = {0, 1, 0, -1};
int dy[4] = {1, 0, -1, 0};
char dirChar[4] = {'R', 'D', 'L', 'U'};

int **visited;
char movePath[10000];
int moveLen = 0;
int foundKey = 0;
int keySteps = 0;
int width, height;

void dfs(char **maze, int x, int y, int steps)
{
    if (foundKey)
        return;
    if (maze[x][y] == '$')
    {
        foundKey = 1;
        keySteps = steps;
        return;
    }
    visited[x][y] = 1;
    for (int i = 0; i < 4; i++)
    {
        int nx = x + dx[i], ny = y + dy[i];
        if (nx < 0 || nx >= width || ny < 0 || ny >= height)
            continue;
        if (visited[nx][ny] || maze[nx][ny] == '1')
            continue;
        movePath[moveLen++] = '-';
        movePath[moveLen++] = '>';
        movePath[moveLen++] = dirChar[i];
        dfs(maze, nx, ny, steps + 1);
        if (foundKey)
            return;
        movePath[moveLen++] = '-';
        movePath[moveLen++] = '>';
        movePath[moveLen++] = dirChar[(i + 2) % 4];
    }
}

int manhattan(int x1, int y1, int x2, int y2)
{
    return abs(x1 - x2) + abs(y1 - y2);
}

int findBest(Node **openList, int openCount)
{
    int best = 0;
    for (int i = 1; i < openCount; i++)
    {
        if (openList[i]->f < openList[best]->f ||
            (openList[i]->f == openList[best]->f &&
             (openList[i]->x > openList[best]->x ||
              (openList[i]->x == openList[best]->x && openList[i]->y > openList[best]->y))))
        {
            best = i;
        }
    }
    return best;
}

int inList(Node **list, int count, int x, int y)
{
    for (int i = 0; i < count; i++)
        if (list[i]->x == x && list[i]->y == y)
            return i;
    return -1;
}

void findDoor(char **maze, int sx, int sy, int ex, int ey)
{
    Node *openList[10000], *closedList[10000];
    int openCount = 0, closedCount = 0;
    int expX[10000], expY[10000], expCount = 0;

    Node *start = malloc(sizeof(Node));
    start->x = sx;
    start->y = sy;
    start->g = 0;
    start->h = manhattan(sx, sy, ex, ey);
    start->f = start->g + start->h;
    start->parent = NULL;
    openList[openCount++] = start;

    Node *endNode = NULL;
    while (openCount > 0)
    {
        int idx = findBest(openList, openCount);
        Node *cur = openList[idx];
        // 记录扩展节点
        expX[expCount] = cur->x;
        expY[expCount] = cur->y;
        expCount++;
        // move cur to closed
        closedList[closedCount++] = cur;
        for (int i = idx; i < openCount - 1; i++)
            openList[i] = openList[i + 1];
        openCount--;
        if (cur->x == ex && cur->y == ey)
        {
            endNode = cur;
            break;
        }
        for (int i = 0; i < 4; i++)
        {
            int nx = cur->x + dx[i], ny = cur->y + dy[i];
            if (nx < 0 || nx >= width || ny < 0 || ny >= height)
                continue;
            if (maze[nx][ny] == '1')
                continue;
            if (inList(closedList, closedCount, nx, ny) >= 0)
                continue;
            int g2 = cur->g + 1;
            int h2 = manhattan(nx, ny, ex, ey);
            int f2 = g2 + h2;
            int oidx = inList(openList, openCount, nx, ny);
            if (oidx < 0)
            {
                Node *nnode = malloc(sizeof(Node));
                nnode->x = nx;
                nnode->y = ny;
                nnode->g = g2;
                nnode->h = h2;
                nnode->f = f2;
                nnode->parent = cur;
                openList[openCount++] = nnode;
            }
            else if (f2 < openList[oidx]->f)
            {
                openList[oidx]->g = g2;
                openList[oidx]->h = h2;
                openList[oidx]->f = f2;
                openList[oidx]->parent = cur;
            }
        }
    }
    // 输出扩展序列
    for (int i = 0; i < expCount; i++)
        printf("->(%d,%d)", expX[i], expY[i]);
    printf("\n");
    // 重建并输出路径
    Node *p = endNode;
    Node *path[10000];
    int pc = 0;
    while (p)
        path[pc++] = p, p = p->parent;
    for (int i = pc - 1; i >= 0; i--)
        printf("->(%d,%d)", path[i]->x, path[i]->y);
    printf("\n");
}

int main()
{
    scanf("%d %d", &width, &height);
    char **maze = malloc(width * sizeof(char *));
    for (int i = 0; i < width; i++)
    {
        maze[i] = malloc(height + 1);
        scanf("%s", maze[i]);
    }
    int sx, sy;
    for (int i = 0; i < width; i++)
        for (int j = 0; j < height; j++)
            if (maze[i][j] == '*')
                sx = i, sy = j;
    visited = malloc(width * sizeof(int *));
    for (int i = 0; i < width; i++)
        visited[i] = calloc(height, sizeof(int));
    dfs(maze, sx, sy, 0);
    movePath[moveLen] = '\0';
    printf("%s\n", movePath);
    printf("%d\n", keySteps);
    int kx, ky, ex, ey;
    for (int i = 0; i < width; i++)
        for (int j = 0; j < height; j++)
        {
            if (maze[i][j] == '$')
                kx = i, ky = j;
            if (maze[i][j] == '#')
                ex = i, ey = j;
        }
    findDoor(maze, kx, ky, ex, ey);
    return 0;
}
