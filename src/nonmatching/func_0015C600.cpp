/* fuzzy: 36.0 */
struct Buffer {
    virtual void __stdcall slot0();
    virtual void __stdcall slot1();
    virtual void __stdcall slot2();
    virtual void __stdcall slot3();
    virtual long __stdcall slot4(void **data, unsigned long flags);
    virtual long __stdcall slot5();
};

void __fastcall func_0015C280(char *record, const float *values, unsigned long extra);

// A class whose table is at 0x1E1610 (11 slots; Release 0x159420, created by 0x159450).
struct Object_001E1610 {
    virtual void __stdcall slot0();
    virtual void __stdcall slot1();
    virtual void __stdcall slot2();
    virtual void __stdcall slot3();
    virtual void __stdcall slot4();
    virtual void __stdcall slot5();
    virtual long __stdcall func_0015C600(unsigned long first, unsigned long second, unsigned long third);  // slot 6

    Buffer *voice;
    unsigned long unknown_08;
    unsigned long mode;
    unsigned long unknown_10;
    char *destination;
    unsigned long count;
};

// Slot 6: locks the voice buffer, converts `second` input records (stepping source by `third` bytes and output by
// 0x60 bytes) via func_0015C280, stores the record count, and unlocks the buffer.
long __stdcall Object_001E1610::func_0015C600(unsigned long first, unsigned long second, unsigned long third)
{
    char *data = 0;
    if (voice->slot4((void **)&data, 0) >= 0) {
        const char *src = (const char *)first;
        for (unsigned long i = 0; i < second; ++i) {
            func_0015C280(data, (const float *)src, mode);
            data += 0x60;
            src += third;
        }
        count = second;
        voice->slot5();
    }
    return 0;
}
