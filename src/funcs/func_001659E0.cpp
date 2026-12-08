// The class whose table is at 0x1E2008.
struct Object_001E2008 {
    virtual void __stdcall slot0();

    long __stdcall func_001659E0();

    char unknown_04[0x10];
    unsigned char table1[0x100];
    char table2[0x400];
    char table3[0x400];
    char unknown_914[0x34];
    unsigned long idleFrames;
    int repeatLimit;
};

// Updates hold/release counters and repeat counters for all 256 keyboard keys in table1/table2/table3,
// incrementing idleFrames when no key was active.
long __stdcall Object_001E2008::func_001659E0()
{
    unsigned char *raw = table1;
    int *state = (int *)table2;
    int *repeat = (int *)table3;
    bool idle = true;
    unsigned long i;

    for (i = 0; i < 0x100; ++i) {
        if (raw[i]) {
            if (state[i] > 0)
                ++state[i];
            else
                state[i] = 1;
            idle = false;
        } else {
            if (state[i] > 0) {
                state[i] = -state[i];
                idle = false;
            } else {
                state[i] = 0;
            }
        }
    }

    for (i = 0; i < 0x100; ++i) {
        if (state[i] == 1) {
            if (repeat[i] != 0)
                repeat[i] = -repeat[i];
            else
                repeat[i] = 1;
        } else {
            if (repeat[i] > 0) {
                ++repeat[i];
                if (repeat[i] > repeatLimit)
                    repeat[i] = 0;
            } else {
                repeat[i] = 0;
            }
        }
    }

    if (idle) {
        if (idleFrames < 0xFFFFFFFF)
            ++idleFrames;
    } else {
        idleFrames = 0;
    }
    return 0;
}
