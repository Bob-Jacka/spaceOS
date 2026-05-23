#ifndef SPACEOS_TASK_HPP
#define SPACEOS_TASK_HPP

enum Task_state {
    Ready,
    Running,
    Waiting
};

typedef unsigned int Priority;
typedef unsigned long Task_id;

class Task final {
public:
    Task(void(*function)(), Priority p, int stack_size);

    void set_state(Task_state new_state); ///simple setter

    Task_state get_state(void); ///simple getter

    class Context final {
    private:
        //
    public:
        Context();

        ~Context();

        void context_init(Context *cntx, void (*entry_point)(), const Task &task);
    };

    Context context;

private:
    void (*entry_point)(); ///task to execute

    Task_id id;
    Task_state state;
    Priority priority;

    int *p_stack;
    Task *p_next;

    static Task_id next_id;
};

Task::Context::Context() {
    //
}

Task::Context::~Context() {
    //
}

void Task::Context::context_init(Context *cntx, void (*entry_point)(), const Task &task) {
    //
}

Task::Task(void (*function)(), Priority p, int stack_size) {
    stack_size /= sizeof(int);

    id = Task::next_id++;
    state = Ready;
    priority = p;
    entry_point = function;
    p_stack = new int[stack_size];
    p_next = nullptr;

    context.context_init(&context, function, *this);
}

void Task::set_state(Task_state new_state) {
    state = new_state;
}

Task_state Task::get_state(void) {
    return state;
}

#endif
