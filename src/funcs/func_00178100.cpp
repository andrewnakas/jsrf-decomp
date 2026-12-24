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

static inline long Wait(Stream_00178100 *stream, int time)
{
    long result;
    if (stream)
        result = stream->slot5(time, 0);
    else
        result = 0x800401f0;
    return result;
}

long __stdcall Object_001E4020::func_00178100(int argument)
{
    long result;
    if (unknown_10 || unknown_0c) {
        if (task) {
            result = Wait(event, argument);
            if (result == 1) {
                long wait = Wait(lock, 0);
                if (wait == 0)
                    result = 0x8000000a;
                else if (wait < 0)
                    result = wait;
            }
        } else {
            result = 0;
        }
    } else {
        result = 0x800401f0;
    }
    return result;
}
