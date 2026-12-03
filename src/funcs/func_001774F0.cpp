extern "C" void *__cdecl memset(void *destination, int value, unsigned int size);
struct Options {
    unsigned long size, flags;
    unsigned long value_08, value_0c, value_10, value_14;
    unsigned long value_18, value_1c;
    bool value_20;
    unsigned long value_24;
};
struct ShortOptions {
    unsigned long size, flags, value_08, value_0c;
};
struct Inner {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual long __stdcall slot10(void *options);
    virtual long __stdcall slot11(ShortOptions *options);
};
struct Object_001E3FE4 {
    virtual long __stdcall func_00177420(void *argument);
    virtual long __stdcall func_001774F0(void *argument);
    char unknown_04[8];
    Inner *inner;
    unsigned long value_10, value_14, value_18, value_1c, value_20;
    bool value_24;
};

// Reads the underlying short options and fills the selected extended fields.
long __stdcall Object_001E3FE4::func_001774F0(void *argument)
{
    long result;
    if (inner) {
        Options *options = (Options *)argument;
        if (options && (options->size == 16 || options->size == 40)) {
            ShortOptions shortOptions;
            memset(&shortOptions, 0, sizeof(shortOptions));
            shortOptions.size = 16;
            shortOptions.flags = 3;
            result = inner->slot11(&shortOptions);
            if (result >= 0) {
                unsigned long flags = options->flags;
                if (flags & 1) options->value_08 = shortOptions.value_08;
                if (flags & 2) options->value_0c = shortOptions.value_0c;
                if (flags & 4) options->value_10 = value_10;
                if (flags & 8) options->value_14 = value_14;
                if (flags & 16) options->value_18 = value_18 ? value_18 : shortOptions.value_0c;
                if (flags & 64) options->value_1c = value_1c;
                if (flags & 32) options->value_20 = value_24;
                if (flags & 128) options->value_24 = value_20;
            }
        } else {
            result = 0x80070057;
        }
    } else {
        result = 0x800401f0;
    }
    return result;
}
