#include<stdio.h>

int visited[10][10];

// DFS function
void dfs(int x, int y, int capA, int capB, int goal){

    // if already visited → stop
    if(visited[x][y])
        return;

    printf("(%d,%d) ", x, y);

    // goal check
    if(x == goal || y == goal){
        printf("\nGoal reached\n");
        return;
    }

    visited[x][y] = 1;

    int transfer;

    // 1. Fill A
    dfs(capA, y, capA, capB, goal);

    // 2. Fill B
    dfs(x, capB, capA, capB, goal);

    // 3. Empty A
    dfs(0, y, capA, capB, goal);

    // 4. Empty B
    dfs(x, 0, capA, capB, goal);

    // 5. Pour A → B
    if(x < capB - y)
        transfer = x;
    else
        transfer = capB - y;

    dfs(x - transfer, y + transfer, capA, capB, goal);

    // 6. Pour B → A
    if(y < capA - x)
        transfer = y;
    else
        transfer = capA - x;

    dfs(x + transfer, y - transfer, capA, capB, goal);
}

int main(){

    int capA = 4, capB = 3, goal = 2;

    // initialize visited
    for(int i=0;i<10;i++)
        for(int j=0;j<10;j++)
            visited[i][j] = 0;

    dfs(0, 0, capA, capB, goal);

    return 0;
}