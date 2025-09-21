#include <stdio.h>

struct process
{
    int p_id;
    int at;
    int bt;
    int ct;
    int tat;
    int wt;
};

int main()

{
    int n, i, j;
    struct process p[20], temp;
    printf("Enter number of Process: ");
    scanf("%d", &n);
    for(i=0; i<n; i++)
    {
        printf("Enter Process Number: ");
        scanf("%d", &p[i].p_id);
        printf("Enter Arrival Time: ");
        scanf("%d", &p[i].at);
        printf("Enter Burst Time: ");
        scanf("%d", &p[i].bt);
    }
    //sort by arrival time

    for(i=0; i<n; i++)
    {
        for(j=i; j<n; j++)
        {
            if(p[j].at<p[i].at)
            {
                temp = p[i];
                p[i] = p[j];
                p[j] = temp;
            }
        }
    }
    int current_time = 0;
    for(i=0; i<n; i++)
    {
        if(p[i].at>current_time)
            p[i].ct = p[i].at+p[i].bt;
        else
            p[i].ct = p[i-1].ct+p[i].bt;
        current_time = p[i].ct;

        p[i].tat = p[i].ct - p[i].at;

        p[i].wt = p[i].tat - p[i].bt;

        printf("Process id %d, at %d, bt %d, ct %d, tat %d, wt %d\n", p[i].p_id, p[i].at, p[i].bt, p[i].ct, p[i].tat, p[i].wt);
    }
}
