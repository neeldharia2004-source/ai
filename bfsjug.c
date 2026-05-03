#include<stdio.h>

#define max 100

int queue[max][2], front=0, rear=0;
int visited[10][10];

// BFS for water jug
void bfs(int capA, int capB, int goal){

    // start from (0,0)
    queue[rear][0] = 0;
    queue[rear][1] = 0;
    rear++;

    visited[0][0] = 1;

    while(front < rear){

        int x = queue[front][0];
        int y = queue[front][1];
        front++;

        printf("(%d,%d) ", x, y);

        // goal check
        if(x == goal || y == goal){
            printf("\nGoal reached\n");
            return;
        }

        // 1. Fill A
        if(!visited[capA][y]){
            queue[rear][0] = capA;
            queue[rear][1] = y;
            rear++;
            visited[capA][y] = 1;
        }

        // 2. Fill B
        if(!visited[x][capB]){
            queue[rear][0] = x;
            queue[rear][1] = capB;
            rear++;
            visited[x][capB] = 1;
        }

        // 3. Empty A
        if(!visited[0][y]){
            queue[rear][0] = 0;
            queue[rear][1] = y;
            rear++;
            visited[0][y] = 1;
        }

        // 4. Empty B
        if(!visited[x][0]){
            queue[rear][0] = x;
            queue[rear][1] = 0;
            rear++;
            visited[x][0] = 1;
        }

        // 5. Pour A → B
        int transfer = (x < capB - y) ? x : (capB - y);
        int nx = x - transfer;
        int ny = y + transfer;

        if(!visited[nx][ny]){
            queue[rear][0] = nx;
            queue[rear][1] = ny;
            rear++;
            visited[nx][ny] = 1;
        }

        // 6. Pour B → A
        transfer = (y < capA - x) ? y : (capA - x);
        nx = x + transfer;
        ny = y - transfer;

        if(!visited[nx][ny]){
            queue[rear][0] = nx;
            queue[rear][1] = ny;
            rear++;
            visited[nx][ny] = 1;
        }
    }
}

int main(){

    int capA = 4, capB = 3, goal = 2;

    bfs(capA, capB, goal);

    return 0;
}