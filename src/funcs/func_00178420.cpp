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
__forceinline void copyOptions(ShortOptions &destination, const Options &source)
{
    destination.size = 40;
    destination.flags = source.flags;
    destination.value_08 = source.value_08;
    destination.value_0c = source.value_0c;
    destination.value_10 = source.value_10;
    destination.value_14 = source.value_14;
    destination.value_18 = source.value_18;
    destination.value_1c = source.value_1c;
    destination.value_20 = source.value_20;
    destination.value_24 = source.value_24;
}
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
// Applies file options and forwards a short record to the active interface.
long __stdcall Object_001E4020::func_00178420(void *argument)
{
    long result;
    if (second || first) {
        Options *options = (Options *)argument;
        if (options) {
            if (options->size == 40) {
                if (first) result = first->slot12(options);
                else result = second->slot10(options);
            }
            else if (options->size == 48) {
                if (options->flags & 256) value_38 = options->value_28;
                if (options->flags & 512) value_3c = options->value_2c;
                ShortOptions shortOptions;
                copyOptions(shortOptions, *options);
                if (first) result = first->slot12(&shortOptions);
                else result = second->slot10(&shortOptions);
            } else result = 0x80070057;
        } else result = 0x80070057;
    } else result = 0x800401f0;
    return result;
}
