// A joystick reading as the device delivers it: six axes, two sliders, four POV hats and 32 buttons.
struct Joystick_001656D0 {
    long axes[6];
    long sliders[2];
    unsigned long povs[4];
    unsigned char buttons[32];
};

// One counter per joystick control, laid out like the reading: positive while held (frames), negative for the
// frame it was released.
struct Counters_001656D0 {
    int axes[6];
    int sliders[2];
    int povs[4];
    int buttons[32];
};

// The class whose table is at 0x1E2008.
struct Object_001E2008 {
    virtual void __stdcall slot0();

    long __stdcall func_001656D0();

    char unknown_04[0x10];
    unsigned char table1[0x100];
    char table2[0x400];
    char table3[0x400];
    char unknown_914[0x14];
    unsigned long axisCount;
    unsigned long buttonCount;
    unsigned long povCount;
    char unknown_934[0x14];
    unsigned long idleFrames;
    int repeatLimit;
};

// Counts the held buttons up and turns a released one's count negative for one frame; the rest are zeroed.
static __forceinline bool UpdateButtons(const Joystick_001656D0 *raw, Counters_001656D0 *state,
                                         const unsigned long &count, bool idle)
{
    unsigned long i;
    for (i = 0; i < count; ++i) {
        if (raw->buttons[i]) {
            if (state->buttons[i] > 0)
                ++state->buttons[i];
            else
                state->buttons[i] = 1;
            idle = false;
        } else {
            if (state->buttons[i] > 0) {
                state->buttons[i] = -state->buttons[i];
                idle = false;
            } else {
                state->buttons[i] = 0;
            }
        }
    }
    for (; i < 32; ++i)
        state->buttons[i] = 0;
    return idle;
}

// The repeat counters: started by a press, back to 0 past `limit`, and turned negative when pressed while running.
static __forceinline void RepeatButtons(const Counters_001656D0 *state, Counters_001656D0 *repeat, const int &limit)
{
    for (unsigned long i = 0; i < 32; ++i) {
        if (state->buttons[i] == 1) {
            if (repeat->buttons[i] != 0)
                repeat->buttons[i] = -repeat->buttons[i];
            else
                repeat->buttons[i] = 1;
        } else {
            if (repeat->buttons[i] > 0) {
                ++repeat->buttons[i];
                if (repeat->buttons[i] > limit)
                    repeat->buttons[i] = 0;
            } else {
                repeat->buttons[i] = 0;
            }
        }
    }
}

static __forceinline void RepeatAxes(const Counters_001656D0 *state, Counters_001656D0 *repeat, const int &limit)
{
    for (unsigned long i = 0; i < 6; ++i) {
        if (state->axes[i] == 1) {
            if (repeat->axes[i] != 0)
                repeat->axes[i] = -repeat->axes[i];
            else
                repeat->axes[i] = 1;
        } else {
            if (repeat->axes[i] > 0) {
                ++repeat->axes[i];
                if (repeat->axes[i] > limit)
                    repeat->axes[i] = 0;
            } else {
                repeat->axes[i] = 0;
            }
        }
    }
}

// The same for the two sliders, which are always there.
static __forceinline bool UpdateSliders(const Joystick_001656D0 *raw, Counters_001656D0 *state, bool idle)
{
    unsigned long i;
    for (i = 0; i < 2; ++i) {
        if (raw->sliders[i] != 0) {
            if (state->sliders[i] > 0)
                ++state->sliders[i];
            else
                state->sliders[i] = 1;
            idle = false;
        } else {
            if (state->sliders[i] > 0) {
                state->sliders[i] = -state->sliders[i];
                idle = false;
            } else {
                state->sliders[i] = 0;
            }
        }
    }
    return idle;
}

static __forceinline void RepeatSliders(const Counters_001656D0 *state, Counters_001656D0 *repeat, const int &limit)
{
    for (unsigned long i = 0; i < 2; ++i) {
        if (state->sliders[i] == 1) {
            if (repeat->sliders[i] != 0)
                repeat->sliders[i] = -repeat->sliders[i];
            else
                repeat->sliders[i] = 1;
        } else {
            if (repeat->sliders[i] > 0) {
                ++repeat->sliders[i];
                if (repeat->sliders[i] > limit)
                    repeat->sliders[i] = 0;
            } else {
                repeat->sliders[i] = 0;
            }
        }
    }
}

// The same for the point-of-view hats (0xffff: centred).
static __forceinline bool UpdatePovs(const Joystick_001656D0 *raw, Counters_001656D0 *state,
                                      const unsigned long &count, bool idle)
{
    unsigned long i;
    for (i = 0; i < count; ++i) {
        if ((unsigned short)raw->povs[i] != 0xffff) {
            if (state->povs[i] > 0)
                ++state->povs[i];
            else
                state->povs[i] = 1;
            idle = false;
        } else {
            if (state->povs[i] > 0) {
                state->povs[i] = -state->povs[i];
                idle = false;
            } else {
                state->povs[i] = 0;
            }
        }
    }
    for (; i < 4; ++i)
        state->povs[i] = 0;
    return idle;
}

static __forceinline void RepeatPovs(const Counters_001656D0 *state, Counters_001656D0 *repeat, const int &limit)
{
    for (unsigned long i = 0; i < 4; ++i) {
        if (state->povs[i] == 1) {
            if (repeat->povs[i] != 0)
                repeat->povs[i] = -repeat->povs[i];
            else
                repeat->povs[i] = 1;
        } else {
            if (repeat->povs[i] > 0) {
                ++repeat->povs[i];
                if (repeat->povs[i] > limit)
                    repeat->povs[i] = 0;
            } else {
                repeat->povs[i] = 0;
            }
        }
    }
}

// Joystick version of 0x1659E0: updates the hold/release counters (state) and repeat counters of the buttons, axes,
// sliders and POV hats the device has (the counts at +0x928..+0x930; the others are cleared), incrementing
// idleFrames when nothing was active. The axes are updated in the body: with that loop in a helper too, the compiler
// no longer keeps `raw` in a register (retail: ebp).
long __stdcall Object_001E2008::func_001656D0()
{
    Joystick_001656D0 *raw = (Joystick_001656D0 *)table1;
    Counters_001656D0 *state = (Counters_001656D0 *)table2;
    Counters_001656D0 *repeat = (Counters_001656D0 *)table3;
    bool idle = true;
    unsigned long i;

    idle = UpdateButtons(raw, state, buttonCount, idle);
    RepeatButtons(state, repeat, repeatLimit);

    for (i = 0; i < axisCount; ++i) {
        if (raw->axes[i] != 0) {
            if (state->axes[i] > 0)
                ++state->axes[i];
            else
                state->axes[i] = 1;
            idle = false;
        } else {
            if (state->axes[i] > 0) {
                state->axes[i] = -state->axes[i];
                idle = false;
            } else {
                state->axes[i] = 0;
            }
        }
    }
    for (; i < 6; ++i)
        state->axes[i] = 0;
    RepeatAxes(state, repeat, repeatLimit);

    idle = UpdateSliders(raw, state, idle);
    RepeatSliders(state, repeat, repeatLimit);

    idle = UpdatePovs(raw, state, povCount, idle);
    RepeatPovs(state, repeat, repeatLimit);

    if (idle) {
        if (idleFrames < 0xFFFFFFFF)
            ++idleFrames;
    } else {
        idleFrames = 0;
    }
    return 0;
}
