#include<stdio.h>
#include<stdlib.h>

#define N 3
#define MAX 100

int states[MAX][N][N];
int hval[MAX], visited[MAX];
int rear = 0;

// goal check
int isGoal(int a[N][N]){
    int goal[N][N] = {{1,2,3},{4,5,6},{7,8,0}};
    for(int i=0;i<N;i++)
        for(int j=0;j<N;j++)
            if(a[i][j] != goal[i][j])
                return 0;
    return 1;
}

// heuristic (misplaced tiles)
int h(int a[N][N]){
    int goal[N][N] = {{1,2,3},{4,5,6},{7,8,0}};
    int count = 0;

    for(int i=0;i<N;i++){
        for(int j=0;j<N;j++){
            if(a[i][j] != goal[i][j] && a[i][j] != 0)
                count++;
        }
    }
    return count;
}

// copy
void copy(int src[N][N], int dest[N][N]){
    for(int i=0;i<N;i++)
        for(int j=0;j<N;j++)
            dest[i][j] = src[i][j];
}

// find blank
void findBlank(int a[N][N], int *x, int *y){
    for(int i=0;i<N;i++)
        for(int j=0;j<N;j++)
            if(a[i][j] == 0){
                *x = i;
                *y = j;
            }
}

// find minimum h(n)
int findmin(){
    int min = 999, index = -1;

    for(int i=0;i<rear;i++){
        if(!visited[i] && hval[i] < min){
            min = hval[i];
            index = i;
        }
    }
    return index;
}

void bestfirst(int start[N][N]){

    // initial state
    copy(start, states[rear]);
    hval[rear] = h(start);
    rear++;

    while(1){

        int idx = findmin();
        if(idx == -1) break;

        visited[idx] = 1;

        int cur[N][N];
        copy(states[idx], cur);

        // goal check
        if(isGoal(cur)){
            printf("Goal Found!\n");
            return;
        }

        int x,y;
        findBlank(cur, &x, &y);

        int dir[4][2] = {{1,0},{-1,0},{0,1},{0,-1}};

        // generate neighbors
        for(int i=0;i<4;i++){
            int nx = x + dir[i][0];
            int ny = y + dir[i][1];

            if(nx>=0 && nx<N && ny>=0 && ny<N){

                int next[N][N];
                copy(cur, next);

                // swap
                int temp = next[x][y];
                next[x][y] = next[nx][ny];
                next[nx][ny] = temp;

                // store
                copy(next, states[rear]);
                hval[rear] = h(next);
                rear++;
            }
        }
    }
}

int main(){

    int start[N][N] = {
        {1,2,3},
        {4,0,6},
        {7,5,8}
    };

    bestfirst(start);

    return 0;
}