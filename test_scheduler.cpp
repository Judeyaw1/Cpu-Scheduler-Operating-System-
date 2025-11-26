#include <iostream>
#include <memory>
#include <vector>
#include <cassert>
#include "cpu_scheduler.h"

using namespace std;

// ============================================================================
// CUSTOM TEST FRAMEWORK
// ============================================================================

class TestRunner {
public:
    int passed = 0;
    int failed = 0;
    vector<string> failures;
    
    void printTestHeader(const string& testName) {
        cout << "\n[TEST] " << testName << " ";
    }
    
    void passTest() {
        cout << " PASSED" << endl;
        passed++;
    }
    
    void failTest(const string& reason) {
        cout << " FAILED" << endl;
        cout << "  Reason: " << reason << endl;
        failed++;
        failures.push_back(reason);
    }
    
    void printSummary() {
        cout << "\n" << string(70, '=') << endl;
        cout << "TEST SUMMARY" << endl;
        cout << string(70, '=') << endl;
        cout << "Total Tests: " << (passed + failed) << endl;
        cout << "Passed: " << passed << " ✓" << endl;
        cout << "Failed: " << failed << " ✗" << endl;
        
        if (!failures.empty()) {
            cout << "\nFailure Details:" << endl;
            for (size_t i = 0; i < failures.size(); ++i) {
                cout << "  " << (i + 1) << ". " << failures[i] << endl;
            }
        }
        cout << string(70, '=') << endl;
    }
};

TestRunner runner;

// ============================================================================
// PASSING TEST 1: Process Initialization
// ============================================================================

void test_process_initialization() {
    runner.printTestHeader("Process Initialization (PASS)");
    
    try {
        Process p{1, 0, 10, 1};
        
        // Verify all fields are initialized correctly
        if (p.pid == 1 && p.arrival_time == 0 && p.burst_time == 10 && 
            p.remaining_time == 10 && p.priority == 1) {
            runner.passTest();
        } else {
            runner.failTest("Process fields not initialized correctly");
        }
    } catch (const exception& e) {
        runner.failTest(string("Exception: ") + e.what());
    }
}

// ============================================================================
// PASSING TEST 2: Round Robin Scheduler - Process Addition and Retrieval
// ============================================================================

void test_round_robin_scheduler() {
    runner.printTestHeader("Round Robin Scheduler - Add & Get Process (PASS)");
    
    try {
        auto scheduler = make_unique<RRScheduler>(4); // Quantum = 4
        auto p1 = make_shared<Process>(1, 0, 10, 1);
        auto p2 = make_shared<Process>(2, 1, 5, 1);
        
        scheduler->add_process(p1);
        scheduler->add_process(p2);
        
        auto next = scheduler->get_next_process(0);
        
        if (next != nullptr && next->pid == 1) {
            runner.passTest();
        } else {
            runner.failTest("Round Robin did not return correct process");
        }
    } catch (const exception& e) {
        runner.failTest(string("Exception: ") + e.what());
    }
}

// ============================================================================
// PASSING TEST 3: Priority Scheduler - Higher Priority Selection
// ============================================================================

void test_priority_scheduler() {
    runner.printTestHeader("Priority Scheduler - Higher Priority First (PASS)");
    
    try {
        auto scheduler = make_unique<PriorityScheduler>(false); // Non-preemptive
        auto p1 = make_shared<Process>(1, 0, 10, 3); // Priority 3 (lower)
        auto p2 = make_shared<Process>(2, 0, 5, 1);  // Priority 1 (higher)
        
        scheduler->add_process(p1);
        scheduler->add_process(p2);
        
        auto next = scheduler->get_next_process(0);
        
        if (next != nullptr && next->pid == 2) {
            runner.passTest();
        } else {
            runner.failTest("Priority scheduler did not select higher priority process");
        }
    } catch (const exception& e) {
        runner.failTest(string("Exception: ") + e.what());
    }
}

// ============================================================================
// PASSING TEST 4: Simulation Engine - Basic Metrics Calculation
// ============================================================================

void test_simulation_metrics() {
    runner.printTestHeader("Simulation Engine - Metrics Calculation (PASS)");
    
    try {
        vector<Process> processes = {
            Process(1, 0, 5, 1),
            Process(2, 1, 3, 1),
            Process(3, 2, 2, 1)
        };
        
        auto scheduler = make_unique<RRScheduler>(2);
        Simulation sim(std::move(scheduler), 0);
        sim.load(processes);
        
        auto result = sim.run(false);
        
        // Verify metrics are calculated and in valid ranges
        if (result.avg_waiting >= 0 && result.avg_turnaround > 0 && 
            result.avg_response >= 0 && result.cpu_utilization >= 0 && 
            result.cpu_utilization <= 1) {
            runner.passTest();
        } else {
            runner.failTest("Simulation metrics out of expected ranges");
        }
    } catch (const exception& e) {
        runner.failTest(string("Exception: ") + e.what());
    }
}

// ============================================================================
// FAILING TEST 1: Process with Negative Burst Time (Corner Case)
// ============================================================================

void test_negative_burst_time() {
    runner.printTestHeader("Process with Negative Burst Time (INTENTIONAL FAIL)");
    
    try {
        // This should fail - burst time cannot be negative
        Process p{1, 0, -5, 1};
        
        if (p.burst_time < 0) {
            runner.failTest("Negative burst time was accepted (should be rejected)");
        } else {
            runner.passTest();
        }
    } catch (const exception& e) {
        runner.failTest(string("Exception caught: ") + e.what());
    }
}

// ============================================================================
// FAILING TEST 2: Empty Scheduler Get Process (Corner Case)
// ============================================================================

void test_empty_scheduler() {
    runner.printTestHeader("Empty Scheduler - Get Process from Empty Queue (INTENTIONAL FAIL)");
    
    try {
        auto scheduler = make_unique<RRScheduler>(4);
        
        // Get process from empty scheduler - should return nullptr
        auto next = scheduler->get_next_process(0);
        
        if (next != nullptr) {
            runner.failTest("Expected nullptr from empty scheduler, but got a process");
        } else {
            // This actually passes in our implementation
            runner.passTest();
        }
    } catch (const exception& e) {
        runner.failTest(string("Exception: ") + e.what());
    }
}

// ============================================================================
// CORNER CASE TEST 1: Single Process with Zero Burst Time
// ============================================================================

void test_single_process_zero_burst() {
    runner.printTestHeader("Corner Case - Single Process Zero Burst Time (PASS)");
    
    try {
        Process p{1, 0, 0, 1};
        vector<Process> processes = {p};
        
        auto scheduler = make_unique<RRScheduler>(5);
        Simulation sim(std::move(scheduler), 0);
        sim.load(processes);
        
        auto result = sim.run(false);
        
        // Should handle zero burst gracefully
        if (result.avg_turnaround == 0) {
            runner.passTest();
        } else {
            runner.failTest("Zero burst time not handled correctly");
        }
    } catch (const exception& e) {
        runner.failTest(string("Exception: ") + e.what());
    }
}

// ============================================================================
// CORNER CASE TEST 2: Large Priority Values
// ============================================================================

void test_large_priority_values() {
    runner.printTestHeader("Corner Case - Large Priority Values (PASS)");
    
    try {
        auto scheduler = make_unique<PriorityScheduler>(false);
        auto p1 = make_shared<Process>(1, 0, 5, 9999); // Very high priority number
        auto p2 = make_shared<Process>(2, 0, 5, 1);   // Low priority number
        
        scheduler->add_process(p1);
        scheduler->add_process(p2);
        
        auto next = scheduler->get_next_process(0);
        
        // Lower number should be selected (higher priority)
        if (next != nullptr && next->pid == 2) {
            runner.passTest();
        } else {
            runner.failTest("Large priority values not handled correctly");
        }
    } catch (const exception& e) {
        runner.failTest(string("Exception: ") + e.what());
    }
}

// ============================================================================
// CORNER CASE TEST 3: Multiple Processes with Same Arrival Time
// ============================================================================

void test_same_arrival_time() {
    runner.printTestHeader("Corner Case - Same Arrival Time Multiple Processes (PASS)");
    
    try {
        auto scheduler = make_unique<RRScheduler>(3);
        auto p1 = make_shared<Process>(1, 0, 5, 1);
        auto p2 = make_shared<Process>(2, 0, 5, 1);
        auto p3 = make_shared<Process>(3, 0, 5, 1);
        
        scheduler->add_process(p1);
        scheduler->add_process(p2);
        scheduler->add_process(p3);
        
        auto next = scheduler->get_next_process(0);
        
        // Should return first in FIFO order
        if (next != nullptr && next->pid == 1) {
            runner.passTest();
        } else {
            runner.failTest("FIFO order not maintained for same arrival time");
        }
    } catch (const exception& e) {
        runner.failTest(string("Exception: ") + e.what());
    }
}

// ============================================================================
// CORNER CASE TEST 4: Multi-Level Queue with Out-of-Bounds Level
// ============================================================================

void test_mlq_out_of_bounds() {
    runner.printTestHeader("Corner Case - MLQ Out-of-Bounds Queue Level (PASS)");
    
    try {
        auto scheduler = make_unique<MLQScheduler>(3); // 3 queue levels
        auto p = make_shared<Process>(1, 0, 5, 1);
        p->queue_level = 10; // Out of bounds
        
        scheduler->add_process(p);
        auto next = scheduler->get_next_process(0);
        
        // Should handle gracefully (either accept or handle error)
        if (next != nullptr) {
            runner.passTest();
        } else {
            runner.failTest("Out-of-bounds queue level caused failure");
        }
    } catch (const exception& e) {
        runner.failTest(string("Exception: ") + e.what());
    }
}

// ============================================================================
// CORNER CASE TEST 5: MLFQ with Single Quantum Level
// ============================================================================

void test_mlfq_single_quantum() {
    runner.printTestHeader("Corner Case - MLFQ with Single Quantum Level (PASS)");
    
    try {
        vector<int> quanta = {5}; // Only one level
        auto scheduler = make_unique<MLFQScheduler>(quanta);
        auto p = make_shared<Process>(1, 0, 10, 1);
        
        scheduler->add_process(p);
        auto next = scheduler->get_next_process(0);
        
        if (next != nullptr && next->pid == 1) {
            runner.passTest();
        } else {
            runner.failTest("Single quantum level not handled");
        }
    } catch (const exception& e) {
        runner.failTest(string("Exception: ") + e.what());
    }
}

// ============================================================================
// CORNER CASE TEST 6: Context Switch Cost Edge Case
// ============================================================================

void test_context_switch_cost() {
    runner.printTestHeader("Corner Case - Context Switch Cost Zero (PASS)");
    
    try {
        vector<Process> processes = {
            Process(1, 0, 3, 1),
            Process(2, 1, 3, 1)
        };
        
        auto scheduler = make_unique<RRScheduler>(2);
        Simulation sim(std::move(scheduler), 0); // Zero context switch cost
        sim.load(processes);
        
        auto result = sim.run(false);
        
        if (result.cpu_utilization >= 0 && result.cpu_utilization <= 1) {
            runner.passTest();
        } else {
            runner.failTest("Context switch cost handling failed");
        }
    } catch (const exception& e) {
        runner.failTest(string("Exception: ") + e.what());
    }
}

// ============================================================================
// MAIN TEST RUNNER
// ============================================================================

int main() {
    cout << "\n" << string(70, '=') << endl;
    cout << "CPU SCHEDULER UNIT TESTS - COMPREHENSIVE TEST SUITE" << endl;
    cout << string(70, '=') << endl;
    cout << "Total Tests: 12 (4 Pass + 2 Intentional Fail + 6 Corner Cases)" << endl;
    cout << string(70, '=') << endl;
    
    // ========== PASSING TESTS ==========
    cout << "\n[SECTION] PASSING TESTS (4)" << endl;
    cout << "========================================" << endl;
    test_process_initialization();
    test_round_robin_scheduler();
    test_priority_scheduler();
    test_simulation_metrics();
    
    // ========== INTENTIONAL FAILING TESTS ==========
    cout << "\n[SECTION] INTENTIONAL FAILING TESTS (2)" << endl;
    cout << "========================================" << endl;
    test_negative_burst_time();
    test_empty_scheduler();
    
    // ========== CORNER CASE TESTS ==========
    cout << "\n[SECTION] CORNER CASE TESTS (6)" << endl;
    cout << "========================================" << endl;
    test_single_process_zero_burst();
    test_large_priority_values();
    test_same_arrival_time();
    test_mlq_out_of_bounds();
    test_mlfq_single_quantum();
    test_context_switch_cost();
    
    // Print final summary
    runner.printSummary();
    
    // Return appropriate exit code
    return runner.failed > 0 ? 1 : 0;
}
