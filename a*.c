#include<stdio.h>

#define max 10

int  graph[max][max],f[max],h[max],g[max];
int n;
int visited[max];

int findmin(){
    int index=-1; int min=999;
    for(int i=0;i<n;i++){
        if(!visited[i]&& f[i]<min){
            min=f[i];
            index=i;
        }
    }
    return index;
}

void a_star(int start,int goal){

    for(int i=0;i<n;i++){
        g[i]=999;
        f[i]=999;
        visited[i]=0;
    }
    g[start]=0;
    f[start]=h[start];

    while(1){
int current=findmin();
if(current==-1){
    break;
}

printf("%d ",current);
visited[current]=1;

if (current==goal){
    break;
}

for(int i=0;i<n;i++){
    if(!visited[i]&&graph[current][i]){
        int new_g=g[current]+graph[current][i];
        
        if(new_g<g[i]){
            g[i]=new_g;
            f[i]=g[i]+h[i];

        }
    }
}

    }

}
int main() {
    int start, goal;

    printf("Enter number of nodes: ");
    scanf("%d", &n);

    printf("Enter adjacency matrix:\n");
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            scanf("%d", &graph[i][j]);
        }
    }

    printf("Enter heuristic values:\n");
    for (int i = 0; i < n; i++) {
        scanf("%d", &h[i]);
    }

    printf("Enter start and goal: ");
    scanf("%d %d", &start, &goal);

    printf("Path: ");
    a_star(start, goal);

    return 0;
}