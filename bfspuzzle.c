#include <stdio.h>

int queue[100][3][3];
int front = 0, rear = 0;

void copy(int a[3][3], int b[3][3]){
    for(int i=0;i<3;i++)
        for(int j=0;j<3;j++)
            b[i][j] = a[i][j];
}

int isGoal(int a[3][3]){
    int goal[3][3]={{1,2,3},{4,5,6},{7,8,0}};
    for(int i=0;i<3;i++)
        for(int j=0;j<3;j++)
            if(a[i][j]!=goal[i][j]) return 0;
    return 1;
}

void findBlank(int a[3][3], int *x, int *y){
    for(int i=0;i<3;i++)
        for(int j=0;j<3;j++)
            if(a[i][j]==0){
                *x=i; *y=j;
            }
}

void bfs(int start[3][3]){

    copy(start, queue[rear++]);

    while(front < rear){

        int cur[3][3];
        copy(queue[front++], cur);

        if(isGoal(cur)){
            printf("Goal Found\n");
            return;
        }

        int x,y;
        findBlank(cur,&x,&y);

        int dir[4][2]={{1,0},{-1,0},{0,1},{0,-1}};

        for(int i=0;i<4;i++){
            int nx=x+dir[i][0];
            int ny=y+dir[i][1];

            if(nx>=0 && nx<3 && ny>=0 && ny<3){

                int next[3][3];
                copy(cur,next);

                int temp=next[x][y];
                next[x][y]=next[nx][ny];
                next[nx][ny]=temp;

                copy(next, queue[rear++]);
            }
        }
    }
}

int main(){
    int start[3][3]={{1,2,3},{4,0,6},{7,5,8}};
    bfs(start);
    return 0;
}