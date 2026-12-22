extern "C" void *memset(void *destination, int value, unsigned int size);

struct Surface;
struct Holder;

// What slots 20 and 21 work on (like slot 10's): the data at +4 and a count at +0xC.
struct Sound {
    void *format;
    void *data;
    unsigned long value_08;
    unsigned int count;
};

// The two ways slot 21 converts the locked data (chosen by flag 0x10 of the lock).
void func_0015CEC0(void *destination, void *source, unsigned long value, unsigned long size, unsigned int count);
void func_0015CF80(void *destination, void *source, unsigned long value, unsigned long size, unsigned int count);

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
    virtual void __stdcall slot20();
    virtual long __stdcall func_0015D000(unsigned long argument1, unsigned long argument2,
                                         unsigned long argument3);  // slot 21
};

// Slot 21: locks the sound (slot 6), converts its data with func_0015CEC0, or with func_0015CF80 when the lock's
// flags lack 0x10, and unlocks it (slot 7). The third argument is not used.
long __stdcall Object_001E1640::func_0015D000(unsigned long argument1, unsigned long argument2,
                                            unsigned long argument3)
{
    Sound *sound = (Sound *)argument1;
    unsigned long size;
    void *data;
    unsigned long flags;
    // FAKEMATCH: one zero from memset, copied to the three locals: retail stores them from eax (`xor eax, eax` at
    // 0x0015D017) and still tests the result with `test eax, eax; jl` (0x0015D031). With `= 0` on each the compiler
    // counts them with the 0 of the compare as one constant across the call and stores immediates
    unsigned long zero;
    memset(&zero, 0, sizeof(zero));
    data = (void *)zero;
    size = zero;
    flags = zero;
    long result = func_00159510((Surface **)sound, &data, &size, &flags);
    if (result < 0)
        return result;
    if (flags & 0x10)
        func_0015CEC0(data, sound->data, argument2, size, sound->count);
    else
        func_0015CF80(data, sound->data, argument2, size, sound->count);
    return func_00159570((Holder *)sound);
}
