#include<stdio.h>
#include<stdlib.h>

#define max 10

int visited[max][max];
int hval[max][max];
int goal;

// heuristic
int h(int x,int y){
    return abs(x - goal) + abs(y - goal);
}

// find node with minimum h(n)
void findmin(int *x, int *y){
    int min = 999;
    *x = -1;
    *y = -1;

    for(int i=0;i<10;i++){
        for(int j=0;j<10;j++){
            if(!visited[i][j] && hval[i][j] < min){
                min = hval[i][j];
                *x = i;
                *y = j;
            }
        }
    }
}

void bestfirst(int capA, int capB){

    // initialize
    for(int i=0;i<10;i++){
        for(int j=0;j<10;j++){
            visited[i][j] = 0;
            hval[i][j] = 999;
        }
    }

    // start
    hval[0][0] = h(0,0);

    int x,y;

    while(1){

        findmin(&x,&y);

        if(x == -1)
            break;

        printf("(%d,%d) ", x, y);
        visited[x][y] = 1;

        if(x == goal || y == goal){
            printf("\nGoal reached\n");
            return;
        }

        int transfer;

        // Fill A
        if(!visited[capA][y]){
            hval[capA][y] = h(capA,y);
        }

        // Fill B
        if(!visited[x][capB]){
            hval[x][capB] = h(x,capB);
        }

        // Empty A
        if(!visited[0][y]){
            hval[0][y] = h(0,y);
        }

        // Empty B
        if(!visited[x][0]){
            hval[x][0] = h(x,0);
        }

        // Pour A → B
        if(x < capB - y)
            transfer = x;
        else
            transfer = capB - y;

        int nx = x - transfer;
        int ny = y + transfer;

        if(!visited[nx][ny]){
            hval[nx][ny] = h(nx,ny);
        }

        // Pour B → A
        if(y < capA - x)
            transfer = y;
        else
            transfer = capA - x;

        nx = x + transfer;
        ny = y - transfer;

        if(!visited[nx][ny]){
            hval[nx][ny] = h(nx,ny);
        }
    }
}

int main(){

    int capA = 4, capB = 3;
    goal = 2;

    bestfirst(capA, capB);

    return 0;
}