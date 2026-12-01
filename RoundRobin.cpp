#include <iostream>
#include <queue>
#include <vector>
using namespace std;

int main()
{
    int n, tq;
    int at[20], bt[20], rem[20], ct[20], tat[20], wt[20];
    bool visited[20] = {false};
    float avgWT = 0, avgTAT = 0;
    int time = 0, count = 0;

    queue<int> q;
    vector<int> order, endTime;

    cout << "Enter number of processes: ";
    cin >> n;

    if(n <= 0 || n > 20)
    {
        cout << "Invalid number of processes!";
        return 0;
    }

    // Input process details
    for(int i = 0; i < n; i++)
    {
        cout << "\nEnter Arrival Time of P" << i+1 << ": ";
        cin >> at[i];

        cout << "Enter Burst Time of P" << i+1 << ": ";
        cin >> bt[i];

        rem[i] = bt[i];
    }

    cout << "\nEnter Time Quantum: ";
    cin >> tq;

    if(tq <= 0)
    {
        cout << "Invalid Time Quantum!";
        return 0;
    }

    // Push processes that arrive at time 0
    for(int i = 0; i < n; i++)
    {
        if(at[i] <= time)
        {
            q.push(i);
            visited[i] = true;
        }
    }

    // Round Robin Scheduling
    while(count < n)
    {
        // If ready queue is empty
        if(q.empty())
        {
            int minAT = 1000000000;

            for(int i = 0; i < n; i++)
            {
                if(!visited[i] && at[i] < minAT)
                    minAT = at[i];
            }

            // Record CPU idle time
            order.push_back(-1);
            time = minAT;
            endTime.push_back(time);

            for(int i = 0; i < n; i++)
            {
                if(!visited[i] && at[i] <= time)
                {
                    q.push(i);
                    visited[i] = true;
                }
            }
        }

        int idx = q.front();
        q.pop();

        int exec = (rem[idx] > tq) ? tq : rem[idx];

        time += exec;
        rem[idx] -= exec;

        order.push_back(idx);
        endTime.push_back(time);

        // Add newly arrived processes
        for(int i = 0; i < n; i++)
        {
            if(!visited[i] && at[i] <= time)
            {
                q.push(i);
                visited[i] = true;
            }
        }

        // Check whether process is completed
        if(rem[idx] > 0)
        {
            q.push(idx);
        }
        else
        {
            ct[idx] = time;

            tat[idx] = ct[idx] - at[idx];
            wt[idx] = tat[idx] - bt[idx];

            avgWT += wt[idx];
            avgTAT += tat[idx];

            count++;
        }
    }

    // Display Gantt Chart
    cout << "\n\nGANTT CHART\n";

    cout << " ";
    for(int i = 0; i < order.size(); i++)
        cout << "--------";
    cout << "-\n|";

    for(int i = 0; i < order.size(); i++)
    {
        if(order[i] == -1)
            cout << " IDLE  |";
        else
            cout << "  P" << order[i]+1 << "   |";
    }

    cout << "\n ";

    for(int i = 0; i < order.size(); i++)
        cout << "--------";
    cout << "-\n0";

    for(int i = 0; i < endTime.size(); i++)
        cout << "\t" << endTime[i];

    // Display process table
    cout << "\n\nPID\tAT\tBT\tCT\tTAT\tWT\n";

    for(int i = 0; i < n; i++)
    {
        cout << "P" << i+1 << "\t"
             << at[i] << "\t"
             << bt[i] << "\t"
             << ct[i] << "\t"
             << tat[i] << "\t"
             << wt[i] << endl;
    }

    cout << "\nAverage Waiting Time = " << avgWT/n;
    cout << "\nAverage Turnaround Time = " << avgTAT/n;

    return 0;
}