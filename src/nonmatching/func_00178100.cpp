/* fuzzy: 90.1 */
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
        return 0;
    long result = event ? event->slot5(argument, 0) : 0x800401f0;
    switch (result) {
    case 1: {
        long r = lock ? lock->slot5(0, 0) : 0x800401f0;
        if (r == 0)
            return 0x8000000a;
        if (r < 0)
            return r;
        break;
    }
    }
    return result;
}
