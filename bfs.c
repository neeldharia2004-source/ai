#include<stdio.h>

#define max 10

int queue[max], front=-1, rear=-1;
int visited[max];
int graph[max][max];
int n;
//add to queue
void enqueue(int v){
if(rear==max-1){
    return;
}
  if(front==-1){
        front= 0;
    }
     queue[++rear]=v;
}
//remove from queue

int dequeue(){
    if(front==-1){
        return -1;
    }
    return queue[front++];
}
//bfs function
void bfs(int start){

enqueue(start);
visited[start]=1;
while(front<=rear){
int node=dequeue();
printf("%d ", node); 
for(int i=0;i<n;i++){

    if(graph[node][i]==1 && visited[i]==0){
        enqueue(i);
        visited[i]=1;
    }
}

}
}
int main(){
    int start;
    printf("Enter number of nodes\n");
    scanf("%d",&n);


printf("Enter the adjacency matrix\n");
for(int i=0;i<n;i++){
 for(int j=0;j<n;j++){
    scanf("%d",&graph[i][j]);
 }
 visited[i]=0;
}

printf("Enter the start node\n");
scanf("%d",&start);

printf("BFS Traversal: ");
    bfs(start);

    return 0;
}