#include<bits/stdc++.h> 
using namespace std;
vector<int> process, memory;
int p_size, mem_size;
void FirstFit() {
    cout << "\n--- First Fit ---\n";
    vector<bool> used(mem_size, false);
    for (int i = 0; i < p_size; i++) {
        bool allocated = false;
        for (int j = 0; j < mem_size; j++) {
            if (!used[j] && process[i] <= memory[j]) {
                cout << "Process " << process[i] << " allocated to Memory " << memory[j] << endl;
                used[j] = true;
                allocated = true;
                break;
            }
        }
        if (!allocated)
            cout << "Process " << process[i] << " in Starvation" << endl;
    }
}
void BestFit() {
    cout << "\n--- Best Fit ---\n";
    vector<bool> used(mem_size, false);
    for (int i = 0; i < p_size; i++) {
        int bestIndex = -1;
        for (int j = 0; j < mem_size; j++) {
            if (!used[j] && process[i] <= memory[j]) {
                if (bestIndex == -1 || memory[j] < memory[bestIndex]) {
                    bestIndex = j;
                }
            }
        }
        if (bestIndex != -1) {
            cout << "Process " << process[i] << " allocated to Memory " << memory[bestIndex] << endl;
            used[bestIndex] = true;
        } else {
            cout << "Process " << process[i] << " in Starvation" << endl;
        }
    }
}
void WorstFit() {
    cout << "\n--- Worst Fit ---\n";
    vector<bool> used(mem_size, false);
    for (int i = 0; i < p_size; i++) {
        int worstIndex = -1;
        for (int j = 0; j < mem_size; j++) {
            if (!used[j] && process[i] <= memory[j]) {
                if (worstIndex == -1 || memory[j] > memory[worstIndex]) {
                    worstIndex = j;
                }
            }
        }
        if (worstIndex != -1) {
            cout << "Process " << process[i] << " allocated to Memory " << memory[worstIndex] << endl;
            used[worstIndex] = true;
        } else {
            cout << "Process " << process[i] << " in Starvation" << endl;
        }
    }
}
int main() {
    cout << "Enter number of processes and memory blocks: ";
    cin >> p_size >> mem_size;
    process.resize(p_size);
    memory.resize(mem_size);
    cout << "Enter process sizes:\n";
    for (int i = 0; i < p_size; i++) {
        cin >> process[i];
    }
    cout << "Enter memory block sizes:\n";
    for (int i = 0; i < mem_size; i++) {
        cin >> memory[i];
    }
    FirstFit();
    BestFit();
    WorstFit();
    return 0;
}