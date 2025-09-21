#include<bits/stdc++.h>
using namespace std;

class Process {
public:
    int p_id;
    int at;
    int bt;
    int ct;
    int tat;
    int wt;
};

int main()
{
    Process p[20];
    int n;
    cout<<"Enter the number of process: ";
    cin>>n;

    for(int i=0; i<n; i++)
    {
        cout<<"Enter the details of process "<<i+1<<endl;
        cout<<"Process ID: ";
        cin>>p[i].p_id;
        cout<<"Arrival Time: ";
        cin>>p[i].at;
        cout<<"Burst Time: ";
        cin>>p[i].bt;
    }

    // FCFS Scheduling
    int current_time = 0;
    for(int i=0; i<n; i++)
    {
        if(current_time < p[i].at)
            current_time = p[i].at;

        p[i].ct = current_time + p[i].bt;
        p[i].tat = p[i].ct - p[i].at;
        p[i].wt = p[i].tat - p[i].bt;

        current_time = p[i].ct;
    }

    // Displaying the results
    cout<<"Process ID\tArrival Time\tBurst Time\tCompletion Time\tTurnaround Time\tWaiting Time"<<endl;
    for(int i=0; i<n; i++)
    {
        cout<<p[i].p_id<<"\t\t"<<p[i].at<<"\t\t"<<p[i].bt<<"\t\t"<<p[i].ct<<"\t\t"<<p[i].tat<<"\t\t"<<p[i].wt<<endl;
    }

    return 0;
}