#include<stdio.h>
#include <stdlib.h>
#define N 4   // use 4 for simplicity (can change to 8)

int board[100][N];  // store multiple states
int front = 0, rear = 0;

// check if safe
int isSafe(int state[], int row, int col){
    for(int i = 0; i < row; i++){
        if(state[i] == col || abs(state[i] - col) == abs(i - row))
            return 0;
    }
    return 1;
}

// BFS
void bfs(){

    // initial empty state
    int temp[N];
    for(int i=0;i<N;i++) temp[i] = -1;

    // push initial state
    for(int i=0;i<N;i++) board[rear][i] = temp[i];
    rear++;

    while(front < rear){

        int state[N];
        for(int i=0;i<N;i++) state[i] = board[front][i];
        front++;

        // find row to fill
        int row = 0;
        while(row < N && state[row] != -1) row++;

        // if full → solution
        if(row == N){
            printf("Solution:\n");
            for(int i=0;i<N;i++){
                for(int j=0;j<N;j++){
                    if(state[i] == j) printf("Q ");
                    else printf(". ");
                }
                printf("\n");
            }
            printf("\n");
            return;
        }

        // try all columns
        for(int col = 0; col < N; col++){
            if(isSafe(state, row, col)){
                int newState[N];
                for(int i=0;i<N;i++) newState[i] = state[i];
                newState[row] = col;

                // push to queue
                for(int i=0;i<N;i++) board[rear][i] = newState[i];
                rear++;
            }
        }
    }
}

int main(){
    bfs();
    return 0;
}