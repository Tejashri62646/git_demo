#include <iostream>
using namespace std;

int main() {
    int pages[100], frames[10];
    int n, f, hits = 0, faults = 0;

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
        int pos = -1, found = 0;

        for (int j = 0; j < f; j++) {
            if (frames[j] == pages[i]) {
                found = 1;
                break;
            }
        }

        if (found) {
            hits++;
        } else {
            faults++;
            int farthest = -1;

            for (int j = 0; j < f; j++) {
                if (frames[j] == -1) {
                    pos = j;
                    break;
                }

                int k;
                for (k = i + 1; k < n; k++) {
                    if (frames[j] == pages[k])
                        break;
                }

                if (k > farthest) {
                    farthest = k;
                    pos = j;
                }
            }

            frames[pos] = pages[i];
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