extern "C" void *memcpy(void *destination, const void *source, unsigned int size);

// The system library's process heap, heap allocation and heap free.
void *__stdcall func_0014A838();
void *__stdcall func_001497DC(void *heap, unsigned long flags, unsigned long size);
int __stdcall func_0014A821(void *heap, unsigned long flags, void *memory);

// A WAVEFORMATEX: the size of the extra bytes after its 0x12-byte header is at +0x10.
struct Format {
    unsigned short tag;
    unsigned short channels;
    unsigned long rate;
    unsigned long bytesPerSecond;
    unsigned short alignment;
    unsigned short bits;
    unsigned short extraSize;
};

// The sound buffer class whose table is at 0x1E3B90.
struct Object_001E3B90 {
    virtual void slot0(); virtual void slot1(); virtual void slot2(); virtual void slot3();
    virtual void slot4(); virtual void slot5(); virtual void slot6(); virtual void slot7();
    virtual void slot8(); virtual void slot9(); virtual void slot10(); virtual void slot11();
    virtual void slot12(); virtual void slot13(); virtual void slot14(); virtual void slot15();
    virtual long __stdcall func_0016B8D0(const Format *format);

    char unknown_04[0x244];
    void *block;
};

// Slot 16: keeps a heap copy of the format (header and extra bytes) at +0x248, freeing the previous one.
// E_INVALIDARG without a format, E_OUTOFMEMORY when the copy cannot be allocated.
long __stdcall Object_001E3B90::func_0016B8D0(const Format *format)
{
    long result;
    if (format) {
        unsigned long size = format->extraSize + 0x12;
        if (block) {
            func_0014A821(func_0014A838(), 0, block);
            block = 0;
        }
        block = func_001497DC(func_0014A838(), 0, size);
        if (block)
            result = 0;
        else
            result = 0x8007000E;
        if (result >= 0)
            memcpy(block, format, size);
    } else {
        result = 0x80070057;
    }
    return result;
}
