#include <iostream>
using namespace std;

int main() {
    int pages[100], frames[10];
    int n, f, hits = 0, faults = 0, next = 0;

    cout << "Enter number of pages: ";
    cin >> n;

    cout << "Enter page reference string: ";
    for (int i = 0; i < n; i++)
        cin >> pages[i];

    cout << "Enter number of frames: ";
    cin >> f;

    for (int i = 0; i < f; i++)
        frames[i] = -1;

    cout << "\nPage\tFrames\t\tStatus\n";

    for (int i = 0; i < n; i++) {
        int found = 0;

        for (int j = 0; j < f; j++) {
            if (frames[j] == pages[i]) {
                found = 1;
                break;
            }
        }

        if (found) {
            hits++;
        } else {
            frames[next] = pages[i];
            next = (next + 1) % f;
            faults++;
        }

        cout << pages[i] << "\t";

        for (int j = 0; j < f; j++) {
            if (frames[j] == -1)
                cout << "- ";
            else
                cout << frames[j] << " ";
        }

        cout << "\t" << (found ? "HIT" : "PAGE FAULT") << endl;
    }

    cout << "\nTotal Page Faults: " << faults;
    cout << "\nTotal Page Hits: " << hits;

    return 0;
}