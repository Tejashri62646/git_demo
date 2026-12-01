#include <iostream>
#include <string>
using namespace std;

class VirtualMemory
{
    int pages[100], frames[20], last[20];
    int n, cap;

public:
    VirtualMemory(int a[], int size, int c)
    {
        n = size;
        cap = c;

        for (int i = 0; i < n; i++)
            pages[i] = a[i];
    }

    void run(int alg, string name)
    {
        int count = 0, ptr = 0;
        int faults = 0, hits = 0;

        cout << "\n--- " << name << " ---\n";
        cout << "Page\tFrames\t\tStatus\n";

        for (int i = 0; i < n; i++)
        {
            int p = pages[i];
            int pos = -1;

            for (int j = 0; j < count; j++)
            {
                if (frames[j] == p)
                {
                    pos = j;
                    break;
                }
            }

            bool hit = (pos != -1);

            if (hit)
            {
                hits++;

                if (alg == 2)
                    last[pos] = i;
            }
            else
            {
                faults++;

                if (count < cap)
                {
                    pos = count++;
                }
                else
                {
                    pos = 0;

                    switch (alg)
                    {
                        case 1:
                            pos = ptr;
                            ptr = (ptr + 1) % cap;
                            break;

                        case 2:
                            for (int j = 1; j < cap; j++)
                            {
                                if (last[j] < last[pos])
                                    pos = j;
                            }
                            break;

                        case 3:
                        {
                            int far = -1;

                            for (int j = 0; j < cap; j++)
                            {
                                int k;

                                for (k = i + 1; k < n; k++)
                                {
                                    if (pages[k] == frames[j])
                                        break;
                                }

                                if (k > far)
                                {
                                    far = k;
                                    pos = j;
                                }
                            }
                            break;
                        }
                    }
                }

                frames[pos] = p;

                if (alg == 2)
                    last[pos] = i;
            }

            cout << p << "\t[ ";

            for (int j = 0; j < cap; j++)
            {
                if (j < count)
                    cout << frames[j] << " ";
                else
                    cout << "- ";
            }

            cout << "]\t"
                 << (hit ? "Hit" : "Page Fault")
                 << endl;
        }

        cout << "\nTotal Page Faults: " << faults;
        cout << "\nTotal Page Hits: " << hits;

        cout << "\nPage Fault Rate: "
             << 100.0 * faults / n << "%";

        cout << "\nPage Hit Rate: "
             << 100.0 * hits / n << "%\n";
    }
};

int main()
{
    int n, cap, pages[100], choice;

    cout << "Enter number of page references: ";
    cin >> n;

    if (n < 1 || n > 100)
    {
        cout << "Invalid number of page references.\n";
        return 0;
    }

    cout << "Enter page reference string: ";

    for (int i = 0; i < n; i++)
    {
        cin >> pages[i];

        if (pages[i] < 0)
        {
            cout << "Invalid page number.\n";
            return 0;
        }
    }

    cout << "Enter number of frames: ";
    cin >> cap;

    if (cap < 1 || cap > 20)
    {
        cout << "Invalid number of frames.\n";
        return 0;
    }

    VirtualMemory vm(pages, n, cap);

    cout << "\n1. FIFO";
    cout << "\n2. LRU";
    cout << "\n3. Optimal";
    cout << "\n4. Compare All Algorithms";

    cout << "\nEnter your choice: ";
    cin >> choice;

    switch (choice)
    {
        case 1:
            vm.run(1, "FIFO");
            break;

        case 2:
            vm.run(2, "LRU");
            break;

        case 3:
            vm.run(3, "Optimal");
            break;

        case 4:
            vm.run(1, "FIFO");
            vm.run(2, "LRU");
            vm.run(3, "Optimal");
            break;

        default:
            cout << "Invalid choice.\n";
    }

    return 0;
}
