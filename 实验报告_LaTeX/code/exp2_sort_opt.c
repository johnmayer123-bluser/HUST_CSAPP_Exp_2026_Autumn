#include <stdio.h>

void sort_opt(int *a, int low, int high)
{
    if (low >= high)
        return;
    int pivot = a[high];
    int i = low - 1;
    for (int j = low; j < high; j++)
    {
        if (a[j] < pivot)
        {
            i++;
            int tmp = a[i];
            a[i] = a[j];
            a[j] = tmp;
        }
    }
    int tmp = a[i + 1];
    a[i + 1] = a[high];
    a[high] = tmp;
    int pi = i + 1;
    sort_opt(a, low, pi - 1);
    sort_opt(a, pi + 1, high);
}