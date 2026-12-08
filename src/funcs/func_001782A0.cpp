struct Unknown;
struct Object_001E4020;

struct Stream {
    virtual void slot0();
    virtual unsigned long __stdcall slot1();
    virtual unsigned long __stdcall slot2();
    virtual void slot3();
    virtual long __stdcall slot4(void *, void *, void *, void *);
    virtual long __stdcall slot5(unsigned long, unsigned long);
};

struct Lock {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual long __stdcall slot5(unsigned long, unsigned long);
    virtual long __stdcall slot6(unsigned long);
};

struct Interface_001E41A8 {
    virtual void slot0();
    virtual unsigned long __stdcall slot1();
    virtual unsigned long __stdcall slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual long __stdcall slot10();
    virtual long __stdcall slot11();
};

int __stdcall func_00178280(unsigned long argument1, unsigned long argument2, Object_001E4020 *self);
long __stdcall func_0017A940(void *argument1, void *argument2, void *argument3, void *argument4,
                             Interface_001E41A8 **object, Unknown *outer);

struct Object_001E4020 {
    virtual void slot0();
    virtual long __stdcall func_001782A0(void *argument1, void *argument2, void *argument3, void *argument4);

    char unknown_04[8];
    Stream *stream1;
    Stream *stream2;
    Interface_001E41A8 *task;
    unsigned long unknown_18;
    Lock *lock;
    unsigned long unknown_20;
    void *pending1;
    void *pending2;
    unsigned long *pending3;
    unsigned long pendingFlags;
    unsigned long unknown_34;
};

long __stdcall Object_001E4020::func_001782A0(void *argument1, void *argument2, void *argument3, void *argument4)
{
    if (!stream2 && !stream1)
        return 0x800401f0;
    long result = 0;
    unsigned long flags = (unsigned long)argument4;
    if (flags & 0x20) {
        if (!task)
            result = func_0017A940(lock, (void *)func_00178280, this, 0, &task, 0);
        if (result >= 0) {
            if (lock && lock->slot5(0, 0) >= 0) {
                if (task)
                    task->slot11();
                if (flags & 8) {
                    stream2->slot5(0, 0);
                    flags &= ~8;
                }
                pending1 = argument1;
                pending2 = argument2;
                pending3 = (unsigned long *)argument3;
                pendingFlags = flags;
                if (argument3)
                    *(unsigned long *)argument3 = (unsigned long)argument2;
                unknown_34 = 0;
                if (lock)
                    lock->slot6(0);
                if (!(flags & 0x80))
                    task->slot10();
                result = 0x8000000a;
            } else {
                result = 0x800700aa;
            }
        }
    } else {
        if (stream1)
            result = stream1->slot4(argument1, argument2, argument3, (void *)flags);
        else if (stream2)
            result = stream2->slot4(argument1, argument2, argument3, (void *)flags);
        else
            result = 0x80004005;
    }
    return result;
}
