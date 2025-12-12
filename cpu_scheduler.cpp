#include <utility>
#include "cpu_scheduler.h"
#include <iostream>
#include <memory>
#include <vector>
#include <limits>

using namespace std;

// Main function: CPU Scheduler Simulation Program
// This program simulates various CPU scheduling algorithms (RR, Priority, MLQ, MLFQ).
// It allows users to input processes, select a scheduling algorithm, and view performance metrics.
int main() {
    vector<Process> processes;

    cout << "Enter number of processes: ";
    int n;
    cin >> n;

    // Loop to collect process information from user input.
    // Each iteration reads PID, arrival time, burst time, and priority for one process.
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
            // Round Robin scheduling algorithm.
            // Prompts user to enter the time quantum value.
            // Creates an RRScheduler instance with the specified quantum.
            cout << "Enter time quantum: ";
            int q;
            cin >> q;
            scheduler = make_unique<RRScheduler>(q);
            break;
        }
        case 2: {
            // Priority scheduling algorithm with optional preemption.
            // User specifies whether preemption is enabled or disabled.
            // Creates a PriorityScheduler instance based on user preference.
            cout << "Preemptive? (1 = Yes, 0 = No): ";
            int preemptive;
            cin >> preemptive;
            scheduler = make_unique<PriorityScheduler>(preemptive != 0);
            break;
        }
        case 3: {
            // Multi-Level Queue scheduling algorithm.
            // User specifies the number of priority queues to use.
            // Creates an MLQScheduler instance configured with the queue count.
            cout << "Enter number of queues: ";
            int k;
            cin >> k;
            scheduler = make_unique<MLQScheduler>(k);
            break;
        }
        case 4: {
            // Multi-Level Feedback Queue scheduling algorithm.
            // User defines the number of feedback levels and their time quanta.
            // Creates an MLFQScheduler instance with the configured quantum values.
            cout << "Enter number of levels: ";
            int m;
            cin >> m;
            vector<int> quanta(m);
            cout << "Enter quanta for each level separated by space: ";
            // Loop to read time quantum values for each MLFQ level.
            for (int i = 0; i < m; i++) {
                cin >> quanta[i];
            }
            scheduler = make_unique<MLFQScheduler>(quanta);
            break;
        }
        default:
            // Handles invalid scheduling algorithm selection.
            // Displays error message and exits the program.
            // Returns error code 1 to indicate improper termination.
            cout << "Invalid choice.\n";
            return 1;
    }

    cout << "Enter number of CPUs (default 1): ";
    int cpus;
    // Check if CPU input is valid; if not, set default to 1 and clear input buffer.
    if (!(cin >> cpus)) {
        cpus = 1;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    // Ensure CPU count is at least 1.
    if (cpus < 1) cpus = 1;

    Simulation sim(std::move(scheduler), cpus);
    sim.load(processes);

    cout << "Verbose output? (1 = Yes, 0 = No): ";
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
