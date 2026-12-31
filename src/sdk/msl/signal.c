extern void exit(int status);
typedef void (*__signal_func_ptr)(int);

static __signal_func_ptr signal_funcs[7];

int raise(int signal) {
    __signal_func_ptr signal_func;

    if (signal < 1 || signal > 7) {
        return -1;
    }

    signal_func = signal_funcs[signal - 1];
    if (signal_func != ((__signal_func_ptr)1)) {
        signal_funcs[signal - 1] = ((__signal_func_ptr)0);
    }

    if (signal_func == ((__signal_func_ptr)1) || (signal_func == ((__signal_func_ptr)0) && signal == 1)) {
        return 0;
    }

    if (signal_func == ((__signal_func_ptr)0)) {
        exit(0);
    }

    (*signal_func)(signal);
    return 0;
}
