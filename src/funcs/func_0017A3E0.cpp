struct Guid;
struct Unknown;
struct Listener;


void __cdecl operator delete(void *memory) throw();

// A std::vector of pointers: here the list of wait handles.
struct ListenerList {
    ListenerList()
    {
        first = 0;
        last = 0;
        end = 0;
    }
    // Its out-of-line copy is the shared vector destructor at 0x17ABF0 (the unwind funclet calls it).
    ~ListenerList()
    {
        if (first)
            operator delete(first);
        first = 0;
        last = 0;
        end = 0;
    }
    unsigned int size() const
    {
        return first == 0 ? 0 : last - first;
    }
    void func_0017A330(Listener *const &value);

    char allocator;
    Listener **first;
    Listener **last;
    Listener **end;
};

// WaitForMultipleObjectsEx and WaitForSingleObjectEx.
unsigned long __stdcall func_00145BA8(unsigned long count, Listener **handles, int all, unsigned long timeout,
                                      int alertable);
unsigned long __stdcall func_00145B64(void *handle, unsigned long timeout, int alertable);

// Passes the event handle to kernel import #225 with 0.
int __stdcall func_00145B26(void *event) throw();

// GetLastError.
unsigned long __stdcall func_00146401();

// MEvent (table 0x1E4130).
struct Object_001E4130 {
    virtual long __stdcall slot0(const Guid &id, void **object);
    virtual unsigned long __stdcall slot1();
    virtual unsigned long __stdcall slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual long __stdcall func_0017A3E0(void *argument1, void *argument2);

    void func_0017A3A0(ListenerList *handles);

    Unknown *outer;
    long references;
    void *event;
    ListenerList listeners;
};

// Waits (alertably, with the first argument as the timeout) for the event or, when other events are attached, for
// any of the handles of the whole tree (0x17A3A0); stores the signalled index through the second argument. 1 for a
// timeout, an I/O completion or an abandoned wait, an error from GetLastError (and the event passed to
// func_00145B26) when the wait fails. 0x800401F0 without an event.
long __stdcall Object_001E4130::func_0017A3E0(void *argument1, void *argument2)
{
    unsigned long timeout = (unsigned long)argument1;
    unsigned long *index = (unsigned long *)argument2;
    long result;
    if (event)
    {
        if (listeners.size() != 0)
        {
            ListenerList handles;
            func_0017A3A0(&handles);
            unsigned long signalled = func_00145BA8(handles.size(), handles.first, 0, timeout, 1);
            if (signalled <= handles.size())
            {
                if (index)
                    *index = signalled;
                result = 0;
            }
            else if (signalled == 0xC0)
            {
                result = 1;
            }
            else if (signalled == 0x102)
            {
                result = 1;
            }
            else if (signalled == 0x80)
            {
                result = 1;
            }
            else
            {
                result = (long)func_00146401() <= 0 ? (long)func_00146401()
                                                    : (long)((func_00146401() & 0xFFFF) | 0x80070000);
            }
        }
        else
        {
            unsigned long signalled = func_00145B64(event, timeout, 1);
            if (signalled == 0)
            {
                if (index)
                    *index = 0;
                result = 0;
            }
            else if (signalled == 0xC0)
            {
                result = 1;
            }
            else if (signalled == 0x102)
            {
                result = 1;
            }
            else if (signalled == 0x80)
            {
                result = 1;
            }
            else
            {
                result = (long)func_00146401() <= 0 ? (long)func_00146401()
                                                    : (long)((func_00146401() & 0xFFFF) | 0x80070000);
            }
        }
        if (result < 0)
            func_00145B26(event);
    }
    else
    {
        result = 0x800401F0;
    }
    return result;
}
