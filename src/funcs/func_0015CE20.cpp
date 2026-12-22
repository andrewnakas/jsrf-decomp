extern "C" void *memset(void *destination, int value, unsigned int size);

struct Surface;
struct Holder;

// The two ways slot 20 converts the locked data (chosen by flag 0x10 of the lock).
void __cdecl func_0015CBF0(void *destination, const void *source, unsigned long matrices, unsigned long count,
                           unsigned long stride);
void __cdecl func_0015CD40(void *destination, const void *source, unsigned long matrices, unsigned long count,
                           unsigned long stride);

struct Slot {
    void *buffer;
    void *memory;
    unsigned long format;
    unsigned long size;
};

// A class whose table is at 0x1E1640 (26 slots; created by 0x159D70).
struct Object_001E1640 {
    virtual void __stdcall slot0();
    virtual void __stdcall slot1();
    virtual void __stdcall slot2();
    virtual void __stdcall slot3();
    virtual void __stdcall slot4();
    virtual void __stdcall slot5();
    virtual long __stdcall func_00159510(Surface **holder, void **data, unsigned long *third,
                                         unsigned long *first);  // slot 6
    virtual long __stdcall func_00159570(Holder *holder);  // slot 7
    virtual void __stdcall slot8();
    virtual void __stdcall slot9();
    virtual void __stdcall slot10();
    virtual void __stdcall slot11();
    virtual void __stdcall slot12();
    virtual void __stdcall slot13();
    virtual void __stdcall slot14();
    virtual void __stdcall slot15();
    virtual void __stdcall slot16();
    virtual void __stdcall slot17();
    virtual void __stdcall slot18();
    virtual void __stdcall slot19();
    virtual long __stdcall func_0015CE20(unsigned long argument1, unsigned long argument2,
                                         unsigned long argument3);  // slot 20
};

// Slot 20: locks the slot (slot 6), converts its data with func_0015CBF0, or with func_0015CD40 when the lock's
// flags lack 0x10, and unlocks it (slot 7). The third argument is not used.
long __stdcall Object_001E1640::func_0015CE20(unsigned long argument1, unsigned long argument2,
                                              unsigned long argument3)
{
    Slot *slot = (Slot *)argument1;
    // FAKEMATCH: the zero is cleared with memset and copied. Written as three constants, the zeros and the 0 of the
    // `hr >= 0` test count as one constant and the stores become immediates; retail stores eax (0x15CE37 xor, 0x15CE3F
    // to 0x15CE47) and still tests with jl (0x15CE53).
    unsigned long zero;
    memset(&zero, 0, sizeof(zero));
    void *locked = (void *)zero;
    unsigned long count = zero;
    unsigned long format = zero;
    long hr = func_00159510((Surface **)slot, &locked, &count, &format);
    if (hr >= 0) {
        if (format & 0x10)
            func_0015CBF0(locked, slot->memory, argument2, count, slot->size);
        else
            func_0015CD40(locked, slot->memory, argument2, count, slot->size);
        hr = func_00159570((Holder *)slot);
    }
    return hr;
}
