#include<stdio.h>
#include<time.h>
#include<stdlib.h>

#define N 10000000
extern int cal_ave(int* scores);
int scores[N];

int main()
{
    srand((unsigned)time(NULL));
    for(int i=0;i<N;i++)
        scores[i] = rand()%10;
    clock_t begin = clock();
    int ave = cal_ave(scores);
    clock_t end = clock();
    printf("cost %lf ms",(double)(end-begin));
    return 0;
}