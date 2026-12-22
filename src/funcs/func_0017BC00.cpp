struct Signal {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual long __stdcall slot6(unsigned long value);
    virtual long __stdcall slot7(unsigned long value);
};
struct AlertableWorker {
    char unknown_00[0x18];
    int (__stdcall *callback)(AlertableWorker *worker, unsigned long index, void *context);
    void *context;
    char unknown_20[0x1c];
    Signal *signal;
    long __stdcall func_0017BAB0(unsigned long *index);
};

// Alertable thread entry: retries non-failing wakeups and dispatches client indices.
unsigned long __stdcall func_0017BC00(void *argument)
{
    AlertableWorker *worker = (AlertableWorker *)argument;
    unsigned long value = 1;
    while (value) {
        unsigned long index;
        long result = worker->func_0017BAB0(&index);
        if (result == 0) {
            // FAKEMATCH: the volatile read makes this a load of its own, so the value and the escaped index are not
            // merged copies. Retail 0x17BC1F loads it straight into edi and 0x17BC31 is `sub edi, 2`; the plain read
            // gives `add edi, -2` (a coalesced `lea`).
            value = *(volatile unsigned long *)&index;
            if (value == 0)
                break;
            if (value == 1) {
                value = 1;
            } else {
                if (value < (unsigned long)-1) {
                    value -= 2;
                    index = value;
                }
                worker->signal->slot7(0);
                value = worker->callback(worker, value, worker->context);
                if (value)
                    worker->signal->slot6(0);
            }
        } else if (result < 0) {
            break;
        }
    }
    return 0;
}
