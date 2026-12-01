
#include <iostream>
using namespace std;

int main()
{
    int n;
    int at[20], bt[20], priority[20];
    int ct[20], tat[20], wt[20], rt[20];

    bool completed[20] = {false};

    float avgWT = 0, avgTAT = 0;
    int time = 0, count = 0;

    int order[20], start[20], k = 0;

    cout << "Enter number of processes: ";
    cin >> n;

    // Input process details
    for (int i = 0; i < n; i++)
    {
        cout << "\nEnter Arrival Time of P" << i + 1 << ": ";
        cin >> at[i];

        cout << "Enter Burst Time of P" << i + 1 << ": ";
        cin >> bt[i];

        cout << "Enter Priority of P" << i + 1 << ": ";
        cin >> priority[i];
    }

    // Non-Preemptive Priority Scheduling
    while (count < n)
    {
        int idx = -1;

        for (int i = 0; i < n; i++)
        {
            if (!completed[i] && at[i] <= time)
            {
                if (idx == -1 || priority[i] < priority[idx])
                    idx = i;
            }
        }

        // CPU Idle
        if (idx == -1)
        {
            time++;
            continue;
        }

        // Store starting time and response time
        start[k] = time;
        rt[idx] = time - at[idx];

        // Execute process completely
        time += bt[idx];

        ct[idx] = time;
        completed[idx] = true;

        order[k] = idx;
        k++;

        count++;

        // Calculate TAT and WT
        tat[idx] = ct[idx] - at[idx];
        wt[idx] = tat[idx] - bt[idx];

        avgWT += wt[idx];
        avgTAT += tat[idx];
    }

    // Display Gantt Chart
    cout << "\n\nGANTT CHART\n";

    for (int i = 0; i < k; i++)
        cout << "--------";
    cout << "-\n";

    for (int i = 0; i < k; i++)
        cout << "|  P" << order[i] + 1 << "  ";

    cout << "|\n";

    for (int i = 0; i < k; i++)
        cout << "--------";
    cout << "-\n";

    if (k > 0)
    {
        cout << start[0];
        for (int i = 0; i < k; i++)
            cout << "\t" << ct[order[i]];
    }

    // Display Process Table
    cout << "\n\nPID\tAT\tBT\tPR\tCT\tTAT\tWT\tRT\n";

    for (int i = 0; i < n; i++)
    {
        cout << "P" << i + 1 << "\t"
             << at[i] << "\t"
             << bt[i] << "\t"
             << priority[i] << "\t"
             << ct[i] << "\t"
             << tat[i] << "\t"
             << wt[i] << "\t"
             << rt[i] << endl;
    }

    cout << "\nAverage Waiting Time = " << avgWT / n;
    cout << "\nAverage Turnaround Time = " << avgTAT / n;

    return 0;
}
