void __fastcall func_0015A3A0(void *dst, unsigned long src, unsigned long a, unsigned long b, unsigned long c,
                              unsigned long d);
void __fastcall func_0015A430(void *dst, unsigned long src, unsigned long a, unsigned long b, unsigned long c,
                              unsigned long d);
void __fastcall func_0015A4D0(void *dst, unsigned long src, unsigned long a, unsigned long b, unsigned long c,
                              unsigned long d);

struct Buffer {
    virtual void __stdcall slot0();
    virtual void __stdcall slot1();
    virtual void __stdcall slot2();
    virtual void __stdcall slot3();
    virtual long __stdcall slot4(void **data, unsigned long flags);
    virtual long __stdcall slot5();
};

// The class whose table is at 0x1E144C (11 slots, 0x28 bytes; Release 0x157DB0, created by 0x157CB0).
struct Object_001E144C {
    virtual long __stdcall func_0015A560(unsigned long first, unsigned long second, unsigned long third);  // slot 6

    Buffer *buffer;
    unsigned long value_08;
    unsigned long value_0C;
    unsigned long value_10;
    unsigned long value_14;
    unsigned long value_18;
};

// Slot 6: locks the buffer (+4), fills it using the selected conversion helper (0..2), and unlocks it.
long __stdcall Object_001E144C::func_0015A560(unsigned long first, unsigned long second, unsigned long third)
{
    if (third == 0) {
        void *data = 0;
        if (buffer->slot4(&data, 0) >= 0) {
            func_0015A3A0(data, first, value_18, value_10, second, value_14);
            buffer->slot5();
        }
    } else if (third == 1) {
        void *data = 0;
        if (buffer->slot4(&data, 0) < 0)
            return 0;
        func_0015A430(data, first, value_18, value_10, second, value_14);
        buffer->slot5();
        return 0;
    } else if (third == 2) {
        void *data = 0;
        if (buffer->slot4(&data, 0) < 0)
            return 0;
        func_0015A4D0(data, first, value_18, value_10, second, value_14);
        buffer->slot5();
        return 0;
    } else {
        return 0x80070057;
    }
    return 0;
}
