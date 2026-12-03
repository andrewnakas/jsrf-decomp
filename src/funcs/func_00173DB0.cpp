extern "C" void *__cdecl memset(void *, int, unsigned int);
struct Info { unsigned long unknown_00, size, unknown_08, offset, unknown_10; };
struct Options {
    unsigned long size, flags;
    unsigned long unknown_08[6];
    unsigned char fill;
    char unknown_21[15];
};
struct Inner {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual long __stdcall slot4(void *, unsigned long, unsigned long *, unsigned long);
    virtual long __stdcall slot5(unsigned long, unsigned long);
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual long __stdcall slot11(Options *);
};
struct Object_001E3DE4 {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual long __stdcall slot6(Info *);
    char unknown_04[8];
    Inner *inner;
    void *source;
    unsigned long position;
    virtual long __stdcall func_00173DB0(void *, void *, void *, void *);
};
// Reads this RIFF node's data and optionally fills the rest of the requested buffer.
long __stdcall Object_001E3DE4::func_00173DB0(void *argument1, void *argument2, void *argument3, void *argument4)
{
    Info info;
    long result = slot6(&info);
    if (result >= 0) {
        if ((unsigned long)argument4 & 8) { position = 0; argument4 = (void *)((unsigned long)argument4 & ~8); }
        result = inner->slot5(info.offset + position, 0);
        if (result >= 0) {
            unsigned long count = (unsigned long)argument2;
            unsigned long read;
            result = inner->slot4(argument1, count < info.size ? count : info.size, &read, (unsigned long)argument4);
            if (result >= 0) {
                position += read;
                if (((unsigned long)argument4 & 16) && read < count) {
                    unsigned long remaining = count - read;
                    Options options;
                    memset(&options, 0, sizeof(options));
                    options.size = 48;
                    options.flags = 32;
                    result = inner->slot11(&options);
                    if (result >= 0) {
                        memset((char *)argument1 + read, options.fill, remaining);
                        read += remaining;
                    }
                }
                if (argument3) *(unsigned long *)argument3 = read;
            }
        }
    }
    return result;
}
