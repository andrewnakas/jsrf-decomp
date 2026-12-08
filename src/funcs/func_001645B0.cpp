struct Item {
    virtual void slot0();
    virtual unsigned long __stdcall slot1();
    virtual unsigned long __stdcall slot2();
};
struct State {
    long value, value_04, value_08, value_0c;
    void *block;
    unsigned long value_14;
};
struct Summary {
    unsigned long size, flags, value, value_0c, value_10, value_14;
    State *states;
};
struct Object_001E19E0 {
    virtual void slot0();
    char unknown_04[8];
    void *ready;
    char unknown_10[0x104];
    unsigned long count;
    char unknown_118[0x20];
    State *states;
    long __stdcall func_00164350(void *, void *, void *);
    virtual long __stdcall func_001645B0(void *);
};
// Polls each key's state into the summary bitmasks and optionally returns the state array.
long __stdcall Object_001E19E0::func_001645B0(void *argument)
{
    long result;
    if (ready) {
        Summary *summary = (Summary *)argument;
        if (summary && summary->size == sizeof(Summary)) {
            State *state = states;
            summary->value = 0;
            summary->value_0c = 0;
            summary->value_10 = 0;
            summary->value_14 = 0;
            summary->states = 0;
            for (unsigned long i = 0; i < count; ++i) {
                func_00164350((void *)i, &state[i], (void *)summary->flags);
                if ((summary->flags & 1) && state[i].value)
                    summary->value |= 1 << i;
                if ((summary->flags & 2) && state[i].value_04)
                    summary->value_0c |= 1 << i;
                if ((summary->flags & 4) && state[i].value_08)
                    summary->value_10 |= 1 << i;
                if ((summary->flags & 8) && state[i].value_0c)
                    summary->value_14 |= 1 << i;
            }
            if (summary->flags & 0x10)
                summary->states = state;
            result = 0;
        } else {
            result = 0x80070057;
        }
    } else {
        result = 0x800401f0;
    }
    return result;
}
