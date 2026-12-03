extern "C" void *__cdecl memset(void *, int, unsigned int);
struct Options {
    unsigned long size, flags, value_08, value_0c, value_10, value_14, value_18, value_1c;
    bool value_20;
    unsigned long value_24, value_28, value_2c;
};
struct ShortOptions {
    unsigned long size, flags, value_08, value_0c, value_10, value_14, value_18, value_1c;
    bool value_20;
    unsigned long value_24;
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
    virtual long __stdcall slot10(void *);
    virtual long __stdcall slot11(void *);
    virtual long __stdcall slot12(void *);
    virtual long __stdcall slot13(void *);
};
struct Object_001E4020 {
    virtual void slot0();
    char unknown_04[8];
    Inner *first, *second;
    char unknown_14[0x24];
    unsigned long value_38, value_3c;
    virtual long __stdcall func_00178420(void *);
    virtual long __stdcall func_00178520(void *);
};
// Reads file options and includes the selected extended fields.
long __stdcall Object_001E4020::func_00178520(void *argument)
{
    long result;
    if (second || first) {
        Options *options = (Options *)argument;
        if (options && (options->size == 16 || options->size == 40 || options->size == 48)) {
            ShortOptions shortOptions;
            memset(&shortOptions, 0, sizeof(shortOptions));
            shortOptions.flags = options->flags;
            shortOptions.size = 40;
            if (first) result = first->slot13(&shortOptions);
            else result = second->slot11(&shortOptions);
            if (result >= 0) {
                options->value_08 = shortOptions.value_08;
                options->value_0c = shortOptions.value_0c;
                options->value_10 = shortOptions.value_10;
                options->value_14 = shortOptions.value_14;
                options->value_18 = shortOptions.value_18;
                options->value_1c = shortOptions.value_1c;
                options->value_20 = shortOptions.value_20;
                options->value_24 = shortOptions.value_24;
                if (options->flags & 256) options->value_28 = value_38;
                if (options->flags & 512) options->value_2c = value_3c;
            }
        } else result = 0x80070057;
    } else result = 0x800401f0;
    return result;
}
