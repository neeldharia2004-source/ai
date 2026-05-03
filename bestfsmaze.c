#include<stdio.h>
#include<stdlib.h>

#define MAX 100

int maze[10][10];
int visited[10][10];
int hval[10][10];

int n,m;
int goalx, goaly;

int queue[MAX][2];
int front=0, rear=0;

// heuristic (Manhattan distance)
int h(int x, int y){
    return abs(x - goalx) + abs(y - goaly);
}

// find node with minimum h
int findmin(){
    int min = 999, idx = -1;

    for(int i=front;i<rear;i++){
        int x = queue[i][0];
        int y = queue[i][1];

        if(!visited[x][y] && hval[x][y] < min){
            min = hval[x][y];
            idx = i;
        }
    }
    return idx;
}

void bestfs(int sx, int sy){

    queue[rear][0] = sx;
    queue[rear][1] = sy;
    hval[sx][sy] = h(sx,sy);
    rear++;

    while(front < rear){

        int idx = findmin();
        if(idx == -1) break;

        int x = queue[idx][0];
        int y = queue[idx][1];

        visited[x][y] = 1;

        printf("(%d,%d)\n", x, y);

        if(x == goalx && y == goaly){
            printf("Goal reached\n");
            return;
        }

        int dir[4][2]={{1,0},{-1,0},{0,1},{0,-1}};

        for(int i=0;i<4;i++){
            int nx = x + dir[i][0];
            int ny = y + dir[i][1];

            if(nx>=0 && nx<n && ny>=0 && ny<m &&
               maze[nx][ny]==1 && !visited[nx][ny]){

                queue[rear][0] = nx;
                queue[rear][1] = ny;
                hval[nx][ny] = h(nx,ny);
                rear++;
            }
        }
    }
}

int main(){

    printf("Enter rows and cols:\n");
    scanf("%d %d",&n,&m);

    printf("Enter maze (1=path, 0=wall):\n");
    for(int i=0;i<n;i++){
        for(int j=0;j<m;j++){
            scanf("%d",&maze[i][j]);
            visited[i][j]=0;
        }
    }

    int sx,sy;

    printf("Enter start:\n");
    scanf("%d %d",&sx,&sy);

    printf("Enter goal:\n");
    scanf("%d %d",&goalx,&goaly);

    bestfs(sx,sy);

    return 0;
}