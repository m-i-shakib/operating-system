#include <bits/stdc++.h>
using namespace std;
vector<int> C_time, T_time, W_time, R_time;
float Completion_time (vector<int>& A_time, vector<int>& B_time, int n, int quantum) {
    vector<int> rem_time = B_time;
    vector<bool> started(n, false);
    vector<int> finish_time(n);
    int time = 0, complete = 0;
    queue<int> q;
    vector<bool> in_queue(n, false);
    for (int i = 0; i < n; ++i) {
        if (A_time[i] <= time && !in_queue[i]) {
            q.push(i);
            in_queue[i] = true;
        }
    }
    while (complete < n) {
        if (q.empty()) {
            time++;
            for (int i = 0; i < n; ++i) {
                if (A_time[i] <= time && !in_queue[i]) {
                    q.push(i);
                    in_queue[i] = true;
                }
            }
            continue;
        }
        int idx = q.front();
        q.pop();
        if (!started[idx]) {
            R_time[idx] = time - A_time[idx];
            started[idx] = true;
        }
        int exec_time = min(quantum, rem_time[idx]);
        time += exec_time;
        rem_time[idx] -= exec_time;
        for (int i = 0; i < n; ++i) {
            if (A_time[i] <= time && !in_queue[i] && rem_time[i] > 0) {
                q.push(i);
                in_queue[i] = true;
            }
        }
        if (rem_time[idx] == 0) {
            C_time[idx] = time;
            complete++;
        } else {
            q.push(idx);
            in_queue[idx] = true;
        }
    }
    int total = accumulate(C_time.begin(), C_time.end(), 0);
    return float(total) / n;
}
float Turnaround_time (vector<int> A_time, int n) {
    int sum = 0;
    for (int i = 0; i < n; ++i) {
        T_time[i] = C_time[i] - A_time[i];
        sum += T_time[i];
    }
    return float(sum) / n;
}
float Waiting_time (vector<int> B_time, int n) {
    int sum = 0;
    for (int i = 0; i < n; ++i) {
        W_time[i] = T_time[i] - B_time[i];
        sum += W_time[i];
    }
    return float(sum) / n;
}
float Response_time(int n) {
    int sum = 0;
    for (int i = 0; i < n; ++i) sum += R_time[i];
    return float(sum) / n;
}
int main() {
    int n;
    int quantum;
    cout << "Enter number of processes: ";
    cin >> n;
    vector<string> PID(n);
    vector<int> A_time(n), B_time(n);
    C_time.resize(n);
    T_time.resize(n);
    W_time.resize(n);
    R_time.resize(n, -1);
    cout << "Enter Process ID: ";
    for (int i = 0; i < n; ++i) cin >> PID[i];
    cout << "Enter Arrival Time: ";
    for (int i = 0; i < n; ++i) cin >> A_time[i];
    cout << "Enter Burst Time: ";
    for (int i = 0; i < n; ++i) cin >> B_time[i];
    cout << "Enter Time Quantum: ";
    cin >> quantum;
    float avg_ct = Completion_time(A_time, B_time, n, quantum);
    float avg_tat = Turnaround_time(A_time, n);
    float avg_wt = Waiting_time(B_time, n);
    float avg_rt = Response_time(n);
    cout << "\nProcess ID         :"; for (auto& id : PID) cout << id << " ";
    cout << "\nCompletion Time    :"; for (auto ct : C_time) cout << ct << " ";
    cout << "\nTurnaround Time    :"; for (auto t : T_time) cout << t << " ";
    cout << "\nWaiting Time       :"; for (auto w : W_time) cout << w << " ";
    cout << "\nResponse Time      :"; for (auto r : R_time) cout << r << " ";
    cout << "\n\nAverage Completion Time: " << avg_ct;
    cout << "\nAverage Turnaround Time: " << avg_tat;
    cout << "\nAverage Waiting Time   : " << avg_wt;
    cout << "\nAverage Response Time  : " << avg_rt << "\n";
    return 0;
}