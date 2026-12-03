struct Format {
    unsigned short unknown_00[4];
    unsigned long bytesPerSecond;
    unsigned short alignment;
};
struct SoundBuffer;
long __stdcall func_0019F1F4(SoundBuffer *, unsigned long *, unsigned long *);
struct SoundBuffer {
    long position(unsigned long *play, unsigned long *write) { return func_0019F1F4(this, play, write); }
};
struct Source {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual long __stdcall slot5(unsigned long, unsigned long);
    virtual long __stdcall slot6(unsigned __int64 *);
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual void slot16();
    virtual void slot17();
    virtual void slot18();
    virtual void slot19();
    virtual void slot20();
    virtual long __stdcall slot21(unsigned long, unsigned long *, unsigned long *);
};
struct Signal {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual long __stdcall slot5();
};
struct Record { unsigned long unknown; unsigned long positionLow, positionHigh; unsigned long other[3]; };
struct Object_001E3C08 {
    virtual void slot0();
    char unknown_04[0xc];
    SoundBuffer *buffer;
    char unknown_14[0xe0];
    Format *format;
    char unknown_f8[0x28];
    unsigned long blockSize;
    char unknown_124[8];
    Source *source;
    char unknown_130[0x250];
    unsigned long flags;
    Record records[3];
    char unknown_3cc[0x46c];
    Signal *signal;
    virtual long __stdcall func_00170970(void *, void *);
    virtual long __stdcall func_0016FEE0(void *, void *);
};
// Seeks the source to an aligned stream offset and clears the pending-position flag.
long __stdcall Object_001E3C08::func_0016FEE0(void *argument1, void *argument2)
{
    if (source) {
        if (signal) signal->slot5();
        unsigned long offset = (unsigned long)((__int64)format->bytesPerSecond * (int)argument1 / 1000);
        unsigned long start;
        unsigned long length;
        source->slot21(0, &start, &length);
        if ((unsigned long)argument2 == 1) {
            unsigned __int64 position;
            source->slot6(&position);
            offset += (unsigned long)(position - start);
        } else if ((unsigned long)argument2 == 2) offset += length;
        unsigned long alignment = format->alignment > 64 ? format->alignment : 64;
        offset = offset / alignment * alignment;
        offset = offset < length ? offset : length;
        long result = source->slot5((unsigned long)start + offset, 0);
        flags &= ~16;
        return result;
    }
    return 0x800401f0;
}
