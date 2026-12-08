struct Stream {
    virtual void slot0();
    virtual unsigned long __stdcall slot1();
    virtual unsigned long __stdcall slot2();
    virtual long __stdcall slot3(void *);
    virtual long __stdcall slot4(void *, unsigned long, void *, void *);
    virtual long __stdcall slot5(unsigned long, unsigned long);
    virtual long __stdcall slot6(unsigned __int64 *);
};
struct Object_001E3FB0 {
    virtual void slot0();
    char unknown_04[8];
    Stream *inner;
    unsigned long first;
    unsigned long last;
    virtual long __stdcall func_00176F70(void *argument1, void *argument2, void *argument3, void *argument4);
};
// Clamps the inner stream position to [first, last] and reads up to the end of the sub-range.
long __stdcall Object_001E3FB0::func_00176F70(void *argument1, void *argument2, void *argument3, void *argument4)
{
    long result;
    if (inner) {
        unsigned __int64 position;
        result = inner->slot6(&position);
        if (result >= 0) {
            if (position < first) {
                inner->slot5(first, 0);
                position = first;
            } else if (position > last) {
                inner->slot5(last, 0);
                position = last;
            }
            if (argument1 && argument2) {
                if (position + (unsigned long)argument2 >= last)
                    argument2 = (void *)(unsigned long)(last - position);
                if (argument2) {
                    result = inner->slot4(argument1, (unsigned long)argument2, argument3, argument4);
                } else {
                    if (argument3)
                        *(unsigned long *)argument3 = 0;
                    result = 1;
                }
            } else {
                result = 0x80070057;
            }
        }
    } else {
        result = 0x800401f0;
    }
    return result;
}
