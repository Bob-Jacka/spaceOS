#ifndef SPACEOS_MUTEX_HPP
#define SPACEOS_MUTEX_HPP

#ifdef LANG_C

void take_mtx() {
	Task *p_calling_task;

    enter_critical_sec();
    if (state == Available) {
        state = Held;
        waiting_list.p_top = nullptr;
    } else {
        p_calling_task = os.p_running_task;
        p_calling_task->state = Waiting;
        os.ready_list.remove(p_calling_task);
        waiting_list.insert(p_calling_task);
        os.schedule();
    }
    exit_critical_sect();
}

void release_mtx() {
	Task *p_waiting_task;

    enter_critical_sec();
    if (state == Held) {
        p_waiting_task = waiting_list.p_top;
        if (p_waiting_task != nullptr) {
            waiting_list.p_top = p_waiting_task.p_next;
            p_waiting_task->state = Ready;
            os.ready_list.insert(p_waiting_task);
            os.schedule;
        } else {
            state = Available;
        }
    }
    exit_critical_sec();
}

typedef struct {
	Task_list waiting_list;
    enum {
        Available,
        Held
    } state;
	
	//methods:
	void (*take_mtx)(void);
	void (*release_mtx)(void);
} Mutex;

/*
 * Create and initialize mutex object
 */
Mutex* create_mtx() {
	Mutex *mtx = (*Mutex) malloc(sizeof(Mutex));
	mtx->release_mtx = release_mtx;
	mtx->take_mtx = take_mtx;
	return mtx;
}
#endif

#ifdef LANG_CPP
class Mutex final {
public:
    Mutex();

    void take_mtx(void);

    void release_mtx(void);

private:
    Task_list waiting_list;
    enum {
        Available,
        Held
    } state;
};

Mutex::Mutex() {
    enter_critical_sect();
    state = Available;
    waiting_list.p_top = nullptr;
    exit_critical_sect();
}

void Mutex::take_mtx() {
    Task *p_calling_task;

    enter_critical_sec();
    if (state == Available) {
        state = Held;
        waiting_list.p_top = nullptr;
    } else {
        p_calling_task = os.p_running_task;
        p_calling_task->state = Waiting;
        os.ready_list.remove(p_calling_task);
        waiting_list.insert(p_calling_task);
        os.schedule();
    }
    exit_critical_sect();
}

void Mutex::release_mtx(void) {
    Task *p_waiting_task;

    enter_critical_sec();
    if (state == Held) {
        p_waiting_task = waiting_list.p_top;
        if (p_waiting_task != nullptr) {
            waiting_list.p_top = p_waiting_task.p_next;
            p_waiting_task->state = Ready;
            os.ready_list.insert(p_waiting_task);
            os.schedule;
        } else {
            state = Available;
        }
    }
    exit_critical_sec();
}

#endif //end of CPP version of mutex
#endif
