#ifndef RTOS_H
#define RTOS_H

#include <vector>
#include <functional>
#include <string>

// Task states
enum TaskState {
    READY,
    RUNNING,
    BLOCKED,
    SUSPENDED
};

// Task structure
class Task {
public:
    int id;
    std::string name;
    int priority;           // Lower number = higher priority (0 is highest)
    TaskState state;
    std::function<void()> function;
    
    // Timing information
    int period_ms;          // How often task should run (in ms)
    int last_run_time;      // Last time task executed
    int execution_count;    // Number of times executed
    
    Task(int id, std::string name, int priority, int period_ms, std::function<void()> func);
};

// RTOS Scheduler
class RTOS {
private:
    std::vector<Task> tasks;
    int current_task_id;
    int system_time_ms;     // Current system time in milliseconds
    
    Task* select_next_task();  // Scheduler algorithm
    
public:
    RTOS();
    
    // Task management
    void add_task(std::string name, int priority, int period_ms, std::function<void()> func);
    void remove_task(int task_id);
    
    // Scheduler
    void tick(int time_increment_ms);  // Advance time and schedule
    void run(int duration_ms, int tick_ms);  // Run simulation
    
    // Getters
    int get_system_time() const { return system_time_ms; }
    void print_status() const;
};

#endif