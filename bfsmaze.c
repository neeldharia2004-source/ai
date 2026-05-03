#include<stdio.h>

#define max 100

int queue[max][2], front=0,rear=0;
int visited[10][10];

int dir[4][2]={{-1,0},{1,0},{0,1},{0,-1}};

void bfs(int maze[10][10],int n, int m,int sx, int sy){
 queue[rear][0]=sx;
 queue[rear][1]=sy;
 rear++;

  visited[sx][sy] = 1;
 while(front<rear){
   int x= queue[front][0];
   int y= queue[front][1];
    front++;

    printf("%d, %d",x,y);

    for(int i=0;i<4;i++){
        int nx=x+dir[i][0];
        int ny=y+dir[i][1];

        if(nx>=0 &&nx<n &&ny>=0 &&ny<m &&maze[nx][ny]==1 &&!visited[nx][ny]){
            queue[rear][0]=nx;
            queue[rear][1]=ny;
            rear++;

            visited[nx][ny]=1;
        }
    }
 }
}
int main(){
    int n,m;
    int maze[10][10];
    int sx, sy;

    printf("Enter rows and columns: ");
    scanf("%d %d", &n, &m);

    printf("Enter maze (1 = path, 0 = wall):\n");
    for(int i = 0; i < n; i++) {
        for(int j = 0; j < m; j++) {
            scanf("%d", &maze[i][j]);
            visited[i][j] = 0; // initialize visited
        }
    }

    printf("Enter starting position (row col): ");
    scanf("%d %d", &sx, &sy);

    printf("BFS Traversal:\n");
    bfs(maze, n, m, sx, sy);

    return 0;
}