void __cdecl operator delete(void *memory) throw();

struct Guid;
struct Unknown;

struct EventInterface {
    virtual long __stdcall slot0(const Guid &id, void **object);
    virtual unsigned long __stdcall slot1();
    virtual unsigned long __stdcall slot2();
};

struct Client {
    virtual long __stdcall slot0(const Guid &id, void **object);
    virtual unsigned long __stdcall slot1();
    virtual unsigned long __stdcall slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual long __stdcall slot6();
};

struct ClientList {
    void func_0017B1E0(Client *const &value);

    void tidy()
    {
        if (first)
            operator delete(first);
        first = 0;
        last = 0;
        end = 0;
    }

    char allocator;
    Client **first;
    Client **last;
    Client **end;
};

long __stdcall func_00179710(void *argument1, void *argument2, EventInterface **event, Unknown *outer);
unsigned long __stdcall func_0017B390(void *parameter);
void *__stdcall func_00147F53(void *attributes, unsigned long stackSize, unsigned long(__stdcall *start)(void *),
                              void *parameter, unsigned long flags, unsigned long *id);
unsigned long __stdcall func_00146401();

struct Object_001E41D8 {
    virtual long __stdcall slot0(const Guid &id, void **object);
    virtual unsigned long __stdcall slot1();
    virtual unsigned long __stdcall slot2();
    virtual long __stdcall func_0017B3E0(void *argument1, void *argument2, void *argument3, void *argument4);

    char unknown_04[8];
    void *thread;
    unsigned long threadId;
    int value;
    unsigned long unknown_18;
    unsigned long unknown_1c;
    unsigned long section[7];
    EventInterface *worker;
    ClientList list;
};

// Initialises the worker thread: creates the worker event (+0x3c) and two internal list events,
// optionally appends `argument1`, stores `argument2`/`argument3`, and launches func_0017B390
// (cleaning up the list and worker event on failure).
long __stdcall Object_001E41D8::func_0017B3E0(void *argument1, void *argument2, void *argument3, void *argument4)
{
    long result;
    if (thread) {
        result = 0x800401f1;
    } else if (argument2) {
        result = func_00179710((void *)1, (void *)1, &worker, 0);
        if (result >= 0) {
            Client *event1;
            result = func_00179710((void *)1, 0, (EventInterface **)&event1, 0);
            if (result >= 0) {
                Client *event2;
                result = func_00179710(0, 0, (EventInterface **)&event2, 0);
                if (result >= 0) {
                    event1->slot1();
                    list.func_0017B1E0(event1);
                    event2->slot1();
                    list.func_0017B1E0(event2);
                    if (event2) {
                        event2->slot2();
                        event2 = 0;
                    }
                    if (argument1) {
                        ((Client *)argument1)->slot1();
                        list.func_0017B1E0((Client *&)argument1);
                    }
                    unknown_18 = (unsigned long)argument2;
                    unknown_1c = (unsigned long)argument3;
                    thread = func_00147F53(0, 0, func_0017B390, this, (unsigned long)argument4, &threadId);
                    if (thread) {
                        result = 0;
                    } else {
                        result = (long)func_00146401() <= 0 ? (long)func_00146401()
                                                            : (long)((func_00146401() & 0xffff) | 0x80070000);
                    }
                }
                if (result < 0) {
                    for (Client **entry = list.first; entry != list.last; ++entry) {
                        if (*entry) {
                            (*entry)->slot2();
                            *entry = 0;
                        }
                    }
                    list.tidy();
                }
            }
            if (result < 0 && worker) {
                worker->slot2();
                worker = 0;
            }
        }
    } else {
        result = 0x80070057;
    }
    return result;
}
