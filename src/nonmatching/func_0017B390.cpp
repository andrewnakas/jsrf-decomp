/* fuzzy: 81.7 */
struct Signal {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual long __stdcall slot6();
    virtual long __stdcall slot7();
};
struct Worker {
    char unknown_00[0x18];
    int (__stdcall *callback)(Worker *worker, unsigned long index, void *context);
    void *context;
    char unknown_20[0x1c];
    Signal *signal;
    long __stdcall func_0017B250(unsigned long *index);
};

// Thread entry: dispatches signalled client indices until the callback or wait asks it to stop.
unsigned long __stdcall func_0017B390(Worker *worker)
{
    unsigned long value = 1;
    while (value) {
        unsigned long index;
        long result = worker->func_0017B250(&index);
        if (result < 0)
            break;
        value = index;
        if (value == 0)
            break;
        if (value == 1)
            continue;
        worker->signal->slot7();
        value = worker->callback(worker, value - 2, worker->context);
        if (value)
            worker->signal->slot6();
    }
    return 0;
}
