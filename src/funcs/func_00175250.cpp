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
    virtual long __stdcall func_00175250(void *argument);
};
struct SecondInterface { virtual void slot0(); };

struct MemStream : FirstInterface, SecondInterface {
    virtual long __stdcall func_00175250(void *argument);
    char unknown_08[0x2c];
    int mode;
    unsigned long value_38, value_3c;
    Pair value_40, value_48, value_50, value_58;
    bool value_60;
    unsigned long value_64;
};

// Applies the selected fields of a 40-byte options record to an initialised stream.
long __stdcall MemStream::func_00175250(void *argument)
{
    long result;
    if (mode) {
        Options *options = (Options *)argument;
        if (options && options->size == 40) {
            if (options->flags & 1) { value_50.low = options->value_08; value_50.high = 0; }
            if (options->flags & 2) { value_58.low = options->value_0c; value_58.high = 0; }
            if (options->flags & 4) value_38 = options->value_10;
            if (options->flags & 8) { value_40.low = options->value_14; value_40.high = 0; }
            if (options->flags & 16) { value_48.low = options->value_18; value_48.high = 0; }
            if (options->flags & 64) value_3c = options->value_1c;
            if (options->flags & 32) value_60 = options->value_20;
            if (options->flags & 128) value_64 = options->value_24;
            result = 0;
        } else {
            result = 0x80070057;
        }
    } else {
        result = 0x800401f0;
    }
    return result;
}
