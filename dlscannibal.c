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

int visited[4][4][2];
int limit = 10;

void dls(int m, int c, int b, int depth){

    if(depth > limit) return;
    if(visited[m][c][b]) return;

    printf("(%d,%d,%d)\n",m,c,b);

    if(m==0 && c==0 && b==0){
        printf("Goal reached\n");
        return;
    }

    visited[m][c][b]=1;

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

        if(isValid(nm,nc))
            dls(nm,nc,nb,depth+1);
    }
}

int main(){
    dls(3,3,1,0);
    return 0;
}