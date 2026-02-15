#include <iostream>
#include <vector>
#include <queue>
#include <iomanip>
using namespace std;

struct Process {
    string name;
    int arrival;
    int burst;
    int remaining;
    int finish;
};

/* Printing Statistics */

void printStats(vector<Process> &p) {
    double totalTAT = 0;
    double totalNTAT = 0;

    cout << "\nProcess  AT  BT  FT  TAT  NTAT\n";

    for (int i = 0; i < p.size(); i++) {
        int tat = p[i].finish - p[i].arrival;
        double ntat = (double)tat / p[i].burst;

        totalTAT += tat;
        totalNTAT += ntat;

        cout << setw(7) << p[i].name
             << setw(4) << p[i].arrival
             << setw(4) << p[i].burst
             << setw(4) << p[i].finish
             << setw(5) << tat
             << setw(7) << fixed << setprecision(2) << ntat << endl;
    }

    cout << "\nAverage TAT: " << totalTAT / p.size() << endl;
    cout << "Average NTAT: " << totalNTAT / p.size() << endl;
}

/* FCFS Scheduling Algorithm */

void FCFS(vector<Process> p) {
    int time = 0;

    for (int i = 0; i < p.size(); i++) {
        if (time < p[i].arrival)
            time = p[i].arrival;

        time += p[i].burst;
        p[i].finish = time;
    }

    cout << "\n===== FCFS =====";
    printStats(p);
}

/* Round Robin Scheduling Algorithm */

void RoundRobin(vector<Process> p, int quantum) {
    queue<int> q;
    int time = 0;
    int completed = 0;
    int n = p.size();

    for (int i = 0; i < n; i++)
        p[i].remaining = p[i].burst;

    while (completed < n) {

        for (int i = 0; i < n; i++)
            if (p[i].arrival == time)
                q.push(i);

        if (!q.empty()) {
            int idx = q.front();
            q.pop();

            int run = (p[idx].remaining < quantum) ? p[idx].remaining : quantum;

            p[idx].remaining -= run;
            time += run;

            for (int i = 0; i < n; i++)
                if (p[i].arrival > time - run && p[i].arrival <= time)
                    q.push(i);

            if (p[idx].remaining > 0)
                q.push(idx);
            else {
                p[idx].finish = time;
                completed++;
            }
        }
        else
            time++;
    }

    cout << "\n===== Round Robin (Q=" << quantum << ") =====";
    printStats(p);
}

/* Shortest Job First Scheduling Algorithm */

void SJF(vector<Process> p) {
    int time = 0;
    int completed = 0;
    int n = p.size();
    vector<bool> done(n, false);

    while (completed < n) {

        int idx = -1;
        int minBurst = 999999;

        for (int i = 0; i < n; i++) {
            if (!done[i] && p[i].arrival <= time && p[i].burst < minBurst) {
                minBurst = p[i].burst;
                idx = i;
            }
        }

        if (idx != -1) {
            time += p[idx].burst;
            p[idx].finish = time;
            done[idx] = true;
            completed++;
        }
        else
            time++;
    }

    cout << "\n===== SJF =====";
    printStats(p);
}

/*Main Section */

int main() {

    vector<Process> processes;

    Process p1; p1.name="P1"; p1.arrival=0; p1.burst=5; p1.finish=0;
    Process p2; p2.name="P2"; p2.arrival=1; p2.burst=3; p2.finish=0;
    Process p3; p3.name="P3"; p3.arrival=2; p3.burst=8; p3.finish=0;
    Process p4; p4.name="P4"; p4.arrival=3; p4.burst=6; p4.finish=0;

    processes.push_back(p1);
    processes.push_back(p2);
    processes.push_back(p3);
    processes.push_back(p4);

    FCFS(processes);
    RoundRobin(processes, 2);
    SJF(processes);

    return 0;
}
