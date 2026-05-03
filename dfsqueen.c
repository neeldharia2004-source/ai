#include <stdio.h>
#include <stdlib.h>

#define N 4   // change to 8 if needed

int board[N];

// check if safe
int isSafe(int row, int col){
    for(int i = 0; i < row; i++){
        if(board[i] == col || abs(board[i] - col) == abs(i - row))
            return 0;
    }
    return 1;
}

// DFS (backtracking)
void dfs(int row){

    // if all queens placed
    if(row == N){
        printf("Solution:\n");
        for(int i = 0; i < N; i++){
            for(int j = 0; j < N; j++){
                if(board[i] == j) printf("Q ");
                else printf(". ");
            }
            printf("\n");
        }
        printf("\n");
        return;
    }

    // try all columns
    for(int col = 0; col < N; col++){

        if(isSafe(row, col)){
            board[row] = col;   // place queen

            dfs(row + 1);       // go deeper

            // backtrack (optional reset)
            board[row] = -1;
        }
    }
}

int main(){

    // initialize
    for(int i = 0; i < N; i++)
        board[i] = -1;

    dfs(0);

    return 0;
}