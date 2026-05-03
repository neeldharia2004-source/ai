#include<stdio.h>

#define N 4

int graph[N][N] = {
    {0,1,1,1},
    {1,0,1,0},
    {1,1,0,1},
    {1,0,1,0}
};

int color[N];

// check constraint
int isSafe(int node, int c){
    for(int i=0;i<N;i++){
        if(graph[node][i] && color[i]==c)
            return 0;
    }
    return 1;
}

void solve(int node){

    if(node==N){
        printf("Solution:\n");
        for(int i=0;i<N;i++)
            printf("Node %d -> Color %d\n", i, color[i]);
        return;
    }

    for(int c=1;c<=3;c++){   // 3 colors
        if(isSafe(node,c)){
            color[node]=c;
            solve(node+1);
        }
    }
}

int main(){
    solve(0);
    return 0;
}