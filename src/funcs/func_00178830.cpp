/* sym: ??0Object_001E3FE4@@QAE@PAUUnknown@@@Z = 0x00177C40 */
struct Guid;
struct Unknown;

struct Interface_001E40DC {
    virtual void slot0();
    virtual unsigned long __stdcall slot1();
    virtual unsigned long __stdcall slot2();
};

struct Interface_001E41A8 {
    virtual void slot0();
    virtual unsigned long __stdcall slot1();
    virtual unsigned long __stdcall slot2();
};

// The MFile2 reader the object creates for itself when it is not given a stream (0x34 bytes).
struct Object_001E3FE4 {
    Object_001E3FE4(Unknown *outer);
    virtual long __stdcall slot0(const Guid &id, void **object);
    virtual unsigned long __stdcall slot1();
    virtual unsigned long __stdcall slot2();
    virtual long __stdcall slot3(void *argument);

    char unknown_04[0x30];
};

struct FirstInterface {
    virtual void slot0();
    virtual unsigned long __stdcall slot1();
    virtual unsigned long __stdcall slot2();
};

long __stdcall func_00174BC0(void *argument1, void *argument2, FirstInterface **stream, Unknown *outer);
long __stdcall func_00179770(void *argument1, void *argument2, void *argument3, void *argument4,
                             Interface_001E40DC **object, Unknown *outer);
long __stdcall func_0017A940(void *argument1, void *argument2, void *argument3, void *argument4,
                             Interface_001E41A8 **object, Unknown *outer);
struct Object_001E4020;
int __stdcall func_00178280(unsigned long argument1, unsigned long argument2, Object_001E4020 *self);

struct Object_001E4020 {
    virtual void slot0();

    char unknown_04[8];
    FirstInterface *stream1;
    Object_001E3FE4 *stream2;
    Interface_001E41A8 *task;
    Interface_001E40DC *event1;
    Interface_001E40DC *lock;
    Interface_001E40DC *event2;
    char unknown_24[0x20];
    unsigned long flags;
    void *argument1;
    void *argument2;

    long __stdcall func_00178830();
};

// Opens the object's streams and events: a file stream (0x174BC0) or its own MFile2 reader, the three events
// (0x179770) and, with flag 8, the worker task (0x17A940); whatever was created is released again on failure.
long __stdcall Object_001E4020::func_00178830()
{
    long result;
    if (flags & 2) {
        if (stream2 || stream1)
            result = 0x800401f1;
        else
            result = func_00174BC0(argument1, argument2, &stream1, 0);
    } else {
        if (stream2 || stream1)
            result = 0x800401f1;
        else {
            stream2 = new Object_001E3FE4(0);
            if (!stream2)
                result = 0x8007000e;
            else {
                result = stream2->slot3(&argument1);
                if (result < 0) {
                    if (stream2) {
                        stream2->slot2();
                        stream2 = 0;
                    }
                }
            }
        }
    }
    if (result >= 0) {
        result = func_00179770(0, 0, 0, 0, &event1, 0);
        if (result >= 0) {
            result = func_00179770(0, (void *)1, 0, 0, &lock, 0);
            if (result >= 0) {
                result = func_00179770(0, 0, 0, 0, &event2, 0);
                if (result >= 0) {
                    if (flags & 8)
                        result = func_0017A940(lock, (void *)func_00178280, this, 0, &task, 0);
                    if (result < 0) {
                        if (event2) {
                            event2->slot2();
                            event2 = 0;
                        }
                    }
                }
                if (result < 0) {
                    if (lock) {
                        lock->slot2();
                        lock = 0;
                    }
                }
            }
            if (result < 0) {
                if (event1) {
                    event1->slot2();
                    event1 = 0;
                }
            }
        }
    }
    if (result < 0) {
        if (stream1) {
            stream1->slot2();
            stream1 = 0;
        }
        if (stream2) {
            stream2->slot2();
            stream2 = 0;
        }
    }
    return result;
}
