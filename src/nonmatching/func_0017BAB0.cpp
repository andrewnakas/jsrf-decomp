/* fuzzy: 81.9 */
void __cdecl operator delete(void *) throw();
extern void (__stdcall *data_001C4064)(void *);
extern void (__stdcall *data_001C4060)(void *);
unsigned long __stdcall func_00145C8C(unsigned long, void **, int, unsigned long);
unsigned long __stdcall func_00145BA8(unsigned long, void **, int, unsigned long, int);
struct Listener {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual long __stdcall slot4(void **);
    void *event() { void *handle; slot4(&handle); return handle; }
};
struct ListenerList {
    char allocator;
    Listener **first, **last, **end;
    ListenerList() { first = 0; last = 0; end = 0; }
    void tidy() { if (first) operator delete(first); first = 0; last = 0; end = 0; }
    ~ListenerList() { tidy(); }
    Listener *const *begin() const { return first; }
    Listener *const *end_() const { return last; }
    unsigned int size() const { return first == 0 ? 0 : last - first; }
    void func_0017B0D0(unsigned int, Listener *);
};
struct AlertableWorker {
    char unknown_00[0x14];
    int all;
    char unknown_18[8];
    char section[0x1c];
    void *signal;
    ListenerList clients;
    long __stdcall func_0017BAB0(unsigned long *);
};
// Takes a snapshot of registered event handles under the lock, then waits for a client.
long __stdcall AlertableWorker::func_0017BAB0(unsigned long *index)
{
    long result;
    if (clients.size()) {
        Listener **entry = (Listener **)clients.begin();
        ListenerList handles;
        data_001C4064(section);
        unsigned int count = clients.size();
        handles.func_0017B0D0(count, 0);
        // Retail retains the handle range in ebx/edi across the client callbacks.
        Listener **first = (Listener **)handles.begin();
        Listener **last = (Listener **)handles.end_();
        for (Listener **at = first; at != last; ++at, ++entry) {
            *at = (Listener *)(*entry)->event();
        }
        data_001C4060(section);
        unsigned long wait = func_00145BA8((first == 0 ? 0 : last - first), (void **)first, all, -1, 1);
        if (wait <= (first == 0 ? 0 : last - first)) {
            if (index) *index = wait;
            result = 0;
        } else {
            result = wait == 0xc0 ? 1 : 0x80004005;
        }
    } else result = 0x800401f0;
    return result;
}
