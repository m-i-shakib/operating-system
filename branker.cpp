#include<bits/stdc++.h> 
using namespace std; 
bool isSafe(int n, int m, int alloc[][10], int max[][10], int avail[]) { 
    int need[10][10], finish[10] = {0}, safeSeq[10], work[10]; 
    for (int i = 0; i < m; i++) 
        work[i] = avail[i]; 
    for (int i = 0; i < n; i++) 
        for (int j = 0; j < m; j++) 
            need[i][j] = max[i][j] - alloc[i][j]; 
    int count = 0; 
    while (count < n) { 
        bool found = false; 
        for (int i = 0; i < n; i++) { 
            if (!finish[i]) { 
                bool possible = true; 
                for (int j = 0; j < m; j++) { 
                    if (need[i][j] > work[j]) { 
                        possible = false; 
                        break; 
                    } 
                } 
                if (possible) { 
                    for (int j = 0; j < m; j++) 
                        work[j] += alloc[i][j]; 
                    safeSeq[count++] = i; 
                    finish[i] = 1; 
                    found = true; 
               } 
            } 
        } 
        if (!found) { 
            cout << "System is not in a safe state.\n"; 
            return false; 
        } 
    } 
    cout << "System is in a safe state.\nSafe sequence: "; 
    for (int i = 0; i < n; i++) 
        cout << "P" << safeSeq[i] << (i < n - 1 ? " -> " : "\n"); 
    return true; 
} 
int main() { 
    int n, m; 
    int alloc[10][10], max[10][10], avail[10]; 
    cout << "Enter number of processes and resources: "; 
    cin >> n >> m; 
    cout << "Enter allocation matrix:\n"; 
    for (int i = 0; i < n; i++) 
        for (int j = 0; j < m; j++) 
            cin >> alloc[i][j]; 
    cout << "Enter maximum demand matrix:\n"; 
    for (int i = 0; i < n; i++) 
        for (int j = 0; j < m; j++) 
            cin >> max[i][j]; 
    cout << "Enter available resources: "; 
    for (int i = 0; i < m; i++) 
        cin >> avail[i]; 
    isSafe(n, m, alloc, max, avail); 
    return 0; 
} 