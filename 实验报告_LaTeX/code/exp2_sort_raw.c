#include <stdio.h>

void sort_raw(int *a, int n)
{
    for (int i = n - 1; i >= 0; i--)
    {
        int idx = -1;
        for (int j = 0; j <= i; j++)
        {
            if (idx == -1)
                idx = j;
            else if (a[idx] < a[j])
                idx = j;
        }
        int tmp = a[i];
        a[i] = a[idx];
        a[idx] = tmp;
    }
    return;
}

