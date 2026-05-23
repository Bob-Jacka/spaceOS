#ifndef SPACEOS_SCHEDULER_HPP
#define SPACEOS_SCHEDULER_HPP

#include "Task.hpp"

struct Task_list {
    //
};

void context_switch(Task::Context *p_old_context, Task::Context *p_new_context);

enum Sched_state {
    Uninitialized,
    Initialized,
    Started
};

class Scheduler {
public:
    void start();

    void schedule();

    void enter_isr(); ///enter interrupt service routine

    void exit_isr();

    void register_new_task();

private:
    static Task *p_running_task;
    static Task_list ready_list;
    static Sched_state state;
    static Task idle_task;
    static int interrupt_lvl;
    static int b_schedule;
};

void Scheduler::schedule() {
    Task *p_old_task;
    Task *p_new_task;

    if (state != Started) {
        return;
    }

    if (interrupt_lvl != 0) {
        b_schedule = 1;
        return;
    }

    if (p_running_task != ready_list.p_top) {
        p_old_task = p_running_task;
        p_new_task = ready_list.p_top;

        p_new_task->set_state(Running);
        p_running_task = p_new_task;

        if (p_old_task == nullptr) {
            context_switch(nullptr, &p_new_task->context);
        } else {
            p_old_task->set_state(Ready);
            context_switch(&p_old_task->context, &p_new_task->context);
        }
    }
}

void Scheduler::start() {
    //
}

/**
 * Save registers state
 */
void Scheduler::enter_isr() {
    //
}

/**
 * Restore registers state
 */
void Scheduler::exit_isr() {
    //
}

void Scheduler::register_new_task() {
    enter_critical_sec(); //cancel interrupt
    Task new_task{};
    ready_list.insert(this);
    schedule();
    exit_critical_sect(); //turn on interrupt functionality
}

void context_switch(Task::Context *p_old_context, Task::Context *p_new_context) {
    if (save_context(p_old_context)) {
        restore_context(p_new_context);
    }
}

#endif
