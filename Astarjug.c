#include<stdio.h>
#include<stdlib.h>

#define max 10

int visited[max][max];
int g[max][max], f[max][max];
int goal;

// heuristic
int h(int x,int y){
    return abs(x - goal) + abs(y - goal);
}

// find node with minimum f(n)
void findmin(int *x, int *y){
    int min = 999;
    *x = -1;
    *y = -1;

    for(int i=0;i<10;i++){
        for(int j=0;j<10;j++){
            if(!visited[i][j] && f[i][j] < min){
                min = f[i][j];
                *x = i;
                *y = j;
            }
        }
    }
}

void astar(int capA, int capB){

    // initialize
    for(int i=0;i<10;i++){
        for(int j=0;j<10;j++){
            visited[i][j] = 0;
            g[i][j] = 999;
            f[i][j] = 999;
        }
    }

    // start
    g[0][0] = 0;
    f[0][0] = h(0,0);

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
            int newg = g[x][y] + 1;
            if(newg < g[capA][y]){
                g[capA][y] = newg;
                f[capA][y] = g[capA][y] + h(capA,y);
            }
        }

        // Fill B
        if(!visited[x][capB]){
            int newg = g[x][y] + 1;
            if(newg < g[x][capB]){
                g[x][capB] = newg;
                f[x][capB] = g[x][capB] + h(x,capB);
            }
        }

        // Empty A
        if(!visited[0][y]){
            int newg = g[x][y] + 1;
            if(newg < g[0][y]){
                g[0][y] = newg;
                f[0][y] = g[0][y] + h(0,y);
            }
        }

        // Empty B
        if(!visited[x][0]){
            int newg = g[x][y] + 1;
            if(newg < g[x][0]){
                g[x][0] = newg;
                f[x][0] = g[x][0] + h(x,0);
            }
        }

        // Pour A → B
        if(x < capB - y)
            transfer = x;
        else
            transfer = capB - y;

        int nx = x - transfer;
        int ny = y + transfer;

        if(!visited[nx][ny]){
            int newg = g[x][y] + 1;
            if(newg < g[nx][ny]){
                g[nx][ny] = newg;
                f[nx][ny] = g[nx][ny] + h(nx,ny);
            }
        }

        // Pour B → A
        if(y < capA - x)
            transfer = y;
        else
            transfer = capA - x;

        nx = x + transfer;
        ny = y - transfer;

        if(!visited[nx][ny]){
            int newg = g[x][y] + 1;
            if(newg < g[nx][ny]){
                g[nx][ny] = newg;
                f[nx][ny] = g[nx][ny] + h(nx,ny);
            }
        }
    }
}

int main(){

    int capA = 4, capB = 3;
    goal = 2;

    astar(capA, capB);

    return 0;
}