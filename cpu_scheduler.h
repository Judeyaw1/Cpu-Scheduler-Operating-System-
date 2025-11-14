#ifndef CPU_SCHEDULER_H
#define CPU_SCHEDULER_H

#include <iostream>
#include <vector>
#include <memory>
#include <queue>
#include <deque>
#include <iomanip>
using namespace std;

/*────────────────────────────────────────
 PROCESS MODEL
 ────────────────────────────────────────*/
struct Process {
    int pid;
    int arrival_time;
    int burst_time;
    int remaining_time;
    int priority;
    int queue_level;
    
    int start_time;
    int finish_time;
    int response_time;
    int waiting_time;
    int last_run_time;
    
    Process(int p, int a, int b, int prio)
    : pid(p), arrival_time(a), burst_time(b),
    remaining_time(b), priority(prio),
    queue_level(0),
    start_time(-1), finish_time(-1),
    response_time(-1), waiting_time(0),
    last_run_time(-1) {}
};

/*────────────────────────────────────────
 ABSTRACT SCHEDULER BASE
 ────────────────────────────────────────*/
class SchedulerBase {
public:
    virtual ~SchedulerBase() {}
    
    virtual void add_process(shared_ptr<Process> p) = 0;
    virtual shared_ptr<Process> get_next_process(int current_time) = 0;
    virtual void on_time_tick(int current_time) {}
};

/*────────────────────────────────────────
 ROUND ROBIN SCHEDULER
 ────────────────────────────────────────*/
class RRScheduler : public SchedulerBase {
private:
    int quantum_;
    int quantum_left_;
    deque< shared_ptr<Process> > rq;
    shared_ptr<Process> current_;
    
public:
    RRScheduler(int q) : quantum_(q), quantum_left_(0), current_(nullptr) {}
    
    void add_process(shared_ptr<Process> p) override {
        rq.push_back(p);
    }
    
    shared_ptr<Process> get_next_process(int /*t*/) override {
        if (!current_ || current_->remaining_time <= 0 || quantum_left_ <= 0) {
            if (current_ && current_->remaining_time > 0)
                rq.push_back(current_);
            
            if (rq.empty()) {
                current_ = nullptr;
                return nullptr;
            }
            
            current_ = rq.front();
            rq.pop_front();
            quantum_left_ = quantum_;
        }
        return current_;
    }
    
    void on_time_tick(int) override {
        if (current_ && current_->remaining_time > 0)
            quantum_left_--;
    }
};

/*────────────────────────────────────────
 PRIORITY SCHEDULER
 ────────────────────────────────────────*/
class PriorityScheduler : public SchedulerBase {
private:
    bool preemptive_;
    shared_ptr<Process> current_;
    
    struct Compare {
        bool operator()(const shared_ptr<Process>& a, const shared_ptr<Process>& b) const {
            if (a->priority == b->priority)
                return a->arrival_time > b->arrival_time;
            return a->priority > b->priority;   // smaller = higher priority
        }
    };
    
    priority_queue<
    shared_ptr<Process>,
    vector<shared_ptr<Process>>,
    Compare
    > pq;
    
public:
    PriorityScheduler(bool pre) : preemptive_(pre), current_(nullptr) {}
    
    void add_process(shared_ptr<Process> p) override { pq.push(p); }
    
    shared_ptr<Process> get_next_process(int /*t*/) override {
        if (!preemptive_) {
            if (current_ && current_->remaining_time > 0)
                return current_;
        }
        
        if (!pq.empty()) {
            if (preemptive_ && current_ && current_->remaining_time > 0) {
                auto top = pq.top();
                if (current_->priority <= top->priority)
                    return current_;
                pq.push(current_);
            }
            current_ = pq.top();
            pq.pop();
            return current_;
        }
        
        current_ = nullptr;
        return nullptr;
    }
};

/*────────────────────────────────────────
 MULTI-LEVEL QUEUE (MLQ)
 ────────────────────────────────────────*/
class MLQScheduler : public SchedulerBase {
private:
    vector< deque< shared_ptr<Process> > > queues;
    shared_ptr<Process> current_;
    
public:
    MLQScheduler(int n) : queues(n), current_(nullptr) {}
    
    void add_process(shared_ptr<Process> p) override {
        int lvl = p->queue_level;
        if (lvl < 0) lvl = 0;
        if (lvl >= (int)queues.size()) lvl = queues.size() - 1;
        queues[lvl].push_back(p);
    }
    
    shared_ptr<Process> get_next_process(int /*t*/) override {
        if (current_ && current_->remaining_time > 0)
            return current_;
        
        for (auto& q : queues) {
            if (!q.empty()) {
                current_ = q.front();
                q.pop_front();
                return current_;
            }
        }
        current_ = nullptr;
        return nullptr;
    }
};

/*────────────────────────────────────────
 MULTI-LEVEL FEEDBACK QUEUE (MLFQ)
 ────────────────────────────────────────*/
class MLFQScheduler : public SchedulerBase {
private:
    vector<int> quanta;
    vector< deque< shared_ptr<Process> > > queues;
    shared_ptr<Process> current_;
    int quantum_left_;
    
public:
    MLFQScheduler(const vector<int>& qs)
    : quanta(qs), queues(qs.size()), current_(nullptr), quantum_left_(0) {}
    
    void add_process(shared_ptr<Process> p) override {
        p->queue_level = 0;       // top queue first
        queues[0].push_back(p);
    }
    
    shared_ptr<Process> get_next_process(int /*t*/) override {
        if (current_ && current_->remaining_time > 0 && quantum_left_ > 0)
            return current_;
        
        for (int lvl = 0; lvl < (int)queues.size(); lvl++) {
            if (!queues[lvl].empty()) {
                current_ = queues[lvl].front();
                queues[lvl].pop_front();
                quantum_left_ = quanta[lvl];
                current_->queue_level = lvl;
                return current_;
            }
        }
        current_ = nullptr;
        return nullptr;
    }
    
    void on_time_tick(int) override {
        if (!current_) return;
        
        quantum_left_--;
        if (quantum_left_ <= 0 && current_->remaining_time > 0) {
            int lvl = current_->queue_level;
            lvl = min(lvl + 1, (int)queues.size() - 1);
            current_->queue_level = lvl;
            queues[lvl].push_back(current_);
            current_ = nullptr;
        }
    }
};

/*────────────────────────────────────────
 SIMULATION ENGINE
 ────────────────────────────────────────*/
struct SimulationResult {
    double avg_waiting;
    double avg_turnaround;
    double avg_response;
    double cpu_utilization;
};

class Simulation {
private:
    unique_ptr<SchedulerBase> scheduler;
    int ctx_cost;
    vector< shared_ptr<Process> > processes;
    
public:
    Simulation(unique_ptr<SchedulerBase> s, int ctx)
    : scheduler(std::move(s)), ctx_cost(ctx) {}
    
    void load(const vector<Process>& p) {
        processes.clear();
        for (auto& x : p)
            processes.push_back(make_shared<Process>(x));
    }
    
    SimulationResult run(bool verbose) {
        int time = 0, finished = 0, n = processes.size();
        vector<bool> added(n, false);
        int cpu_busy = 0;
        int last_pid = -1;
        
        while (finished < n) {
            for (int i = 0; i < n; i++) {
                if (!added[i] && processes[i]->arrival_time <= time) {
                    scheduler->add_process(processes[i]);
                    added[i] = true;
                }
            }
            
            auto current = scheduler->get_next_process(time);
            
            if (current && last_pid != -1 && current->pid != last_pid)
                time += ctx_cost;
            
            if (current && current->remaining_time > 0) {
                if (current->start_time == -1) {
                    current->start_time = time;
                    current->response_time = time - current->arrival_time;
                }
                
                current->remaining_time--;
                cpu_busy++;
                
                for (auto& p : processes)
                    if (p->pid != current->pid &&
                        p->arrival_time <= time &&
                        p->remaining_time > 0)
                        p->waiting_time++;
                
                if (current->remaining_time == 0) {
                    current->finish_time = time + 1;
                    finished++;
                }
                
                last_pid = current->pid;
            } else {
                last_pid = -1;
            }
            
            if (verbose) {
                cout << "Time " << setw(3) << time << " | CPU: ";
                if (current && current->remaining_time >= 0)
                    cout << "P" << current->pid;
                else cout << "IDLE";
                cout << " | Ready: [";
                bool f = true;
                for (auto& p : processes) {
                    if (p->remaining_time > 0 &&
                        p->arrival_time <= time &&
                        (!current || p->pid != current->pid)) {
                        if (!f) cout << ", ";
                        cout << "P" << p->pid;
                        f = false;
                    }
                }
                cout << "]\n";
            }
            
            scheduler->on_time_tick(time);
            time++;
        }
        
        double tw = 0, tt = 0, tr = 0;
        int end = 0;
        
        for (auto& p : processes) {
            tt += (p->finish_time - p->arrival_time);
            tw += p->waiting_time;
            tr += p->response_time;
            end = max(end, p->finish_time);
        }
        
        return {
            tw / n,
            tt / n,
            tr / n,
            end == 0 ? 0 : (double)cpu_busy / end
        };
    }
};

#endif // CPU_SCHEDULER_H
