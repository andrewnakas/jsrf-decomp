struct Stream_00178100 {
    virtual long __stdcall slot0();
    virtual unsigned long __stdcall slot1();
    virtual unsigned long __stdcall slot2();
    virtual long __stdcall slot3();
    virtual long __stdcall slot4();
    virtual long __stdcall slot5(int argument, int flags);
};

struct Object_001E4020 {
    virtual long __stdcall func_00178100(int argument);

    char unknown_04[8];
    void *unknown_0c;
    void *unknown_10;
    int task;
    Stream_00178100 *event;
    Stream_00178100 *lock;
};

long __stdcall Object_001E4020::func_00178100(int argument)
{
    if (!unknown_10 && !unknown_0c)
        return 0x800401f0;
    if (!task)
        goto idle;
    long result;
    result = event ? event->slot5(argument, 0) : 0x800401f0;
    // FAKEMATCH: the empty one-pass loop makes a missing event go through the comparison with 1 as in retail (0x17813C
    // to 0x178141); without it the compiler jumps straight to the return.
    for (int once = 0; once < 1; once++) {
    }
    if (result == 1) {
        long r = lock ? lock->slot5(0, 0) : 0x800401f0;
        if (r == 0)
            return 0x8000000a;
        if (r < 0)
            return r;
    }
    // FAKEMATCH: a test that is never true. This last jump to `idle` puts its block at the end of the function, where
    // retail has it (0x178178); without it the block follows the `task` test.
    if (this == 0)
        goto idle;
    return result;
idle:
    return 0;
}
