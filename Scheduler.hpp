#ifndef SPACEOS_SCHEDULER_HPP
#define SPACEOS_SCHEDULER_HPP

#include "Task.hpp"

//Scheduler states for tasks
enum Sched_state {
    Uninitialized,
    Initialized,
    Started
};

struct Task_list {
    //
};

//Switch task context (i.e registers)
void context_switch(Task::Context *p_old_context, Task::Context *p_new_context) {
    if (save_context(p_old_context)) {
        restore_context(p_new_context);
    }
}

#ifdef LANG_C

void schedule() {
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

void start() {
    //
}

/**
 * Save registers state
 */
void enter_isr() {
    //
}

/**
 * Restore registers state
 */
void exit_isr() {
    //
}

void register_new_task(const Task &new_task) {
    enter_critical_sec(); //cancel interrupt
    ready_list.insert(new_task);
    schedule();
    exit_critical_sect(); //turn on interrupt functionality
}

typedef struct {
	Task *p_running_task;
    Task_list ready_list;
    Sched_state state;
    Task idle_task;
    int interrupt_lvl;
    int b_schedule;
    
	//methods:
	void (*start)(void);
	void (*schedule)(void);
	void (*enter_isr)(void);
	void (*exit_isr)(void);
	void (*register_new_task)(void);
} Scheduler;
#endif

#ifdef LANG_CPP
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

void Scheduler::register_new_task(const Task &new_task) {
    enter_critical_sec(); //cancel interrupt
    ready_list.insert(new_task);
    schedule();
    exit_critical_sect(); //turn on interrupt functionality
}
#endif
#endif
