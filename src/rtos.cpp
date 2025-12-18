#include "rtos.h"
#include <iostream>
#include <algorithm>

// Task constructor
Task::Task(int id, std::string name, int priority, int period_ms, std::function<void()> func)
    : id(id), name(name), priority(priority), period_ms(period_ms), 
      state(READY), function(func), last_run_time(0), execution_count(0) {}

// RTOS constructor
RTOS::RTOS() : current_task_id(-1), system_time_ms(0) {}

// Add a new task
void RTOS::add_task(std::string name, int priority, int period_ms, std::function<void()> func) {
    int id = tasks.size();
    tasks.emplace_back(id, name, priority, period_ms, func);
    std::cout << "[RTOS] Added task '" << name << "' (ID: " << id 
              << ", Priority: " << priority << ", Period: " << period_ms << "ms)" << std::endl;
}

// Select next task to run (priority-based scheduler)
Task* RTOS::select_next_task() {
    Task* next_task = nullptr;
    
    // Find highest priority task that is READY and due to run
    for (auto& task : tasks) {
        if (task.state == READY) {
            // Check if task is due to run
            int time_since_last_run = system_time_ms - task.last_run_time;
            if (time_since_last_run >= task.period_ms) {
                // This task is ready and due
                if (next_task == nullptr || task.priority < next_task->priority) {
                    next_task = &task;
                }
            }
        }
    }
    
    return next_task;
}

// Execute one scheduler tick
void RTOS::tick(int time_increment_ms) {
    system_time_ms += time_increment_ms;
    
    // Select next task
    Task* next_task = select_next_task();
    
    if (next_task != nullptr) {
        current_task_id = next_task->id;
        next_task->state = RUNNING;
        
        std::cout << "[" << system_time_ms << "ms] Running task: " 
                  << next_task->name << " (Priority: " << next_task->priority << ")" << std::endl;
        
        // Execute the task
        next_task->function();
        
        // Update task state
        next_task->last_run_time = system_time_ms;
        next_task->execution_count++;
        next_task->state = READY;
    }
}

// Run the RTOS for a specified duration
void RTOS::run(int duration_ms, int tick_ms) {
    std::cout << "\n=== Starting RTOS Simulation ===" << std::endl;
    std::cout << "Duration: " << duration_ms << "ms, Tick: " << tick_ms << "ms\n" << std::endl;
    
    while (system_time_ms < duration_ms) {
        tick(tick_ms);
    }
    
    std::cout << "\n=== Simulation Complete ===" << std::endl;
    print_status();
}

// Print system status
void RTOS::print_status() const {
    std::cout << "\n--- RTOS Status ---" << std::endl;
    std::cout << "System Time: " << system_time_ms << "ms" << std::endl;
    std::cout << "Tasks:" << std::endl;
    
    for (const auto& task : tasks) {
        std::cout << "  - " << task.name 
                  << " (ID: " << task.id 
                  << ", Priority: " << task.priority
                  << ", Executions: " << task.execution_count << ")" << std::endl;
    }
}