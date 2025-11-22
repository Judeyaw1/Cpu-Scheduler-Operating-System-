# CPU Scheduler Unit Tests

## Overview

This directory contains comprehensive unit tests for the CPU Scheduler project using a **custom lightweight testing framework** implemented in pure C++ with no external dependencies. The framework provides essential testing functionality while maintaining simplicity and portability.

## Test Coverage

The unit test suite includes **30 test cases** organized into 7 test categories:

| Component | Test Cases | Coverage |
|-----------|-----------|----------|
| Process Model | 3 | Initialization, defaults, multiple processes |
| Round-Robin Scheduler | 5 | Process addition, quantum enforcement, empty queue, completion, FIFO order |
| Priority Scheduler | 5 | Priority ordering, preemption, non-preemptive mode, arrival order |
| Multi-Level Queue | 3 | Queue assignment, priority levels, bounds checking |
| Multi-Level Feedback Queue | 3 | Initial levels, queue management, quantum values |
| Simulation Engine | 6 | All schedulers, context switch costs, single process, metrics validation |
| Edge Cases | 5 | Single process, zero burst, gaps, priority variations |

## Building the Tests

### Prerequisites

- C++14 compatible compiler (GCC, Clang, or MSVC)
- No external dependencies required

### Build Steps

#### On Windows (PowerShell):

```powershell
# Navigate to project root
cd Cpu-Scheduler-Operating-System-

# Compile unit tests with cpu_scheduler.cpp
g++ -std=c++14 tests/unit_tests.cpp cpu_scheduler.cpp -o tests/unit_tests.exe

# Or using MSVC
cl /std:c++latest tests/unit_tests.cpp cpu_scheduler.cpp
```

#### On Linux/macOS:

```bash
# Navigate to project root
cd Cpu-Scheduler-Operating-System-

# Compile unit tests with cpu_scheduler.cpp
g++ -std=c++14 tests/unit_tests.cpp cpu_scheduler.cpp -o tests/unit_tests
```

## Running the Tests

### Method 1: Direct Execution (Recommended)

```bash
# Windows
tests/unit_tests.exe

# Linux/macOS
./tests/unit_tests
```

### Method 2: From Project Root

```bash
# Windows
.\tests\unit_tests.exe

# Linux/macOS
./tests/unit_tests
```

The test runner will display all test results with a detailed summary showing passed/failed counts and any failures.

## Test Fixtures

### 1. Process Model Tests
Tests the `Process` struct:
- Process constructor and field initialization
- Default values for fields (queue_level, start_time, finish_time, etc.)
- Multiple processes with different configurations

### 2. Round-Robin Scheduler Tests
Tests the Round-Robin scheduler:
- Process addition and queue management
- Quantum-based time slicing
- Empty queue handling
- Process completion detection
- FIFO ordering within queue

### 3. Priority Scheduler Tests
Tests the Priority scheduler:
- Priority-based process selection
- Preemptive mode with higher priority preemption
- Non-preemptive mode behavior
- Arrival time ordering for same priority
- Proper priority level comparison

### 4. Multi-Level Queue Tests
Tests the Multi-Level Queue scheduler:
- Process assignment to correct queue levels
- Priority enforcement across queue levels
- Boundary checking for invalid queue levels

### 5. Multi-Level Feedback Queue Tests
Tests the Multi-Level Feedback Queue scheduler:
- Initial queue level assignment
- Queue management and transitions
- Quantum configuration per level

### 6. Simulation Engine Tests
Tests the Simulation engine:
- Round-robin simulation with metrics
- Priority scheduling simulation
- Multi-level queue simulation
- Multi-level feedback queue simulation
- Context switching cost impact
- Single process special case

### 7. Edge Case Tests
Tests edge cases and boundary conditions:
- Single process scheduling
- Zero burst time handling
- Large arrival time gaps
- Processes with identical priorities
- Strict priority ordering

## Expected Output

A successful test run shows:

```
======================================================================
CPU SCHEDULER UNIT TESTS
======================================================================

[Process Model Tests]
Running: process_initialization ... PASS
Running: process_defaults ... PASS
Running: multiple_processes ... PASS

[Round Robin Scheduler Tests]
Running: rr_add_processes ... PASS
Running: rr_quantum_execution ... PASS
Running: rr_empty_queue ... PASS
Running: rr_process_completion ... PASS
Running: rr_fifo_order ... PASS

[Priority Scheduler Tests]
Running: priority_ordering ... PASS
Running: priority_non_preemptive ... PASS
Running: priority_preemption ... PASS
Running: priority_same_priority_arrival_order ... PASS
Running: priority_equal_priority_different_arrivals ... PASS

[Multi-Level Queue Tests]
Running: mlq_queue_assignment ... PASS
Running: mlq_priority_queues ... PASS
Running: mlq_out_of_bounds ... PASS

[Multi-Level Feedback Queue Tests]
Running: mlfq_initial_queue_level ... PASS
Running: mlfq_queue_management ... PASS
Running: mlfq_quantum_values ... PASS

[Simulation Engine Tests]
Running: simulation_basic_rr ... PASS
Running: simulation_priority ... PASS
Running: simulation_mlq ... PASS
Running: simulation_mlfq ... PASS
Running: simulation_single_process ... PASS
Running: simulation_context_switch_cost ... PASS

[Edge Case Tests]
Running: edge_single_process ... PASS
Running: edge_zero_burst ... PASS
Running: edge_large_arrival_gap ... PASS
Running: edge_same_priority ... PASS
Running: edge_strict_priority_order ... PASS

======================================================================
TEST RESULTS
======================================================================
Passed: 30
Failed: 0
Total:  30
======================================================================
```

## Troubleshooting

### Issue: Compilation fails with "cpu_scheduler.h not found"
**Solution**: Ensure you're compiling from the project root directory with correct relative paths, or adjust the include path accordingly.

### Issue: Undefined reference errors during linking
**Solution**: Make sure `cpu_scheduler.cpp` is included in the compilation command.

### Issue: Tests fail to run
**Solution**: Verify the executable has proper permissions and was built with the correct architecture.

### Issue: Some tests assert but don't fail
**Solution**: The custom framework continues execution for visibility. Check the final summary for actual pass/fail status.

## Key Test Patterns

The tests follow a simple and straightforward pattern:

```cpp
void test_component_feature() {
    // Arrange - Set up test data
    auto scheduler = make_unique<RRScheduler>(4);
    Process p{1, 0, 10, 1};
    
    // Act - Execute the code being tested
    scheduler->add_process(make_shared<Process>(p));
    auto next = scheduler->get_next_process(0);
    
    // Assert - Verify the results
    ASSERT_NE(next, nullptr);
    ASSERT_EQ(next->pid, 1);
}
```

## Custom Framework Assertions

The following assertions are available in the testing framework:

| Assertion | Purpose |
|-----------|---------|
| `ASSERT_EQ(a, b)` | Assert equality |
| `ASSERT_NE(a, b)` | Assert inequality |
| `ASSERT_GT(a, b)` | Assert greater than |
| `ASSERT_GE(a, b)` | Assert greater than or equal |
| `ASSERT_LT(a, b)` | Assert less than |
| `ASSERT_LE(a, b)` | Assert less than or equal |

All assertions immediately return from the test function upon failure for clear diagnostics.

## Coverage Analysis

The test suite provides comprehensive coverage of:
- ✅ All scheduler algorithm implementations
- ✅ Process model initialization and handling
- ✅ Simulation engine metrics calculation
- ✅ Edge cases and boundary conditions
- ✅ Empty queue scenarios
- ✅ Priority handling
- ✅ Context switching behavior

## Integration with CI/CD

The test suite can be easily integrated into continuous integration pipelines:

```yaml
# Example GitHub Actions integration
- name: Build and Run Unit Tests
  run: |
    cd Cpu-Scheduler-Operating-System-
    g++ -std=c++14 tests/unit_tests.cpp cpu_scheduler.cpp -o tests/unit_tests
    ./tests/unit_tests
```

Or with exit code checking:

```bash
./tests/unit_tests
if [ $? -eq 0 ]; then
    echo "All tests passed!"
else
    echo "Some tests failed!"
    exit 1
fi
```

## References

- [C++14 Standard](https://en.cppreference.com/w/cpp/14)
- [CPU Scheduling Algorithms](https://en.wikipedia.org/wiki/Scheduling_(computing))
- [Round Robin Scheduling](https://en.wikipedia.org/wiki/Round-robin_scheduling)
- [Priority Scheduling](https://en.wikipedia.org/wiki/Prioritization)

## Support

For issues or questions regarding the test framework:
1. Check the test output for specific failure reasons
2. Review the test source code in `unit_tests.cpp`
3. Consult Google Test documentation for assertion details
