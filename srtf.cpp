#include<bits/stdc++.h> 
using namespace std; 
struct Process { 
    int id, arrival, burst, remaining, completion, waiting, turnaround, response, start = -1; 
    bool done = false; 
}; 
int main() { 
    int n; 
    cout << "Enter number of processes: "; 
    cin >> n; 
    vector<Process> p(n); 
    for (int i = 0; i < n; i++) { 
        p[i].id = i + 1; 
        cout << "Enter arrival and burst time for P" << p[i].id << ": "; 
        cin >> p[i].arrival >> p[i].burst; 
        p[i].remaining = p[i].burst; 
    } 
    int time = 0, completed = 0, totalIdle = 0; 
    while (completed < n) { 
        int idx = -1; 
        int min_remain = INT_MAX; 
        for (int i = 0; i < n; i++) { 
            if (!p[i].done && p[i].arrival <= time && p[i].remaining < min_remain && p[i].remaining > 0) { 
                min_remain = p[i].remaining; 
                idx = i; 
            } 
        } 
        if (idx != -1) { 
            if (p[idx].start == -1) {
                p[idx].start = time;
                p[idx].response = p[idx].start - p[idx].arrival;
            }
            p[idx].remaining--; 
            if (p[idx].remaining == 0) { 
                p[idx].completion = time + 1; 
                p[idx].turnaround = p[idx].completion - p[idx].arrival; 
                p[idx].waiting = p[idx].turnaround - p[idx].burst; 
                p[idx].done = true; 
                completed++; 
            } 
        } else { 
            totalIdle++; 
        } 
        time++; 
    } 
    double avg_tat = 0, avg_wt = 0, avg_rt = 0;
    for (const auto& proc : p) {
        avg_tat += proc.turnaround;
        avg_wt += proc.waiting;
        avg_rt += proc.response;
    }
    avg_tat /= n;
    avg_wt /= n;
    avg_rt /= n;
    cout << "\nPID\tWT\tTAT\tRT\n"; 
    for (const auto& proc : p) { 
        cout << proc.id << '\t' << proc.waiting << '\t' << proc.turnaround 
             << '\t' << proc.response << '\n'; 
    } 
    cout << fixed << setprecision(2); 
    cout << "\nAverage Turnaround Time: " << avg_tat << endl;
    cout << "Average Waiting Time: " << avg_wt << endl;
    cout << "Average Response Time: " << avg_rt << endl;
    double totalTime = time; 
    double busyTime = totalTime - totalIdle; 
    return 0; 
}