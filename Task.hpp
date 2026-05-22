#ifndef SPACEOS_TASK_HPP
#define SPACEOS_TASK_HPP

enum Task_state {
    Ready,
    Running,
    Waiting
};

class Context final {
public:
    Context();

    ~Context();

    void context_init(Context *context, /* Function*/, Task

    task);
};

void Context::context_init() {

}

typedef unsigned int Priority;
typedef unsigned long Task_id;
typedef Context *p_context;

class Task final {
public:
    Task(void(*function)(), Priority p, int stack_size);

    void (*entry_point)();

    void set_state(Task_state new_state); ///simple setter

    Task_state get_state(void); ///simple getter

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

    context.context_init(&context, run, this, p_stack + stack_size);
    os.ready_list.insert(this); //TODO вынести в общей файл
    os.schedule();
    exit_critical_sect();
}

void Task::set_state(Task_state new_state) {
    state = new_state;
}

Task_state Task::get_state(void) {
    return state;
}

#endif
