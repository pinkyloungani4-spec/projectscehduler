#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

struct Process {
    int pid; // Process ID
    int at;  // Arrival Time
    int bt;  // Burst Time
    int pr;  // Priority
    int ct;  // Completion Time
    int tat; // Turnaround Time
    int wt;  // Waiting Time
};

// Print Gantt Chart
void printGantt(vector<int> &p, vector<int> &t) {
    cout << "\nGantt Chart:\n|";
    for (int x : p)
        cout << " P" << x << " |";
    cout << "\n";
    for (int x : t)
        cout << x << "\t";
    cout << "\n";
}

// Show optional TAT/WT and averages
void showStats(vector<Process> &p, string algoName) {
    char choice;
    cout << "\nDo you want to calculate Turnaround Time (TAT), Waiting Time (WT) and their averages for " 
         << algoName << "? (y/n): ";
    cin >> choice;
    if (choice == 'y' || choice == 'Y') {
        double totalTAT = 0, totalWT = 0;
        cout << "\nPID\tAT\tBT\tCT\tTAT\tWT\n";
        for (auto &x : p) { cout << x.pid << "\t" << x.at << "\t" << x.bt << "\t" 
                 << x.ct << "\t" << x.tat << "\t" << x.wt << "\n";
            totalTAT += x.tat;
            totalWT += x.wt;
        }
        double avgTAT = totalTAT / p.size();
        double avgWT = totalWT / p.size();
        cout << "\nAverage Turnaround Time = " << avgTAT << " (TAT = CT - AT)\n";
        cout << "Average Waiting Time = " << avgWT << " (WT = TAT - BT)\n";
    } else {
        cout << "\n" << algoName << " scheduling performed.\n";
    }
}

// FCFS Scheduling
void fcfs(vector<Process> p) {
    sort(p.begin(), p.end(), [](Process a, Process b){ return a.at < b.at; });

    int time = 0;
    vector<int> gp, gt;

    for (auto &x : p) {
        if (time < x.at) time = x.at;
        gp.push_back(x.pid);
        gt.push_back(time);
        time += x.bt;
        x.ct = time;
        x.tat = x.ct - x.at;
        x.wt = x.tat - x.bt;
    }
    gt.push_back(time);
    printGantt(gp, gt);
    showStats(p, "FCFS");
}
// SJF Non-Preemptive
void sjf(vector<Process> p) {
    int n = p.size(), completed = 0, time = 0;
    vector<bool> done(n, false);
    vector<int> gp, gt;

    while (completed < n) {
        int idx = -1, mn = 1e9;
        for (int i = 0; i < n; i++) {
            if (!done[i] && p[i].at <= time && p[i].bt < mn) {
                mn = p[i].bt;
                idx = i;
            }
        }
        if (idx == -1) { time++; continue; }
        gp.push_back(p[idx].pid);
        gt.push_back(time);
        time += p[idx].bt;
        p[idx].ct = time;
        p[idx].tat = p[idx].ct - p[idx].at;
        p[idx].wt = p[idx].tat - p[idx].bt;
        done[idx] = true;
        completed++;
    }
    gt.push_back(time);
    printGantt(gp, gt);
    showStats(p, "SJF Non-Preemptive");
}

// SJF Preemptive (SRTF)
void srtf(vector<Process> p) {
    int n = p.size(), completed = 0, time = 0, prev = -1;
    vector<int> rem(n), gp, gt;

    for (int i = 0; i < n; i++) rem[i] = p[i].bt;
 while (completed < n) {
        int idx = -1, mn = 1e9;
        for (int i = 0; i < n; i++) {
            if (p[i].at <= time && rem[i] > 0 && rem[i] < mn) {
                mn = rem[i];
                idx = i;
            }
        }
        if (idx == -1) { time++; continue; }

        if (prev != idx) { // Gantt chart change
            gp.push_back(p[idx].pid);
            gt.push_back(time);
            prev = idx;
        }

        rem[idx]--;
        time++;

        if (rem[idx] == 0) {
            completed++;
            p[idx].ct = time;
            p[idx].tat = p[idx].ct - p[idx].at;
            p[idx].wt = p[idx].tat - p[idx].bt;
        }
    }
    gt.push_back(time);
    printGantt(gp, gt);
    showStats(p, "SJF Preemptive (SRTF)");
}

// Priority Non-Preemptive
void priority(vector<Process> p) {
    int n = p.size(), completed = 0, time = 0;
    vector<bool> done(n, false);
vector<int> gp, gt;

    while (completed < n) {
        int idx = -1, mx = 1e9;
        for (int i = 0; i < n; i++) {
            if (!done[i] && p[i].at <= time && p[i].pr < mx) {
                mx = p[i].pr;
                idx = i;
            }
        }
        if (idx == -1) { time++; continue; }

        gp.push_back(p[idx].pid);
        gt.push_back(time);
        time += p[idx].bt;
        p[idx].ct = time;
        p[idx].tat = p[idx].ct - p[idx].at;
        p[idx].wt = p[idx].tat - p[idx].bt;
        done[idx] = true;
        completed++;
    }
    gt.push_back(time);
    printGantt(gp, gt);
    showStats(p, "Priority Non-Preemptive");
}

// Round Robin with proper arrival time handling and idle periods as P0
void roundRobin(vector<Process> p, int tq) {
    int n = p.size(), time = 0, completed = 0;
    vector<int> rem(n), gp, gt;
    vector<bool> done(n, false);

    for (int i = 0; i < n; i++) rem[i] = p[i].bt;

    while (completed < n) {
 bool executed = false;

        for (int i = 0; i < n; i++) {
            if (p[i].at <= time && rem[i] > 0) {
                executed = true;
                gp.push_back(p[i].pid);
                gt.push_back(time);

                if (rem[i] > tq) {
                    time += tq;
                    rem[i] -= tq;
                } else {
                    time += rem[i];
                    rem[i] = 0;
                    p[i].ct = time;
                    p[i].tat = p[i].ct - p[i].at;
                    p[i].wt = p[i].tat - p[i].bt;
                    done[i] = true;
                    completed++;
                }
            }
        }

        if (!executed) { // CPU idle
            gp.push_back(0);
            gt.push_back(time);
            time++;
        }
    }

    gt.push_back(time);
    printGantt(gp, gt);
    showStats(p, "Round Robin");
} // Main
int main() {
    int n, choice, tq;
    cout << "Enter number of processes: ";
    cin >> n;

    vector<Process> p(n);
    for (int i = 0; i < n; i++) {
        p[i].pid = i + 1;
        cout << "Enter Arrival Time, Burst Time, Priority for P" << i + 1 << ": ";
        cin >> p[i].at >> p[i].bt >> p[i].pr;
    }

    cout << "\n1.FCFS\n2.SJF (Non-Preemptive)\n3.SJF (Preemptive - SRTF)\n4.Priority (Non-Preemptive)\n5.Round Robin\nChoice: ";
    cin >> choice;

    if (choice == 1) fcfs(p);
    else if (choice == 2) sjf(p);
    else if (choice == 3) srtf(p);
    else if (choice == 4) priority(p);
    else if (choice == 5) {
        cout << "Enter Time Quantum: ";
        cin >> tq;
        roundRobin(p, tq);
    } else cout << "Invalid choice\n";

    return 0;
}
