struct SoundBuffer;
long __stdcall func_0019F214(SoundBuffer *, unsigned long);
long __stdcall func_0019F1F4(SoundBuffer *, unsigned long *, unsigned long *);
struct SoundBuffer {
    long seek(unsigned long n) { return func_0019F214(this, n); }
    long position(unsigned long *play, unsigned long *write) { return func_0019F1F4(this, play, write); }
};
struct Format { char unknown_00[8]; unsigned long bytesPerSecond; unsigned short alignment; };
struct Worker {
    virtual void slot0(); virtual void slot1(); virtual void slot2(); virtual void slot3(); virtual void slot4();
    virtual long __stdcall slot5();
};
struct Object_001E3B90 {
    virtual void slot0();
    char unknown_04[0xc]; SoundBuffer *buffer;
    char unknown_14[0x234]; Format *format;
    char unknown_24c[0x28]; unsigned long pending, start, end;
    char unknown_280[8]; unsigned long position;
    char unknown_28c[0x6d4]; Worker *worker;
    virtual long __stdcall func_0016C310(void *, void *);
};

// Converts a millisecond offset to an aligned byte position and seeks from the selected origin.
long __stdcall Object_001E3B90::func_0016C310(void *argument1, void *argument2)
{
    long result;
    if (buffer) {
        long offset = (long)argument1;
        unsigned long amount = (unsigned long)((__int64)offset * format->bytesPerSecond / 1000);
        if (worker)
            worker->slot5();
        pending = 0;
        if (!argument2) {
            unsigned long target = start + amount;
            unsigned long alignment = format->alignment > 0x40 ? format->alignment : 0x40;
            target = target / alignment * alignment;
            if (target >= end)
                target = end - alignment;
            position = target;
            result = buffer->seek(target);
        } else if (argument2 == (void *)1) {
            if (offset) {
                unsigned long current;
                result = buffer->position(&current, 0);
                if (result >= 0) {
                    unsigned long target = current - start + amount;
                    unsigned long alignment = format->alignment > 0x40 ? format->alignment : 0x40;
                    target = target / alignment * alignment;
                    if (target >= end)
                        target = end - alignment;
                    position = target;
                    result = buffer->seek(target);
                }
            } else {
                result = buffer->seek(position);
            }
        } else if (argument2 == (void *)2) {
            unsigned long target = end + amount;
            unsigned long alignment = format->alignment > 0x40 ? format->alignment : 0x40;
            target = target / alignment * alignment;
            if (target >= end)
                target = end - alignment;
            position = target;
            result = buffer->seek(target);
        } else {
            result = 0x80070057;
        }
    } else
        result = 0x800401f0;
    return result;
}
