extern "C" void *__cdecl memset(void *, int, unsigned int);
struct Signal {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual long __stdcall slot5(unsigned long, unsigned long);
    virtual long __stdcall slot6(unsigned long);
    virtual long __stdcall slot7(unsigned long);
};
struct AsyncFile;
struct Completion {
    unsigned long internal, internalHigh, low, high;
    AsyncFile *owner;
};
struct AsyncFile {
    char unknown_00[0xc];
    void *handle;
    char unknown_10[0x12c];
    unsigned long result;
    Signal *signal;
    Completion completion;
};
void __stdcall func_00178E40(unsigned long, unsigned long, Completion *);
int __stdcall func_00146375(void *, void *, unsigned long, Completion *, void (__stdcall *)(unsigned long, unsigned long, Completion *));
unsigned long __stdcall func_00146401();
// Starts an overlapped read and waits for its completion signal.
long __stdcall func_00178E70(AsyncFile *self, const unsigned long *position, void *destination, unsigned long count, unsigned long *transferred)
{
    memset(&self->completion, 0, sizeof(self->completion));
    self->completion.low = position[0];
    self->completion.high = position[1];
    self->completion.owner = self;
    self->result = 0;
    self->signal->slot7(0);
    long result;
    if (func_00146375(self->handle, destination, count, &self->completion, func_00178E40)) {
        result = self->signal->slot5(-1, 0);
    } else if (func_00146401() != 38) {
        result = (long)func_00146401() <= 0 ? (long)func_00146401() : (long)((func_00146401() & 65535) | 0x80070000);
    }
    if (transferred) *transferred = self->result;
    return result;
}
