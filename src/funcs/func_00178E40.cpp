struct Signal {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual long __stdcall slot6(unsigned long value);
};

struct AsyncFile {
    char unknown_00[0x13c];
    unsigned long result;
    Signal *signal;
};

struct Completion {
    char unknown_00[0x10];
    AsyncFile *owner;
};

// Completion callback: records the transferred count and signals the owning file.
void __stdcall func_00178E40(unsigned long error, unsigned long transferred, Completion *completion)
{
    AsyncFile *owner = completion->owner;
    owner->result = transferred;
    owner->signal->slot6(0);
}
