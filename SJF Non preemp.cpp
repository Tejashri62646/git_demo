#include <iostream>
using namespace std;

// Non-Preemptive SJF (Shortest Job First) Scheduling
int main()
{
    int n;
    int at[20], bt[20], ct[20], tat[20], wt[20];
    bool completed[20] = {false};
    float avgWT = 0, avgTAT = 0;
    int time = 0, count = 0;
    int order[20], k = 0;

    cout << "Enter number of processes: ";
    cin >> n;

    // Input process details
    for (int i = 0; i < n; i++)
    {
        cout << "\nEnter Arrival Time of P" << i + 1 << ": ";
        cin >> at[i];

        cout << "Enter Burst Time of P" << i + 1 << ": ";
        cin >> bt[i];
    }

    // SJF Scheduling
    while (count < n)
    {
        int idx = -1;

        for (int i = 0; i < n; i++)
        {
            if (!completed[i] && at[i] <= time)
            {
                if (idx == -1 || bt[i] < bt[idx])
                    idx = i;
            }
        }

        if (idx == -1)
        {
            time++;
            continue;
        }

        time += bt[idx];
        ct[idx] = time;
        completed[idx] = true;

        order[k++] = idx;
        count++;

        tat[idx] = ct[idx] - at[idx];
        wt[idx] = tat[idx] - bt[idx];

        avgWT += wt[idx];
        avgTAT += tat[idx];
    }

    // Display Gantt Chart
    cout << "\n\nGANTT CHART\n";

    cout << " ";
    for (int i = 0; i < n; i++)
        cout << "--------";
    cout << "-\n|";

    for (int i = 0; i < n; i++)
        cout << "  P" << order[i] + 1 << "   |";

    cout << "\n ";

    for (int i = 0; i < n; i++)
        cout << "--------";
    cout << "-\n";

    cout << "0";
    for (int i = 0; i < n; i++)
        cout << "\t" << ct[order[i]];

    // Display process table
    cout << "\n\nPID\tAT\tBT\tCT\tTAT\tWT\n";

    for (int i = 0; i < n; i++)
    {
        cout << "P" << i + 1 << "\t"
             << at[i] << "\t"
             << bt[i] << "\t"
             << ct[i] << "\t"
             << tat[i] << "\t"
             << wt[i] << endl;
    }

    cout << "\nAverage Waiting Time = " << avgWT / n;
    cout << "\nAverage Turnaround Time = " << avgTAT / n;

    return 0;
}