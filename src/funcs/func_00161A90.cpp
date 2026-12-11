struct Device {
    virtual void slot0(); virtual void slot1(); virtual void slot2(); virtual void slot3();
    virtual void slot4(); virtual void slot5(); virtual void slot6(); virtual void slot7();
    virtual void slot8(); virtual void slot9(); virtual void slot10(); virtual void slot11();
    virtual long __stdcall slot12();
};
struct MGameInput8 {
    virtual void slot0();
    char unknown_04[0x10]; unsigned int interval, counter;
    char unknown_1c[8]; void *inner;
    char allocator; Device **first, **last, **end;
    long __stdcall func_00161920();
    long __stdcall func_00161A90();
};

// Polls the input list, refreshing device enumeration at the configured interval.
long __stdcall MGameInput8::func_00161A90()
{
    long result;
    if (inner) {
        result = 0;
        if (interval && ++counter >= interval) {
            counter = 0;
            result = func_00161920();
        }
        if (result >= 0) {
            long poll = 0;
            for (Device **at = first; at != last; ++at) {
                if (*at) poll = (*at)->slot12();
                if (poll < 0) break;
            }
            if (poll < 0) result = poll;
        }
    } else
        result = 0x800401f0;
    return result;
}
