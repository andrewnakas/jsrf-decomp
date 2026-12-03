struct Pair { unsigned long low, high; };
struct Options {
    unsigned long size;
    unsigned long flags;
    unsigned long value_08, value_0c, value_10, value_14;
    unsigned long value_18, value_1c;
    bool value_20;
    unsigned long value_24;
};

struct FirstInterface {
    virtual long __stdcall func_00175300(void *argument);
};
struct SecondInterface { virtual void slot0(); };

struct MemStream : FirstInterface, SecondInterface {
    virtual long __stdcall func_00175300(void *argument);
    char unknown_08[0x18];
    unsigned __int64 total;
    char unknown_28[0xc];
    int mode;
    unsigned long value_38, value_3c;
    unsigned __int64 value_40, value_48, value_50, value_58;
    bool value_60;
    unsigned long value_64;
};

// Reads selected stream options; unspecified zero lengths use the stream's total size.
long __stdcall MemStream::func_00175300(void *argument)
{
    long result;
    if (mode) {
        Options *options = (Options *)argument;
        if (options && options->size == 40) {
            unsigned long flags = options->flags;
            if (flags & 1) options->value_08 = (unsigned long)value_50;
            if (flags & 2) {
                unsigned __int64 length = value_58 ? value_58 : total;
                options->value_0c = (unsigned long)length;
            }
            if (flags & 4) options->value_10 = value_38;
            if (flags & 8) options->value_14 = (unsigned long)value_40;
            if (flags & 16) {
                unsigned __int64 length = value_48 ? value_48 : total;
                options->value_18 = (unsigned long)length;
            }
            if (flags & 64) options->value_1c = value_3c;
            if (flags & 32) options->value_20 = value_60;
            if (flags & 128) options->value_24 = value_64;
            result = 0;
        } else {
            result = 0x80070057;
        }
    } else {
        result = 0x800401f0;
    }
    return result;
}
