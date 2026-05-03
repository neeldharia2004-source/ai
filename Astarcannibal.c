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

int states[100][3];
int g[100], f[100], visited[100];
int rear = 0;

// heuristic
int h(int m, int c){
    return m + c;
}

// find best node
int findmin(){
    int min = 999, idx = -1;

    for(int i=0;i<rear;i++){
        if(!visited[i] && f[i] < min){
            min = f[i];
            idx = i;
        }
    }
    return idx;
}

void astar(){

    // initial state
    states[rear][0] = 3;
    states[rear][1] = 3;
    states[rear][2] = 1;

    g[rear] = 0;
    f[rear] = h(3,3);
    rear++;

    while(1){

        int idx = findmin();
        if(idx == -1) break;

        visited[idx] = 1;

        int m = states[idx][0];
        int c = states[idx][1];
        int b = states[idx][2];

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

            if(isValid(nm,nc)){
                states[rear][0] = nm;
                states[rear][1] = nc;
                states[rear][2] = nb;

                g[rear] = g[idx] + 1;
                f[rear] = g[rear] + h(nm,nc);

                rear++;
            }
        }
    }
}

int main(){
    astar();
    return 0;
}