#include "rtos.h"
#include <iostream>

int main() {
    RTOS rtos;
    
    // Add test tasks with different priorities and periods
    
    // High priority task - runs every 100ms
    rtos.add_task("High Priority Task", 0, 100, []() {
        std::cout << "  -> High priority task executing" << std::endl;
    });
    
    // Medium priority task - runs every 200ms
    rtos.add_task("Medium Priority Task", 5, 200, []() {
        std::cout << "  -> Medium priority task executing" << std::endl;
    });
    
    // Low priority task - runs every 300ms
    rtos.add_task("Low Priority Task", 10, 300, []() {
        std::cout << "  -> Low priority task executing" << std::endl;
    });
    
    // Run simulation for 1 second (1000ms) with 50ms ticks
    rtos.run(1000, 50);
    
    return 0;
}