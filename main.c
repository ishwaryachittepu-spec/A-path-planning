#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define N 10   // (use 70 in real case)

typedef struct {
    int x, y;
    int g, h, f;
    int parent_x, parent_y;
} Node;

int grid[N][N];  // 0 = free, 1 = obstacle

// Manhattan Distance
int heuristic(int x1, int y1, int x2, int y2) {
    return abs(x1 - x2) + abs(y1 - y2);
}

// Check valid cell
int isValid(int x, int y) {
    return (x >= 0 && x < N && y >= 0 && y < N && grid[x][y] == 0);
}

// A* Algorithm
void aStar(int sx, int sy, int gx, int gy) {
    Node open[1000];
    int openSize = 0;

    int closed[N][N] = {0};

    open[openSize++] = (Node){sx, sy, 0, 0, 0, -1, -1};

    while (openSize > 0) {
        // Find node with lowest f
        int best = 0;
        for (int i = 1; i < openSize; i++) {
            if (open[i].f < open[best].f)
                best = i;
        }

        Node current = open[best];

        // Remove from open list
        open[best] = open[--openSize];

        // Goal check
        if (current.x == gx && current.y == gy) {
            printf("Goal Reached!\n");
            return;
        }

        closed[current.x][current.y] = 1;

        int dx[] = {-1, 1, 0, 0};
        int dy[] = {0, 0, -1, 1};

        for (int i = 0; i < 4; i++) {
            int nx = current.x + dx[i];
            int ny = current.y + dy[i];

            if (isValid(nx, ny) && !closed[nx][ny]) {
                Node neighbor;
                neighbor.x = nx;
                neighbor.y = ny;
                neighbor.g = current.g + 1;
                neighbor.h = heuristic(nx, ny, gx, gy);
                neighbor.f = neighbor.g + neighbor.h;
                neighbor.parent_x = current.x;
                neighbor.parent_y = current.y;

                open[openSize++] = neighbor;
            }
        }
    }

    printf("No Path Found\n");
}

int main() {
    // Example grid (0 = free, 1 = obstacle)
    int sample[N][N] = {
        {0,0,0,0,1,0,0,0,0,0},
        {0,1,1,0,1,0,1,1,1,0},
        {0,0,0,0,0,0,0,0,1,0},
        {1,1,1,1,1,1,0,0,1,0},
        {0,0,0,0,0,0,0,1,0,0},
        {0,1,1,1,1,1,0,1,0,0},
        {0,0,0,0,0,0,0,1,0,0},
        {0,1,1,1,1,1,0,1,0,0},
        {0,0,0,0,0,0,0,0,0,0},
        {0,1,1,1,1,1,1,1,1,0}
    };

    // Copy grid
    for(int i=0;i<N;i++)
        for(int j=0;j<N;j++)
            grid[i][j] = sample[i][j];

    aStar(0, 0, 9, 9);

    return 0;
}
