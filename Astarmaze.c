#include<stdio.h>
#include<stdlib.h>
#define max 10

int visited[max][max],g[max][max],f[max][max];
int maze[max][max], goalx, goaly,n,m;
int dir[4][2]={{1,0},{-1,0},{0,1},{0,-1}};

void findmin(int *x,int*y){
    int min=999;
     *x=-1, *y=-1;
    for(int i=0;i<n;i++){
        for(int j=0;j<m;j++){
            if(!visited[i][j]&&f[i][j]<min){
                min=f[i][j];
                *x=i;
                *y=j;
            }
        }
    }
}
int h(int x,int y){
return abs(x-goalx)+abs(y-goaly);
}

void astar(int sx,int sy){
    for(int i=0;i<n;i++){
        for(int j=0;j<m;j++){
            f[i][j]=999;
            g[i][j]=999;
            visited[i][j]=0;
        }
    }
    g[sx][sy]=0;
    f[sx][sy]=h(sx,sy);

    int x,y;
    while(1){

        findmin(&x,&y);
        if(x==-1){
            break;;
        }
printf("%d%d ",x,y);
visited[x][y]=1;
if(x==goalx && y==goaly){
    break;
}
 for(int i=0;i<4;i++){
        int nx=x+dir[i][0];
        int ny=y+dir[i][1];

        if(nx>=0&&nx<n&&ny>=0&&ny<m&&maze[nx][ny]==1 &&!visited[nx][ny]){
            int newg=g[x][y]+1;
            if(newg<g[nx][ny]){
              g[nx][ny]=newg;
              f[nx][ny]=g[nx][ny]+h(nx,ny);
            }
        }
    }
    }
   
}
int main(){
    int sx, sy;
    

    printf("Enter rows and cols:\n");
    scanf("%d %d", &n, &m);

    printf("Enter maze (1 = path, 0 = blocked):\n");
    for(int i = 0; i < n; i++){
        for(int j = 0; j < m; j++){
            scanf("%d", &maze[i][j]);
            visited[i][j] = 0;
        }
    }

    printf("Enter starting coordinates:\n");
    scanf("%d %d", &sx, &sy);
     printf("Enter goal coordinates:\n");
    scanf("%d %d", &goalx, &goaly);

    astar( sx, sy);
    return 0;
}