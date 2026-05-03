#include<stdio.h>

int isValid(int m, int c){
    if(m < 0 || c < 0 || m > 3 || c > 3)
        return 0;

    if(m > 0 && m < c)
        return 0;

    int mr = 3 - m, cr = 3 - c;

    if(mr > 0 && mr < cr)
        return 0;

    return 1;
}

int queue[100][3], front=0, rear=0;
int visited[4][4][2];

void bfs(){

    queue[rear][0]=3;
    queue[rear][1]=3;
    queue[rear][2]=1;
    rear++;

    visited[3][3][1]=1;

    while(front<rear){

        int m=queue[front][0];
        int c=queue[front][1];
        int b=queue[front][2];
        front++;

        printf("(%d,%d,%d)\n",m,c,b);

        if(m==0 && c==0 && b==0){
            printf("Goal reached\n");
            return;
        }

        int move[5][2]={{1,0},{2,0},{0,1},{0,2},{1,1}};

        for(int i=0;i<5;i++){
            int nm,nc,nb;

            if(b==1){
                nm = m - move[i][0];
                nc = c - move[i][1];
                nb = 0;
            } else {
                nm = m + move[i][0];
                nc = c + move[i][1];
                nb = 1;
            }

            if(isValid(nm,nc) && !visited[nm][nc][nb]){
                queue[rear][0]=nm;
                queue[rear][1]=nc;
                queue[rear][2]=nb;
                rear++;

                visited[nm][nc][nb]=1;
            }
        }
    }
}

int main(){
    bfs();
    return 0;
}