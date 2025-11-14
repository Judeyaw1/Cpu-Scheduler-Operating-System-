#include <utility>
#include "cpu_scheduler.h"
#include <iostream>
#include <memory>
#include <vector>
#include <limits>

using namespace std;

int main() {
    vector<Process> processes;

    cout << "Enter number of processes: ";
    int n;
    cin >> n;

    for (int i = 0; i < n; i++) {
        int pid, arrival, burst, priority;
        cout << "Process " << i + 1 << " - PID: ";
        cin >> pid;
        cout << "Arrival time: ";
        cin >> arrival;
        cout << "Burst time: ";
        cin >> burst;
        cout << "Priority: ";
        cin >> priority;
        processes.emplace_back(pid, arrival, burst, priority);
    }

    cout << "Choose scheduling algorithm:\n";
    cout << "1) RR\n";
    cout << "2) Priority (preemptive)\n";
    cout << "3) MLQ\n";
    cout << "4) MLFQ\n";
    cout << "Choice: ";
    int choice;
    cin >> choice;

    unique_ptr<SchedulerBase> scheduler;

    switch(choice) {
        case 1: {
            cout << "Enter time quantum: ";
            int q;
            cin >> q;
            scheduler = make_unique<RRScheduler>(q);
            break;
        }
        case 2: {
            cout << "Preemptive? (No / Yes): ";
            int preemptive;
            cin >> preemptive;
            scheduler = make_unique<PriorityScheduler>(preemptive != 0);
            break;
        }
        case 3: {
            cout << "Enter number of queues: ";
            int k;
            cin >> k;
            scheduler = make_unique<MLQScheduler>(k);
            break;
        }
        case 4: {
            cout << "Enter number of levels: ";
            int m;
            cin >> m;
            vector<int> quanta(m);
            cout << "Enter quanta for each level separated by space: ";
            for (int i = 0; i < m; i++) {
                cin >> quanta[i];
            }
            scheduler = make_unique<MLFQScheduler>(quanta);
            break;
        }
        default:
            cout << "Invalid choice.\n";
            return 1;
    }

    cout << "Enter number of CPUs (default 1): ";
    int cpus;
    if (!(cin >> cpus)) {
        cpus = 1;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    if (cpus < 1) cpus = 1;

    Simulation sim(std::move(scheduler), cpus);
    sim.load(processes);

    cout << "Verbose output? ( No / Yes ): ";
    int verbose;
    cin >> verbose;

    auto result = sim.run(verbose != 0);

    cout << "\n=== RESULTS ===\n";
    cout << "Average Waiting Time:    " << result.avg_waiting << "\n";
    cout << "Average Turnaround Time: " << result.avg_turnaround << "\n";
    cout << "Average Response Time:   " << result.avg_response << "\n";
    cout << "CPU Utilization:         " << result.cpu_utilization * 100 << "%\n";

    return 0;
}
