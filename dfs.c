#include<stdio.h>

#define max 10

int graph[max][max];
int visited[max];
int n;

void dfs(int node){
printf("%d", node);
visited[node]=1;
for(int i=0;i<n;i++){
    if( graph[node][i]==1 && visited[i]==0){
        dfs(i);
    }
}
}

int main(){
    int i,j,start;

    printf("enter no. of nodes\n");
    scanf("%d",&n);

    printf("enter adj matrix\n");
    for(i=0;i<n;i++){
        for(j=0;j<n;j++){
            scanf("%d",&graph[i][j]);
        }
    }
    printf("enter start node\n");
    scanf("%d",&start);

    printf("dfs traversal\n");
    dfs(start);
    return 0;
}