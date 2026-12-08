struct Guid;

// The system library's wait, error and event functions.
unsigned long __stdcall func_00145C7A(void *handle, unsigned long timeout);
unsigned long __stdcall func_00146401();
int __stdcall func_00145B26(void *event);

// The class whose table is at 0x1E410C: the class the MEvent factory (0x1E40C4) creates for IID_IUnknown and the
// interface 0x1E40EC.
struct Object_001E410C {
    virtual long __stdcall slot0(const Guid &id, void **object);
    virtual unsigned long __stdcall slot1();
    virtual unsigned long __stdcall slot2();
    virtual void slot3();
    virtual void slot4();
    virtual long __stdcall func_00179840(unsigned long timeout);

    char unknown_04[8];
    void *event;
};

// Slot 5: waits for the event at +0xc (0x145C7A) up to the timeout. 0 when it was signalled, 1 (S_FALSE) on a timeout
// (0x102) or an abandoned wait (0x80); otherwise the last system error as an HRESULT, and on a failure passes the
// event to 0x145B26. 0x800401F0 (not initialised) when there is no event.
long __stdcall Object_001E410C::func_00179840(unsigned long timeout)
{
    if (event) {
        unsigned long wait = func_00145C7A(event, timeout);
        if (wait == 0) {
            return 0;
        } else if (wait == 0x102) {
            return 1;
        } else if (wait == 0x80) {
            return 1;
        } else {
            long result =
                (long)func_00146401() <= 0 ? (long)func_00146401() : (long)((func_00146401() & 0xFFFF) | 0x80070000);
            if (result < 0)
                func_00145B26(event);
            return result;
        }
    } else
        return 0x800401F0;
}
