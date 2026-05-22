#ifndef SPACEOS_TASK_HPP
#define SPACEOS_TASK_HPP

enum Task_state {
    Ready,
    Running,
    Waiting
};

class Task {
public:
    Task(void(*function)(), Priority p, int stack_size);

    void (*entry_point)();

private:
    Task_id id;
    Context context;
    Task_state state;
    Priority priority;

    int *p_stack;
    Task *p_next;

    static Task_id next_id;
};

Task::Task(void (*function)(), Priority p, int stack_size) {
    stack_size /= sizeof(int);
    enter_critical_sec();

    id = Task::next_id++;
    state = Ready;
    priority = p;
    entry_point = function;
    p_stack = new int[stack_size];
    p_next = nullptr;

    context_init(&context, run, this, p_stack + stack_size);
    os.ready_list.insert(this); //TODO вынести в общей файл
    os.schedule();
    exit_critical_sect();
}

#endif
