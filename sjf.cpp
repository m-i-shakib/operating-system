#include<bits/stdc++.h> 
using namespace std; 
struct Process {
  int id, arrival, burst, start, finish, waiting, turnaround, response;
  bool completed = false;
};
int main() {
  int n, current_time = 0, completed = 0;
  cout << "Enter number of processes: ";
  cin >> n;
  vector<Process> p(n);
  for (int i = 0; i < n; i++) {
    p[i].id = i + 1;
    cout << "Enter arrival and burst time for process " << p[i].id << ": ";
    cin >> p[i].arrival >> p[i].burst;
  }
  while (completed < n) {
    int idx = -1;
    int min_burst = INT_MAX;
    for (int i = 0; i < n; i++) {
      if (!p[i].completed && p[i].arrival <= current_time && 
          p[i].burst < min_burst) {
        min_burst = p[i].burst;
        idx = i;
      }
    }
    if (idx != -1) {
      p[idx].start = current_time;
      p[idx].finish = current_time + p[idx].burst;
      p[idx].turnaround = p[idx].finish - p[idx].arrival;
      p[idx].waiting = p[idx].start - p[idx].arrival;
      p[idx].response = p[idx].waiting;
      p[idx].completed = true;
      current_time = p[idx].finish;
      completed++;
    } else {
      current_time++;
    }
  }
  float avg_waiting = 0, avg_turnaround = 0, avg_response = 0;
  for (const auto &proc : p) {
    avg_waiting += proc.waiting;
    avg_turnaround += proc.turnaround;
    avg_response += proc.response;
  }
  avg_waiting /= n;
  avg_turnaround /= n;
  avg_response /= n;
  cout << "\nPID\tWT\tTAT\tRT\n";
  for (const auto &proc : p) {
    cout << proc.id << "\t" << proc.waiting << "\t" 
         << proc.turnaround << "\t" << proc.response << "\n";
  }
  cout << "\nAverage Waiting Time: " << avg_waiting << endl;
  cout << "Average Turnaround Time: " << avg_turnaround << endl;
  cout << "Average Response Time: " << avg_response << endl;
  return 0;
}