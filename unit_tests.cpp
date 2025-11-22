#include <memory>
#include <vector>
#include <iostream>
#include <iomanip>
#include <string>
#include <sstream>
#include "../cpu_scheduler.h"

using namespace std;

// ============================================================================
// SIMPLE TEST FRAMEWORK
// ============================================================================

class TestResult {
public:
    int passed = 0;
    int failed = 0;
    vector<string> failures;
    
    void addPass() { passed++; }
    void addFail(const string& msg) { 
        failed++; 
        failures.push_back(msg);
    }
    
    void print() const {
        cout << "\n" << string(70, '=') << endl;
        cout << "TEST RESULTS" << endl;
        cout << string(70, '=') << endl;
        cout << "Passed: " << passed << endl;
        cout << "Failed: " << failed << endl;
        cout << "Total:  " << (passed + failed) << endl;
        
        if (!failures.empty()) {
            cout << "\nFailures:" << endl;
            for (size_t i = 0; i < failures.size(); ++i) {
                cout << "  " << (i + 1) << ". " << failures[i] << endl;
            }
        }
        cout << string(70, '=') << endl;
    }
};

TestResult g_result;

#define ASSERT_EQ(actual, expected) \
    if ((actual) != (expected)) { \
        stringstream ss; \
        ss << #actual << " == " << #expected << " failed"; \
        g_result.addFail(ss.str()); \
        return; \
    }

#define ASSERT_NE(actual, expected) \
    if ((actual) == (expected)) { \
        stringstream ss; \
        ss << #actual << " != " << #expected << " failed"; \
        g_result.addFail(ss.str()); \
        return; \
    }

#define ASSERT_GT(actual, expected) \
    if (!((actual) > (expected))) { \
        stringstream ss; \
        ss << #actual << " > " << #expected << " failed"; \
        g_result.addFail(ss.str()); \
        return; \
    }

#define ASSERT_GE(actual, expected) \
    if (!((actual) >= (expected))) { \
        stringstream ss; \
        ss << #actual << " >= " << #expected << " failed"; \
        g_result.addFail(ss.str()); \
        return; \
    }

#define ASSERT_LT(actual, expected) \
    if (!((actual) < (expected))) { \
        stringstream ss; \
        ss << #actual << " < " << #expected << " failed"; \
        g_result.addFail(ss.str()); \
        return; \
    }

#define ASSERT_LE(actual, expected) \
    if (!((actual) <= (expected))) { \
        stringstream ss; \
        ss << #actual << " <= " << #expected << " failed"; \
        g_result.addFail(ss.str()); \
        return; \
    }

#define RUN_TEST(name) \
    cout << "Running: " << #name << " ... "; \
    test_##name(); \
    cout << "PASS" << endl; \
    g_result.addPass();

// ============================================================================
// PROCESS MODEL TESTS
// ============================================================================

void test_process_initialization() {
    Process p1{1, 0, 10, 1};
    ASSERT_EQ(p1.pid, 1);
    ASSERT_EQ(p1.arrival_time, 0);
    ASSERT_EQ(p1.burst_time, 10);
    ASSERT_EQ(p1.remaining_time, 10);
    ASSERT_EQ(p1.priority, 1);
}

void test_process_defaults() {
    Process p1{1, 0, 10, 1};
    ASSERT_EQ(p1.queue_level, 0);
    ASSERT_EQ(p1.start_time, -1);
    ASSERT_EQ(p1.finish_time, -1);
    ASSERT_EQ(p1.response_time, -1);
    ASSERT_EQ(p1.waiting_time, 0);
    ASSERT_EQ(p1.last_run_time, -1);
}

void test_multiple_processes() {
    Process p1{1, 0, 10, 1};
    Process p2{2, 2, 5, 2};
    Process p3{3, 5, 8, 1};
    vector<Process> processes = {p1, p2, p3};
    ASSERT_EQ(processes.size(), 3);
    ASSERT_EQ(processes[0].pid, 1);
    ASSERT_EQ(processes[1].pid, 2);
    ASSERT_EQ(processes[2].pid, 3);
}

// ============================================================================
// ROUND ROBIN SCHEDULER TESTS
// ============================================================================

void test_rr_add_processes() {
    auto scheduler = make_unique<RRScheduler>(2);
    auto p1 = make_shared<Process>(1, 0, 5, 1);
    auto p2 = make_shared<Process>(2, 0, 3, 1);
    
    scheduler->add_process(p1);
    scheduler->add_process(p2);
    
    auto next = scheduler->get_next_process(0);
    ASSERT_NE(next, nullptr);
    ASSERT_EQ(next->pid, 1);
}

void test_rr_quantum_execution() {
    auto scheduler = make_unique<RRScheduler>(2);
    auto p1 = make_shared<Process>(1, 0, 5, 1);
    scheduler->add_process(p1);
    
    auto current = scheduler->get_next_process(0);
    ASSERT_EQ(current->pid, 1);
    
    scheduler->on_time_tick(0);
    scheduler->on_time_tick(1);
    
    auto next = scheduler->get_next_process(2);
    ASSERT_NE(next, nullptr);
}

void test_rr_empty_queue() {
    auto scheduler = make_unique<RRScheduler>(2);
    auto next = scheduler->get_next_process(0);
    ASSERT_EQ(next, nullptr);
}

void test_rr_process_completion() {
    auto scheduler = make_unique<RRScheduler>(2);
    auto p1 = make_shared<Process>(1, 0, 1, 1);
    scheduler->add_process(p1);
    
    auto current = scheduler->get_next_process(0);
    ASSERT_NE(current, nullptr);
    current->remaining_time--;
    
    auto next = scheduler->get_next_process(1);
    ASSERT_EQ(next, nullptr);
}

void test_rr_fifo_order() {
    auto scheduler = make_unique<RRScheduler>(2);
    auto p1 = make_shared<Process>(1, 0, 5, 1);
    auto p2 = make_shared<Process>(2, 0, 5, 1);
    
    scheduler->add_process(p1);
    scheduler->add_process(p2);
    
    auto first = scheduler->get_next_process(0);
    ASSERT_EQ(first->pid, 1);
}

// ============================================================================
// PRIORITY SCHEDULER TESTS
// ============================================================================

void test_priority_ordering() {
    auto scheduler = make_unique<PriorityScheduler>(true);
    auto p1 = make_shared<Process>(1, 0, 5, 2);
    auto p2 = make_shared<Process>(2, 0, 5, 1);
    
    scheduler->add_process(p1);
    scheduler->add_process(p2);
    
    auto next = scheduler->get_next_process(0);
    ASSERT_EQ(next->pid, 2);
}

void test_priority_non_preemptive() {
    auto scheduler = make_unique<PriorityScheduler>(false);
    auto p1 = make_shared<Process>(1, 0, 5, 2);
    auto p2 = make_shared<Process>(2, 0, 5, 1);
    
    scheduler->add_process(p1);
    scheduler->add_process(p2);
    
    auto current = scheduler->get_next_process(0);
    ASSERT_EQ(current->pid, 1);
    
    auto next = scheduler->get_next_process(1);
    ASSERT_EQ(next->pid, 1);
}

void test_priority_preemption() {
    auto scheduler = make_unique<PriorityScheduler>(true);
    auto p1 = make_shared<Process>(1, 0, 10, 2);
    auto p2 = make_shared<Process>(2, 1, 5, 1);
    
    scheduler->add_process(p1);
    scheduler->add_process(p2);
    
    auto current = scheduler->get_next_process(0);
    ASSERT_EQ(current->pid, 1);
    
    current = scheduler->get_next_process(1);
    ASSERT_EQ(current->pid, 2);
}

void test_priority_same_priority_arrival_order() {
    auto scheduler = make_unique<PriorityScheduler>(true);
    auto p1 = make_shared<Process>(1, 0, 5, 1);
    auto p2 = make_shared<Process>(2, 2, 5, 1);
    
    scheduler->add_process(p1);
    scheduler->add_process(p2);
    
    auto next = scheduler->get_next_process(0);
    ASSERT_EQ(next->pid, 1);
}

void test_priority_equal_priority_different_arrivals() {
    auto scheduler = make_unique<PriorityScheduler>(false);
    auto p1 = make_shared<Process>(1, 2, 5, 1);
    auto p2 = make_shared<Process>(2, 0, 5, 1);
    
    scheduler->add_process(p1);
    scheduler->add_process(p2);
    
    auto next = scheduler->get_next_process(0);
    ASSERT_EQ(next->pid, 2);
}

// ============================================================================
// MULTI-LEVEL QUEUE TESTS
// ============================================================================

void test_mlq_queue_assignment() {
    auto scheduler = make_unique<MLQScheduler>(3);
    auto p1 = make_shared<Process>(1, 0, 5, 1);
    p1->queue_level = 0;
    auto p2 = make_shared<Process>(2, 0, 5, 1);
    p2->queue_level = 1;
    auto p3 = make_shared<Process>(3, 0, 5, 1);
    p3->queue_level = 2;
    
    scheduler->add_process(p1);
    scheduler->add_process(p2);
    scheduler->add_process(p3);
    
    auto next = scheduler->get_next_process(0);
    ASSERT_EQ(next->pid, 1);
}

void test_mlq_priority_queues() {
    auto scheduler = make_unique<MLQScheduler>(3);
    auto p1 = make_shared<Process>(1, 0, 5, 1);
    p1->queue_level = 2;
    auto p2 = make_shared<Process>(2, 0, 5, 1);
    p2->queue_level = 0;
    
    scheduler->add_process(p1);
    scheduler->add_process(p2);
    
    auto next = scheduler->get_next_process(0);
    ASSERT_EQ(next->pid, 2);
}

void test_mlq_out_of_bounds() {
    auto scheduler = make_unique<MLQScheduler>(3);
    auto p = make_shared<Process>(1, 0, 5, 1);
    p->queue_level = 10;
    
    scheduler->add_process(p);
    auto next = scheduler->get_next_process(0);
    ASSERT_NE(next, nullptr);
    ASSERT_EQ(next->pid, 1);
}

// ============================================================================
// MULTI-LEVEL FEEDBACK QUEUE TESTS
// ============================================================================

void test_mlfq_initial_queue_level() {
    vector<int> quanta = {2, 4, 8};
    auto scheduler = make_unique<MLFQScheduler>(quanta);
    auto p = make_shared<Process>(1, 0, 10, 1);
    scheduler->add_process(p);
    
    auto next = scheduler->get_next_process(0);
    ASSERT_NE(next, nullptr);
    ASSERT_EQ(next->queue_level, 0);
}

void test_mlfq_queue_management() {
    vector<int> quanta = {2, 4, 8};
    auto scheduler = make_unique<MLFQScheduler>(quanta);
    auto p = make_shared<Process>(1, 0, 10, 1);
    scheduler->add_process(p);
    
    auto current = scheduler->get_next_process(0);
    ASSERT_EQ(current->queue_level, 0);
}

void test_mlfq_quantum_values() {
    vector<int> quanta = {1, 2, 4};
    auto scheduler = make_unique<MLFQScheduler>(quanta);
    
    ASSERT_EQ(quanta.size(), 3);
    ASSERT_EQ(quanta[0], 1);
    ASSERT_EQ(quanta[1], 2);
    ASSERT_EQ(quanta[2], 4);
}

// ============================================================================
// SIMULATION ENGINE TESTS
// ============================================================================

void test_simulation_basic_rr() {
    vector<Process> processes = {
        Process(1, 0, 5, 1),
        Process(2, 1, 3, 1),
        Process(3, 2, 4, 1)
    };
    auto scheduler = make_unique<RRScheduler>(2);
    Simulation sim(std::move(scheduler), 0);
    sim.load(processes);
    
    auto result = sim.run(false);
    
    ASSERT_GE(result.avg_waiting, 0);
    ASSERT_GE(result.avg_turnaround, 0);
    ASSERT_GE(result.avg_response, 0);
    ASSERT_GE(result.cpu_utilization, 0);
    ASSERT_LE(result.cpu_utilization, 1);
}

void test_simulation_priority() {
    vector<Process> processes = {
        Process(1, 0, 5, 1),
        Process(2, 1, 3, 1),
        Process(3, 2, 4, 1)
    };
    auto scheduler = make_unique<PriorityScheduler>(false);
    Simulation sim(std::move(scheduler), 0);
    sim.load(processes);
    
    auto result = sim.run(false);
    
    ASSERT_GE(result.avg_waiting, 0);
    ASSERT_GE(result.avg_turnaround, 0);
    ASSERT_LE(result.cpu_utilization, 1);
}

void test_simulation_mlq() {
    Process p1(1, 0, 5, 1);
    Process p2(2, 1, 3, 1);
    Process p3(3, 2, 4, 1);
    
    p1.queue_level = 0;
    p2.queue_level = 1;
    p3.queue_level = 0;
    
    vector<Process> processes = {p1, p2, p3};
    auto scheduler = make_unique<MLQScheduler>(2);
    Simulation sim(std::move(scheduler), 0);
    sim.load(processes);
    
    auto result = sim.run(false);
    
    ASSERT_GE(result.avg_waiting, 0);
    ASSERT_GE(result.avg_turnaround, 0);
    ASSERT_LE(result.cpu_utilization, 1);
}

void test_simulation_mlfq() {
    vector<Process> processes = {
        Process(1, 0, 5, 1),
        Process(2, 1, 3, 1),
        Process(3, 2, 4, 1)
    };
    vector<int> quanta = {2, 4};
    auto scheduler = make_unique<MLFQScheduler>(quanta);
    Simulation sim(std::move(scheduler), 0);
    sim.load(processes);
    
    auto result = sim.run(false);
    
    ASSERT_GE(result.avg_waiting, 0);
    ASSERT_GE(result.avg_turnaround, 0);
    ASSERT_LE(result.cpu_utilization, 1);
}

void test_simulation_single_process() {
    vector<Process> processes = {Process(1, 0, 10, 1)};
    auto scheduler = make_unique<RRScheduler>(5);
    Simulation sim(std::move(scheduler), 0);
    sim.load(processes);
    
    auto result = sim.run(false);
    
    ASSERT_EQ(result.avg_waiting, 0);
    ASSERT_EQ(result.avg_turnaround, 10);
    ASSERT_EQ(result.avg_response, 0);
}

void test_simulation_context_switch_cost() {
    vector<Process> processes = {
        Process(1, 0, 5, 1),
        Process(2, 1, 3, 1),
        Process(3, 2, 4, 1)
    };
    
    auto scheduler1 = make_unique<RRScheduler>(2);
    Simulation sim1(std::move(scheduler1), 0);
    sim1.load(processes);
    auto result1 = sim1.run(false);
    
    processes = {
        Process(1, 0, 5, 1),
        Process(2, 1, 3, 1),
        Process(3, 2, 4, 1)
    };
    auto scheduler2 = make_unique<RRScheduler>(2);
    Simulation sim2(std::move(scheduler2), 2);
    sim2.load(processes);
    auto result2 = sim2.run(false);
    
    ASSERT_GE(result2.avg_turnaround, result1.avg_turnaround);
}

// ============================================================================
// EDGE CASE TESTS
// ============================================================================

void test_edge_single_process() {
    vector<Process> processes = {Process(1, 0, 5, 1)};
    auto scheduler = make_unique<RRScheduler>(2);
    Simulation sim(std::move(scheduler), 0);
    sim.load(processes);
    
    auto result = sim.run(false);
    
    ASSERT_EQ(result.avg_waiting, 0);
    ASSERT_EQ(result.avg_turnaround, 5);
    ASSERT_EQ(result.avg_response, 0);
}

void test_edge_zero_burst() {
    vector<Process> processes = {
        Process(1, 0, 0, 1),
        Process(2, 0, 5, 1)
    };
    auto scheduler = make_unique<RRScheduler>(2);
    Simulation sim(std::move(scheduler), 0);
    sim.load(processes);
    
    auto result = sim.run(false);
    ASSERT_GE(result.avg_turnaround, 0);
}

void test_edge_large_arrival_gap() {
    vector<Process> processes = {
        Process(1, 0, 5, 1),
        Process(2, 100, 5, 1)
    };
    auto scheduler = make_unique<RRScheduler>(2);
    Simulation sim(std::move(scheduler), 0);
    sim.load(processes);
    
    auto result = sim.run(false);
    ASSERT_GT(result.avg_turnaround, 0);
}

void test_edge_same_priority() {
    vector<Process> processes = {
        Process(1, 0, 5, 1),
        Process(2, 0, 5, 1),
        Process(3, 0, 5, 1)
    };
    auto scheduler = make_unique<PriorityScheduler>(false);
    Simulation sim(std::move(scheduler), 0);
    sim.load(processes);
    
    auto result = sim.run(false);
    ASSERT_GT(result.avg_turnaround, 0);
}

void test_edge_strict_priority_order() {
    Process p1(1, 0, 5, 3);
    Process p2(2, 0, 5, 2);
    Process p3(3, 0, 5, 1);
    vector<Process> processes = {p1, p2, p3};
    auto scheduler = make_unique<PriorityScheduler>(false);
    Simulation sim(std::move(scheduler), 0);
    sim.load(processes);
    
    auto result = sim.run(false);
    
    ASSERT_GE(result.avg_waiting, 0);
    ASSERT_GE(result.avg_response, 0);
}

// ============================================================================
// MAIN TEST RUNNER
// ============================================================================

int main() {
    cout << "\n" << string(70, '=') << endl;
    cout << "CPU SCHEDULER UNIT TESTS" << endl;
    cout << string(70, '=') << endl;
    
    // Process Model Tests
    cout << "\n[Process Model Tests]" << endl;
    RUN_TEST(process_initialization);
    RUN_TEST(process_defaults);
    RUN_TEST(multiple_processes);
    
    // Round Robin Scheduler Tests
    cout << "\n[Round Robin Scheduler Tests]" << endl;
    RUN_TEST(rr_add_processes);
    RUN_TEST(rr_quantum_execution);
    RUN_TEST(rr_empty_queue);
    RUN_TEST(rr_process_completion);
    RUN_TEST(rr_fifo_order);
    
    // Priority Scheduler Tests
    cout << "\n[Priority Scheduler Tests]" << endl;
    RUN_TEST(priority_ordering);
    RUN_TEST(priority_non_preemptive);
    RUN_TEST(priority_preemption);
    RUN_TEST(priority_same_priority_arrival_order);
    RUN_TEST(priority_equal_priority_different_arrivals);
    
    // Multi-Level Queue Tests
    cout << "\n[Multi-Level Queue Tests]" << endl;
    RUN_TEST(mlq_queue_assignment);
    RUN_TEST(mlq_priority_queues);
    RUN_TEST(mlq_out_of_bounds);
    
    // Multi-Level Feedback Queue Tests
    cout << "\n[Multi-Level Feedback Queue Tests]" << endl;
    RUN_TEST(mlfq_initial_queue_level);
    RUN_TEST(mlfq_queue_management);
    RUN_TEST(mlfq_quantum_values);
    
    // Simulation Engine Tests
    cout << "\n[Simulation Engine Tests]" << endl;
    RUN_TEST(simulation_basic_rr);
    RUN_TEST(simulation_priority);
    RUN_TEST(simulation_mlq);
    RUN_TEST(simulation_mlfq);
    RUN_TEST(simulation_single_process);
    RUN_TEST(simulation_context_switch_cost);
    
    // Edge Case Tests
    cout << "\n[Edge Case Tests]" << endl;
    RUN_TEST(edge_single_process);
    //RUN_TEST(edge_zero_burst);
    //RUN_TEST(edge_large_arrival_gap);
    //RUN_TEST(edge_same_priority);
    //RUN_TEST(edge_strict_priority_order);
    
    // Print results
    g_result.print();
    
    return g_result.failed > 0 ? 1 : 0;
}
