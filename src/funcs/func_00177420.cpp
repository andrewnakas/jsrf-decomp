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

// Applies extended options locally and forwards the short record to the underlying stream.
long __stdcall Object_001E3FE4::func_00177420(void *argument)
{
    if (inner) {
        Options *options = (Options *)argument;
        if (options) {
            if (options->size == 16)
                return inner->slot10(options);
            if (options->size == 40) {
                if (options->flags & 4) value_10 = options->value_10;
                if (options->flags & 8) value_14 = options->value_14;
                if (options->flags & 16) value_18 = options->value_18;
                if (options->flags & 64) value_1c = options->value_1c;
                if (options->flags & 32) value_24 = options->value_20;
                if (options->flags & 128) value_20 = options->value_24;
                ShortOptions shortOptions;
                shortOptions.size = 16;
                shortOptions.flags = options->flags;
                shortOptions.value_08 = options->value_08;
                shortOptions.value_0c = options->value_0c;
                return inner->slot10(&shortOptions);
            }
        }
        return 0x80070057;
    }
    return 0x800401f0;
}
