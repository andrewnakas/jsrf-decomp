void __cdecl operator delete(void *memory) throw();

struct Guid;
struct Unknown;

struct Interface_001E40DC {
    virtual long __stdcall slot0(const Guid &id, void **object);
    virtual unsigned long __stdcall slot1();
    virtual unsigned long __stdcall slot2();
    virtual long __stdcall slot3(void *argument1, void *argument2, void *argument3, void *argument4);
};

struct Listener {
    virtual long __stdcall slot0(const Guid &id, void **object);
    virtual unsigned long __stdcall slot1();
    virtual unsigned long __stdcall slot2();
};

struct ListenerList {
    void func_0017A330(Listener *const &value);

    char allocator;
    Listener **first;
    Listener **last;
    Listener **end;
};

long __stdcall func_00179770(void *argument1, void *argument2, void *argument3, void *argument4,
                             Interface_001E40DC **object, Unknown *outer);
unsigned long __stdcall func_0017BC00(void *param);
void *__stdcall func_00147F53(void *attributes, unsigned long stackSize, unsigned long(__stdcall *start)(void *),
                              void *parameter, unsigned long flags, unsigned long *threadId);
unsigned long __stdcall func_00146401();

// The class whose table is at 0x1E420C (MThread, 0x50 bytes).
struct Object_001E420C {
    virtual long __stdcall slot0();
    virtual unsigned long __stdcall slot1();
    virtual unsigned long __stdcall slot2();
    virtual long __stdcall func_0017BC70(void *argument1, void *argument2, void *argument3, void *argument4);

    Unknown *outer;
    long references;
    void *thread;
    unsigned long threadId;
    int value;
    void *unknown_18;
    void *unknown_1c;
    unsigned long section[7];
    Interface_001E40DC *worker;
    ListenerList list;
};

// Slot 3: creates the worker event and two internal events, pushes them (and argument1 if non-null) onto the
// listener list, and starts the thread with func_0017BC00; releases local references and rolls back on error.
long __stdcall Object_001E420C::func_0017BC70(void *argument1, void *argument2, void *argument3, void *argument4)
{
    long result;
    if (thread) result = 0x800401F1;
    else if (argument2) {
        result = func_00179770(0, (void *)1, (void *)1, 0, &worker, 0);
        if (result >= 0) {
            Interface_001E40DC *ev1;
            result = func_00179770(0, (void *)1, 0, 0, &ev1, 0);
            if (result >= 0) {
                Interface_001E40DC *ev2;
                result = func_00179770(0, 0, 0, 0, &ev2, 0);
                if (result >= 0) {
                    ev1->slot1();
                    list.func_0017A330(reinterpret_cast<Listener *const &>(ev1));
                    ev2->slot1();
                    list.func_0017A330(reinterpret_cast<Listener *const &>(ev2));
                    if (argument1) {
                        ((Listener *)argument1)->slot1();
                        list.func_0017A330(reinterpret_cast<Listener *const &>(argument1));
                    }
                    unknown_18 = argument2;
                    unknown_1c = argument3;
                    thread = func_00147F53(0, 0, func_0017BC00, this, (unsigned long)argument4, &threadId);
                    if (thread)
                        result = 0;
                    else
                        result = (long)func_00146401() <= 0 ? (long)func_00146401()
                                                            : (long)((func_00146401() & 0xFFFF) | 0x80070000);
                    if (ev2) {
                        ev2->slot2();
                        // Retail clears this address-taken local at 0x17BD95.
                        ev2 = 0;
                    }
                }
                if (result < 0) {
                    for (Listener **entry = list.first; entry != list.last; ++entry) {
                        if (*entry) {
                            (*entry)->slot2();
                            *entry = 0;
                        }
                    }
                    if (list.first)
                        operator delete(list.first);
                    list.first = 0;
                    list.last = 0;
                    list.end = 0;
                }
                if (ev1) {
                    ev1->slot2();
                    // Retail clears this address-taken local at 0x17BDE4.
                    ev1 = 0;
                }
            }
            if (result < 0 && worker) {
                worker->slot2();
                worker = 0;
            }
        }

    }
    else result = 0x80070057;
    return result;
}
