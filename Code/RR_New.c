#include <stdio.h>

struct process
{
    int p_id;
    int at;
    int bt;
    int ct;
    int tat;
    int wt;
    int cbt;
    int loc;
};

struct process queue[20];
int front=-1;
int back=-1;

int is_full()
{
    if ( back == 19 )
        return 1;
    else
        return 0;
}
int is_empty()
{
    if(front==-1&&back==-1)
        return 1;
    else
        return 0;
}

void enqueue (struct process n)
{
    if(is_full())
        printf("Queue Full");
    else if(front == -1 && back == -1)
    {
        front = 0;
        back = 0;
        queue[back] = n;
    }
    else
    {
        back++;
        queue[back] = n;
    }

}
struct process dequeue()
{
    struct process n;
    if(is_empty())
        printf("Queue Empty");
    else if(front == back)
    {
        n = queue[front];
        front = -1;
        back = -1;
    }
    else
    {
        n = queue[front];
        front++;
    }
    return n;

}

int main()

{
    int n, i, j, current_time, current_loc, q, t=0;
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
        p[i].cbt=p[i].bt;
    }
    printf("Enter Time Quantum: ");
    scanf("%d", &q);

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
    for(i=0; i<n; i++)
    {
        p[i].loc = i;
    }
    current_time = 0;
    current_loc = 0;
    while(1)
    {
        while(p[current_loc].at<=current_time && current_loc<n)
        {
            enqueue(p[current_loc]);
            current_loc++;
        }
        if(is_empty())
        {
            current_time = p[current_loc].at;
            continue;
        }
        temp = dequeue();
        if(temp.cbt<=q)
        {
            current_time=current_time+temp.cbt;
            p[temp.loc].cbt = 0;
            p[temp.loc].ct = current_time;
            p[temp.loc].tat = p[temp.loc].ct - p[temp.loc].at;
            p[temp.loc].wt = p[temp.loc].tat - p[temp.loc].bt;
            t++;
            if(t==n)
                break;

        }
        else
        {
            current_time=current_time+q;
            p[temp.loc].cbt = p[temp.loc].cbt - q;

            while(p[current_loc].at<=current_time && current_loc<n)
            {
                enqueue(p[current_loc]);
                current_loc++;
            }
            enqueue(p[temp.loc]);
        }


    }
    for(i=0; i<n; i++)
        printf("Process id %d, at %d, bt %d, ct %d, tat %d, wt %d\n", p[i].p_id, p[i].at, p[i].bt, p[i].ct, p[i].tat, p[i].wt);

}
