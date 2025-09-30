#include<bits/stdc++.h> 
using namespace std; 
struct Process { 
    int id, arrival, burst, priority, remaining, start = -1, finish, waiting, turnaround;
    bool done = false; 
}; 
int main() { 
    int n, completed = 0, current = 0; 
    cout << "Enter number of processes: "; 
    cin >> n; 
    vector<Process> p(n); 
    for (int i = 0; i < n; ++i) { 
        p[i].id = i + 1; 
        cout << "Enter arrival time, burst time, and priority (lower = higher priority) for P" << p[i].id << ": "; 
        cin >> p[i].arrival >> p[i].burst >> p[i].priority; 
        p[i].remaining = p[i].burst; 
    } 
    while (completed < n) { 
        int idx = -1; 
        int min_pri = INT_MAX; 

        for (int i = 0; i < n; ++i) { 
            if (!p[i].done && p[i].arrival <= current && p[i].priority < min_pri && p[i].remaining > 0) { 
                min_pri = p[i].priority; 
                idx = i; 
            } 
        } 
        if (idx != -1) { 
            if (p[idx].start == -1) 
                p[idx].start = current; 
            p[idx].remaining--; 
            current++; 

            if (p[idx].remaining == 0) { 
                p[idx].finish = current; 
                p[idx].turnaround = p[idx].finish - p[idx].arrival; 
                p[idx].waiting = p[idx].turnaround - p[idx].burst; 
                p[idx].done = true; 
                completed++; 
            } 
        } else { 
            current++; 
        } 
    } 
    float avg_waiting = 0, avg_turnaround = 0, avg_response = 0;
    for (const auto& proc : p) {
        avg_waiting += proc.waiting;
        avg_turnaround += proc.turnaround;
        avg_response += (proc.start - proc.arrival);
    }
    avg_waiting /= n;
    avg_turnaround /= n;
    avg_response /= n;
    cout << "\nPID\tPR\tWT\tTAT\tRT\n"; 
    for (const auto& proc : p) { 
        cout << proc.id << '\t' << proc.priority << '\t' 
             << proc.waiting << '\t' << proc.turnaround 
             << '\t' << (proc.start - proc.arrival) << '\n'; 
    } 
    cout << "\nAverage Waiting Time: " << avg_waiting << endl;
    cout << "Average Turnaround Time: " << avg_turnaround << endl;
    cout << "Average Response Time: " << avg_response << endl;
    return 0; 
}