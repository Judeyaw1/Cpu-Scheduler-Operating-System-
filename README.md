### command to run coproject "./cpu_scheduler" ###
# CPU Scheduler Simulator

A comprehensive CPU scheduling algorithm simulator that demonstrates and compares different process scheduling strategies used in operating systems. This project implements multiple scheduling algorithms and provides detailed performance metrics to help understand the trade-offs between different scheduling approaches.

## Features

- **Multiple Scheduling Algorithms**: Supports four different CPU scheduling algorithms
- **Performance Metrics**: Calculates waiting time, turnaround time, response time, and CPU utilization
- **Interactive Simulation**: Step-by-step verbose output option for detailed analysis
- **Multi-CPU Support**: Simulate scheduling across multiple CPUs
- **Context Switch Cost**: Accounts for context switching overhead in simulations

## Supported Scheduling Algorithms

### 1. Round Robin (RR)
- **Description**: Time-sliced scheduling where each process gets a fixed time quantum
- **Characteristics**: 
  - Fair scheduling - all processes get equal CPU time
  - Prevents starvation
  - Good for time-sharing systems
- **Parameters**: Time quantum

### 2. Priority Scheduling
- **Description**: Schedules processes based on priority (lower number = higher priority)
- **Characteristics**:
  - Supports both preemptive and non-preemptive modes
  - Higher priority processes run first
  - Can lead to starvation of low-priority processes
- **Parameters**: Preemptive mode (Yes/No)

### 3. Multi-Level Queue (MLQ)
- **Description**: Multiple ready queues with different priority levels
- **Characteristics**:
  - Processes are assigned to specific queues based on their type
  - Higher priority queues are checked first
  - No movement between queues
- **Parameters**: Number of queues

### 4. Multi-Level Feedback Queue (MLFQ)
- **Description**: Multiple queues with different time quanta; processes can move between queues
- **Characteristics**:
  - Processes start in the highest priority queue
  - If a process doesn't complete within its quantum, it moves to a lower priority queue
  - Balances response time and throughput
- **Parameters**: Number of levels and time quanta for each level

## Requirements

- **Compiler**: GCC or Clang with C++14 support
- **Operating System**: Linux, macOS, or Windows (with appropriate compiler)

## Compilation

Compile the project using:

```bash
g++ -std=c++14 -o cpu_scheduler cpu_scheduler.cpp -Wall
```

Or using clang:

```bash
clang++ -std=c++14 -o cpu_scheduler cpu_scheduler.cpp -Wall
```

## Usage

Run the compiled executable:

```bash
./cpu_scheduler
```

The program will guide you through an interactive session:

1. **Enter process information**:
   - Number of processes
   - For each process: PID, Arrival Time, Burst Time, Priority

2. **Choose scheduling algorithm**:
   - Enter `1` for Round Robin
   - Enter `2` for Priority Scheduling
   - Enter `3` for Multi-Level Queue
   - Enter `4` for Multi-Level Feedback Queue

3. **Configure algorithm parameters**:
   - **RR**: Time quantum
   - **Priority**: Preemptive mode (0 = No, 1 = Yes)
   - **MLQ**: Number of queues
   - **MLFQ**: Number of levels and time quanta for each level

4. **Set simulation parameters**:
   - Number of CPUs (default: 1)
   - Verbose output (0 = No, 1 = Yes)

5. **View results**: The simulation will display performance metrics

## Example Usage

### Example 1: Round Robin Scheduling

```
Enter number of processes: 3
Process 1 - PID: 1
Arrival time: 0
Burst time: 5
Priority: 1
Process 2 - PID: 2
Arrival time: 1
Burst time: 3
Priority: 2
Process 3 - PID: 3
Arrival time: 2
Burst time: 4
Priority: 3
Choose scheduling algorithm:
1) RR
2) Priority (preemptive)
3) MLQ
4) MLFQ
Choice: 1
Enter time quantum: 2
Enter number of CPUs (default 1): 1
Verbose output? ( No / Yes ): 1
```

### Example 2: Priority Scheduling (Preemptive)

```
Choose scheduling algorithm: 2
Preemptive? (No / Yes): 1
Enter number of CPUs (default 1): 1
Verbose output? ( No / Yes ): 0
```

## Performance Metrics

The simulator calculates the following metrics:

- **Average Waiting Time**: Average time processes spend waiting in the ready queue
- **Average Turnaround Time**: Average time from process arrival to completion
- **Average Response Time**: Average time from process arrival to first CPU execution
- **CPU Utilization**: Percentage of time the CPU was actively executing processes

## Project Structure

```
OSproject/
├── cpu_scheduler.h      # Header file with scheduler implementations
├── cpu_scheduler.cpp    # Main program and user interface
└── README.md            # This file
```

### Key Components

- **Process**: Structure representing a process with all scheduling attributes
- **SchedulerBase**: Abstract base class for all schedulers
- **RRScheduler**: Round Robin implementation
- **PriorityScheduler**: Priority-based scheduling implementation
- **MLQScheduler**: Multi-Level Queue implementation
- **MLFQScheduler**: Multi-Level Feedback Queue implementation
- **Simulation**: Simulation engine that runs the scheduling algorithms

## How It Works

1. **Process Input**: User provides process details (PID, arrival time, burst time, priority)
2. **Algorithm Selection**: User chooses a scheduling algorithm and configures its parameters
3. **Simulation**: The simulation engine:
   - Adds processes to the ready queue as they arrive
   - Uses the selected scheduler to determine which process runs next
   - Tracks CPU usage, waiting times, and context switches
   - Updates process states at each time unit
4. **Results**: Calculates and displays performance metrics

## Input Flow and Code Execution

##########################################################################
Here's a detailed breakdown of how each input affects the code execution: VERY IMPORTANT SECTION ⬇︎
##########################################################################

### 1. Process Information Input (Lines 13-28)

**Inputs:**
- `n` (number of processes)
- For each process: `pid`, `arrival`, `burst`, `priority`

**What happens:**
- Creates a `vector<Process>` to store all processes
- Each process is created with the `Process` constructor:
  - `pid`: Unique identifier for the process
  - `arrival_time`: When the process arrives in the system (used to add it to ready queue)
  - `burst_time`: Total CPU time needed (also stored as `remaining_time`)
  - `priority`: Used by Priority, MLQ, and MLFQ schedulers (lower = higher priority)

**Code flow:**
```cpp
Process(int p, int a, int b, int prio)
: pid(p), arrival_time(a), burst_time(b),
  remaining_time(b), priority(prio), ...
```
- These values are stored in the `Process` struct and used throughout the simulation

### 2. Algorithm Choice (Lines 30-78)

**Input:** `choice` (1-4)

**What happens:**
- Based on the choice, creates a specific scheduler object:
  - **Choice 1 (RR)**: 
    - Prompts for `time quantum` → Creates `RRScheduler(q)`
    - Quantum determines how long each process runs before being preempted
  - **Choice 2 (Priority)**:
    - Prompts for `preemptive` (0/1) → Creates `PriorityScheduler(preemptive != 0)`
    - If preemptive=1: Higher priority processes can interrupt running processes
    - If preemptive=0: Processes run to completion once started
  - **Choice 3 (MLQ)**:
    - Prompts for `number of queues` → Creates `MLQScheduler(k)`
    - Processes are assigned to queues based on their `queue_level` (defaults to 0)
  - **Choice 4 (MLFQ)**:
    - Prompts for `number of levels` and `quanta for each level` → Creates `MLFQScheduler(quanta)`
    - Each level has a different time quantum; processes move down levels if they don't finish

**Code flow:**
- The scheduler is stored as a `unique_ptr<SchedulerBase>` (polymorphism)
- This scheduler object will be used by the `Simulation` class to decide which process runs next

### 3. Number of CPUs (Lines 80-87)

**Input:** `cpus` (defaults to 1 if invalid input)

**What happens:**
- Currently, the code accepts this input but the simulation engine uses it as `ctx_cost` (context switch cost)
- **Note:** The actual multi-CPU implementation is not fully utilized in the current code
- The value is passed to `Simulation` constructor but mainly affects context switching overhead

**Code flow:**
```cpp
Simulation sim(std::move(scheduler), cpus);
// cpus is stored as ctx_cost in Simulation class
```

### 4. Verbose Output (Lines 92-94)

**Input:** `verbose` (0 = No, 1 = Yes)

**What happens:**
- Controls whether detailed step-by-step output is shown during simulation
- If `verbose = 1`: Shows each time step with current CPU process and ready queue
- If `verbose = 0`: Only shows final results

**Code flow:**
```cpp
auto result = sim.run(verbose != 0);
// Inside Simulation::run(), if verbose is true:
if (verbose) {
    cout << "Time " << time << " | CPU: P" << current->pid << " | Ready: [...]\n";
}
```

### 5. Simulation Execution (Inside `Simulation::run()`)

**How inputs are used during simulation:**

1. **Process Arrival (Lines 255-260)**:
   - At each time step, checks if `processes[i]->arrival_time <= time`
   - If true, adds process to scheduler's ready queue via `scheduler->add_process()`
   - **Your input `arrival_time` determines when each process enters the system**

2. **Process Selection (Line 262)**:
   - Calls `scheduler->get_next_process(time)` 
   - The scheduler uses your inputs to decide:
     - **RR**: Uses `time quantum` to rotate processes
     - **Priority**: Uses `priority` values and `preemptive` flag
     - **MLQ**: Uses `queue_level` and number of queues
     - **MLFQ**: Uses level quanta and moves processes between levels

3. **CPU Execution (Lines 267-285)**:
   - Decrements `remaining_time` (starts from your `burst_time` input)
   - Calculates `response_time` = first time process runs - `arrival_time`
   - Increments `waiting_time` for all other ready processes
   - When `remaining_time` reaches 0, sets `finish_time`

4. **Metrics Calculation (Lines 315-330)**:
   - **Turnaround Time** = `finish_time - arrival_time` (uses your arrival/burst inputs)
   - **Waiting Time** = accumulated waiting time (affected by scheduling algorithm)
   - **Response Time** = `start_time - arrival_time` (uses your arrival input)
   - **CPU Utilization** = `cpu_busy / end_time` (affected by all inputs)

### Summary: Input → Code → Output

```
Your Inputs:
├── Process Data (PID, arrival, burst, priority)
│   └──→ Creates Process objects → Used in simulation loop
├── Algorithm Choice + Parameters
│   └──→ Creates specific Scheduler → Determines process selection logic
├── Number of CPUs
│   └──→ Passed to Simulation → Affects context switch cost
└── Verbose Flag
    └──→ Passed to sim.run() → Controls output detail level

Simulation Loop:
├── Uses arrival_time → Adds processes at correct time
├── Uses scheduler → Selects next process based on algorithm
├── Uses burst_time → Tracks remaining work
├── Uses priority → Influences scheduling decisions
└── Tracks metrics → Calculates performance statistics

Output:
└──→ Average Waiting, Turnaround, Response Times, CPU Utilization
```

## Verbose Output

When verbose output is enabled, the simulator shows:
- Current time step
- Which process is running on the CPU
- Processes waiting in the ready queue
- Step-by-step execution flow

Example verbose output:
```
Time   0 | CPU: P1 | Ready: []
Time   1 | CPU: P1 | Ready: [P2]
Time   2 | CPU: P2 | Ready: [P1]
...
```

## Notes

- Priority values: Lower numbers indicate higher priority
- Context switch cost is accounted for when switching between different processes
- Processes are added to the ready queue when their arrival time is reached
- The simulation continues until all processes complete execution

## Educational Use

This project is ideal for:
- Understanding CPU scheduling concepts
- Comparing different scheduling algorithms
- Analyzing performance trade-offs
- Learning about operating system internals

## License

This project is provided for educational purposes.

