struct Object_001E2008 {
    long __stdcall func_001659E0();
    char unknown_00[0x14];
    unsigned char keys[256];
    int held[256];
    int repeat[256];
    char unknown_914[0x34];
    unsigned long idleCount;
    int repeatLimit;
};

// Updates key hold durations, release edges, repeat counters, and the saturated idle count.
long __stdcall Object_001E2008::func_001659E0()
{
    const unsigned char *input = keys;
    int *hold = held;
    int *repeats = repeat;
    bool idle = true;
    for (unsigned int i = 0; i < 256; ++i) {
        if (input[i]) {
            if (hold[i] > 0) ++hold[i];
            else hold[i] = 1;
            idle = false;
        } else if (hold[i] > 0) {
            hold[i] = -hold[i];
            idle = false;
        } else {
            hold[i] = 0;
        }
    }
    for (int i = 0; i < 256; ++i) {
        if (hold[i] == 1) {
            if (repeats[i]) repeats[i] = -repeats[i];
            else repeats[i] = 1;
        } else if (repeats[i] > 0) {
            ++repeats[i];
            if (repeats[i] > repeatLimit) repeats[i] = 0;
        } else {
            repeats[i] = 0;
        }
    }
    if (idle) {
        if (idleCount < (unsigned long)-1) ++idleCount;
    } else {
        idleCount = 0;
    }
    return 0;
}
