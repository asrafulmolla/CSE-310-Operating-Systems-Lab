#include <bits/stdc++.h>
using namespace std;

class Process {
public:
    int p_id;
    int at;
    int bt;
    int ct;
    int tat;
    int wt;
    bool done = false; // to track if process is completed
};

int main() {
    Process p[20];
    int n;
    cout << "Enter the number of processes: ";
    cin >> n;

    for (int i = 0; i < n; i++) {
        cout << "Enter the details of process " << i + 1 << endl;
        cout << "Process ID: ";
        cin >> p[i].p_id;
        cout << "Arrival Time: ";
        cin >> p[i].at;
        cout << "Burst Time: ";
        cin >> p[i].bt;
    }

    int completed = 0, current_time = 0;

    while (completed < n) {
        int idx = -1;
        int mn_bt = INT_MAX;

        // pick process with minimum burst time among arrived ones
        for (int i = 0; i < n; i++) {
            if (!p[i].done && p[i].at <= current_time) {
                if (p[i].bt < mn_bt) {
                    mn_bt = p[i].bt;
                    idx = i;
                }
                else if (p[i].bt == mn_bt) {
                    // tie breaker: earlier arrival
                    if (p[i].at < p[idx].at) {
                        idx = i;
                    }
                }
            }
        }

        if (idx == -1) {
            // no process has arrived yet, jump in time
            current_time++;
        } else {
            p[idx].ct = current_time + p[idx].bt;
            p[idx].tat = p[idx].ct - p[idx].at;
            p[idx].wt = p[idx].tat - p[idx].bt;

            current_time = p[idx].ct;
            p[idx].done = true;
            completed++;
        }
    }

    // Display results
    cout << "\nProcess ID\tArrival Time\tBurst Time\tCompletion Time\tTurnaround Time\tWaiting Time\n";
    for (int i = 0; i < n; i++) {
        cout << p[i].p_id << "\t\t" << p[i].at << "\t\t" << p[i].bt
             << "\t\t" << p[i].ct << "\t\t" << p[i].tat
             << "\t\t" << p[i].wt << endl;
    }
}
