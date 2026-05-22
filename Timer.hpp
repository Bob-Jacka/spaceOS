#ifndef SPACEOS_TIMER_HPP
#define SPACEOS_TIMER_HPP

class Timer {
public:
    Timer();

    ~Timer();

    int start(unsigned int millies, Timer_type = OneShot);

    int wait_for();

    void cancel();

private:
    Timer_state state;
    Timer_type type;
    unsigned int len;

    Mutex *p_mtx;
    unsigned int count;
    Timer *p_next;

    static void interrupt

    Interrupt();
};

int Timer::start(unsigned int millies, Timer_type timer_type) {
    if (state != Idle) {
        return (-1);
    }
    p_mtx->take_mtx();
    state = Active;
    type = timer_type;
    len = millies / MS_PER_TICK;

    timer_list.insert(this);

    return 0;
}

int Timer::wait_for() {
    if (state != Active) {
        return -1;
    }

    p_mtx->take_mtx();
    if (type == Periodic) {
        state = Active;
        timer_list.insert(this);
    } else {
        p_mtx->release();
        state = Idle;
    }
    return 0;
}

#endif
