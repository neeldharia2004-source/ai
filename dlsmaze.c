#include<stdio.h>

int visited[10][10];
int dir[4][2] = {{1,0},{-1,0},{0,1},{0,-1}};
int limit;
void dfs(int maze[10][10], int n, int m, int x, int y,int depth){

    if(depth>limit){
        return;
    }
    if(x < 0 || x >= n || y < 0 || y >= m || maze[x][y] == 0 || visited[x][y]){
        return;
    }

    printf("(%d,%d) ", x, y);
    visited[x][y] = 1;

    for(int i = 0; i < 4; i++){
        int nx = x + dir[i][0];
        int ny = y + dir[i][1];

        dfs(maze, n, m, nx, ny,depth+1);
    }
}

int main(){
    int sx, sy, n, m;
    int maze[10][10];

    printf("Enter rows and cols:\n");
    scanf("%d %d", &n, &m);

    printf("Enter maze (1 = path, 0 = blocked):\n");
    for(int i = 0; i < n; i++){
        for(int j = 0; j < m; j++){
            scanf("%d", &maze[i][j]);
            visited[i][j] = 0;
        }
    }

    printf("Enter starting coordinates:\n");
    scanf("%d %d", &sx, &sy);

    dfs(maze, n, m, sx, sy,0);
}