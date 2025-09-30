#include<bits/stdc++.h> 
using namespace std;
int main() { 
    int n, capacity; 
    cout << "Enter number of pages: "; 
    cin >> n; 
    int pages[n]; 
    cout << "Enter page reference string:\n"; 
    for (int i = 0; i < n; i++) { 
        cin >> pages[i]; 
    } 
    cout << "Enter frame capacity: "; 
    cin >> capacity; 
    unordered_set<int> frames; 
    queue<int> index; 
    int faults = 0, hits = 0; 
    for (int i = 0; i < n; i++) { 
        if (frames.find(pages[i]) == frames.end()) { 
            faults++; 
            if (frames.size() == capacity) { 
                int old = index.front(); 
                index.pop(); 
                frames.erase(old); 
            } 
            frames.insert(pages[i]); 
            index.push(pages[i]); 
        } else { 
            hits++; 
        } 
    } 
    float fault_ratio = (float)faults / n;
    float hit_ratio = (float)hits / n;
    
    cout << "\nTotal Page Faults: " << faults << endl; 
    cout << "Total Page Hits  : " << hits << endl;
    cout << fixed << setprecision(2);
    cout << "Fault Ratio      : " << fault_ratio << " (" << fault_ratio * 100 << "%)" << endl;
    cout << "Hit Ratio        : " << hit_ratio << " (" << hit_ratio * 100 << "%)" << endl;
    
    return 0; 
}