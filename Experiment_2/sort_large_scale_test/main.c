#include<stdio.h>
#include<stdlib.h>
#include<time.h>
#define N 100000
extern void sort_raw(int *a, int n);
extern void sort_opt(int *a,int low,int high);
int a[N];
int main()
{
    srand((unsigned)time(NULL));
    for(int i=0;i<N;i++)
        a[i] = rand();
    clock_t begin_1 = clock();
    sort_raw(a,N);
    clock_t end_1 = clock();
    printf("the raw edition of sort function costs %lf ms\n",(double)(end_1-begin_1));
    for(int i=0;i<N;i++)
        a[i] = rand();
    clock_t begin_2 = clock();
    sort_opt(a,0,N-1);
    clock_t end_2 = clock();
    printf("the optimized edition of sort function costs %lf ms\n",(double)(end_2-begin_2));
    return 0;
}