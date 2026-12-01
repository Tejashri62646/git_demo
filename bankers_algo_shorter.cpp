#include <iostream>
using namespace std;

int main() {
    int n, m;
    int allocation[10][10], maxNeed[10][10];
    int available[10], need[10][10];

    cout << "Enter number of processes: ";
    cin >> n;

    cout << "Enter number of resources: ";
    cin >> m;

    if (n <= 0 || n > 10 || m <= 0 || m > 10) {
        cout << "Invalid input!";
        return 0;
    }

    cout << "\nEnter Allocation Matrix:\n";
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            cin >> allocation[i][j];

    cout << "\nEnter Maximum Need Matrix:\n";
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            cin >> maxNeed[i][j];

    cout << "\nEnter Available Resources:\n";
    for (int j = 0; j < m; j++)
        cin >> available[j];

    // Calculate Need Matrix
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            need[i][j] = maxNeed[i][j] - allocation[i][j];

    // Safety Algorithm
    int work[10], finish[10] = {0}, safeSeq[10];
    int count = 0;

    for (int j = 0; j < m; j++)
        work[j] = available[j];

    while (count < n) {
        bool found = false;

        for (int i = 0; i < n; i++) {
            if (finish[i] == 0) {
                bool possible = true;

                for (int j = 0; j < m; j++) {
                    if (need[i][j] > work[j]) {
                        possible = false;
                        break;
                    }
                }

                if (possible) {
                    for (int j = 0; j < m; j++)
                        work[j] += allocation[i][j];

                    safeSeq[count++] = i;
                    finish[i] = 1;
                    found = true;
                }
            }
        }

        if (!found) {
            cout << "\nSystem is UNSAFE!\n";
            return 0;
        }
    }

    cout << "\nSystem is SAFE!\n";
    cout << "Safe Sequence: ";
    for (int i = 0; i < n; i++)
        cout << "P" << safeSeq[i] << " ";
    cout << endl;

    return 0;
}