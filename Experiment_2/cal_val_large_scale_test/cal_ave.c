#include<stdio.h>
#define N 10000000

int cal_ave(int* scores)
{
    int ave= 0 ;
    for(int i=0;i<N;i++)
        ave += scores[i];
    return ave / N;
}

