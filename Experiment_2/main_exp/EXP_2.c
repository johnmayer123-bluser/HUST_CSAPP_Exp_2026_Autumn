#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#define N 5

typedef struct student
{
    char name[8];
    char id[11];
    short scores[8];
    short average;
} student;

short cal_ave(short *scores)
{
    short ave = 0;
    for (int i = 0; i < 8; i++)
        ave += scores[i];
    return ave / 8;
}

void sort_oringin(student *list)
{
    for (int i = N - 1; i >= 0; i--)
    {
        int idx = -1;
        for (int j = 0; j <= i; j++)
        {
            if (idx == -1)
                idx = j;
            else if (list[idx].average > list[j].average)
                idx = j;
        }
        student tmp = list[i];
        list[i] = list[idx];
        list[idx] = tmp;
    }
    return;
}

int main()
{
    clock_t kaishi = clock();
    srand((unsigned)time(NULL));
    student list[N];
    strcpy(list[0].name, "Student"), strcpy(list[0].id, "U000000000");
    strcpy(list[1].name, "JMayer"), strcpy(list[1].id, "U202510000");
    strcpy(list[2].name, "PFloyd"), strcpy(list[2].id, "U202510001");
    strcpy(list[3].name, "Clapton"), strcpy(list[3].id, "U202515002");
    strcpy(list[4].name, "Beatles"), strcpy(list[4].id, "U202515003");
    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j < 8; j++)
            list[i].scores[j] = rand() % 101;
    }
    // 计算平均分
    for (int i = 0; i < N; i++)
    {
        clock_t start = clock();
        list[i].average = cal_ave(list[i].scores);
        clock_t end = clock();
        printf("It costs %lf ms to calculate the average value of %dth student's scores\n", (double)(end - start), i);
    }
    printf("Before sort\n");
    for (int i = 0; i < N; i++)
    {
        printf("Student_%d Name:%s ID:%s AverageScores:%hd ScoresOfEachSubject:", i, list[i].name, list[i].id, list[i].average);
        for (int j = 0; j < 8; j++)
            printf("%hd ", list[i].scores[j]);
        printf("\n");
    }

    // 排序（从大到小）
    clock_t begin = clock();
    sort_oringin(list);
    clock_t finish = clock();
    printf("It costs %lf ms to sort.\n", (double)(finish - begin));
    printf("After sort\n");
    for (int i = 0; i < N; i++)
    {
        printf("Student_%d Name:%s ID:%s AverageScores:%hd ScoresOfEachSubject:", i, list[i].name, list[i].id, list[i].average);
        for (int j = 0; j < 8; j++)
            printf("%hd ", list[i].scores[j]);
        printf("\n");
    }
    clock_t jieshu = clock();
    printf("the whole running time is %lf ms", (double)(jieshu - kaishi));
    return 0;
}
