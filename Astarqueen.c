#include <stdio.h>
#include <stdlib.h>

#define N 4
#define MAX 100

int states[MAX][N];
int g[MAX], f[MAX], visited[MAX];
int front = 0, rear = 0;

// count conflicts
int h(int state[]){
    int conflicts = 0;

    for(int i=0;i<N;i++){
        for(int j=i+1;j<N;j++){
            if(state[i] == state[j] || abs(state[i]-state[j]) == abs(i-j))
                conflicts++;
        }
    }
    return conflicts;
}

// find best state
int findmin(){
    int min = 999, index = -1;

    for(int i=0;i<rear;i++){
        if(!visited[i] && f[i] < min){
            min = f[i];
            index = i;
        }
    }
    return index;
}

void astar(){

    // initial state
    int start[N];
    for(int i=0;i<N;i++) start[i] = i;

    for(int i=0;i<N;i++) states[rear][i] = start[i];
    g[rear] = 0;
    f[rear] = h(start);
    rear++;

    while(1){

        int idx = findmin();
        if(idx == -1) break;

        visited[idx] = 1;

        int *state = states[idx];

        // goal check
        if(h(state) == 0){
            printf("Solution:\n");
            for(int i=0;i<N;i++){
                for(int j=0;j<N;j++){
                    if(state[i] == j) printf("Q ");
                    else printf(". ");
                }
                printf("\n");
            }
            return;
        }

        // generate neighbors (swap columns)
        for(int i=0;i<N;i++){
            for(int j=i+1;j<N;j++){

                int newState[N];
                for(int k=0;k<N;k++) newState[k] = state[k];

                // swap
                int temp = newState[i];
                newState[i] = newState[j];
                newState[j] = temp;

                // store
                for(int k=0;k<N;k++) states[rear][k] = newState[k];

                g[rear] = g[idx] + 1;
                f[rear] = g[rear] + h(newState);

                rear++;
            }
        }
    }
}

int main(){
    astar();
    return 0;
}