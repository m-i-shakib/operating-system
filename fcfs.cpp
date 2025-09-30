#include<bits/stdc++.h> 
using namespace std; 
struct Process { 
    int pid, arrival, burst, start, finish, waiting, turnaround; 
}; 
int main() { 
    int n; 
    cout << "Enter number of processes: "; 
    cin >> n; 
    vector<Process> p(n); 
    for (int i = 0; i < n; i++) { 
        p[i].pid = i + 1; 
        cout << "Enter arrival and burst time for process " << p[i].pid << ": "; 
        cin >> p[i].arrival >> p[i].burst; 
    } 
    sort(p.begin(), p.end(), [](Process a, Process b) { 
        return a.arrival < b.arrival; 
    }); 
    int time = 0; 
    for (int i = 0; i < n; i++) { 
        p[i].start = max(time, p[i].arrival); 
        p[i].finish = p[i].start + p[i].burst; 
        p[i].turnaround = p[i].finish - p[i].arrival; 
        p[i].waiting = p[i].turnaround - p[i].burst; 
        time = p[i].finish; 
    } 
    float avg_tat = 0, avg_wt = 0, avg_rt = 0;
    for (const auto& proc : p) {
        avg_tat += proc.turnaround;
        avg_wt += proc.waiting;
        avg_rt += (proc.start - proc.arrival);
    }
    avg_tat /= n;
    avg_wt /= n;
    avg_rt /= n;
    cout << "\nPID\tWT\tTAT\tRT\n"; 
    for (const auto& proc : p) { 
        cout << proc.pid << '\t' 
             << proc.waiting << '\t' << proc.turnaround << '\t'
             << (proc.start - proc.arrival) << '\n'; 
    } 
    cout << fixed << setprecision(2);
    cout << "\nAverage Turnaround Time: " << avg_tat << endl;
    cout << "Average Waiting Time: " << avg_wt << endl;
    cout << "Average Response Time: " << avg_rt << endl;
    return 0; 
}
