// The mouse data the device returns (DirectInput's DIMOUSESTATE): three axes, then four buttons.
struct MouseState {
    long axes[3];
    unsigned char buttons[4];
};

// A counter per axis and per button.
struct MouseCounters {
    int axes[3];
    int buttons[4];
};

// The class whose table is at 0x1E2008.
struct Object_001E2008 {
    virtual void __stdcall slot0();

    long __stdcall func_00165AB0();

    char unknown_04[0x10];
    MouseState raw;
    char unknown_24[0xf0];
    MouseCounters counters;
    char unknown_130[0x3e4];
    MouseCounters repeats;
    char unknown_530[0x3f8];
    unsigned long axisCount;
    unsigned long buttonCount;
    char unknown_930[0x18];
    unsigned long idleFrames;
    int repeatLimit;
};

// Counts the held buttons up and turns the count of a released one negative for one frame; the buttons the device
// does not have are zeroed. Returns `idle`, or false when a button is held or was released.
static __forceinline bool UpdateButtons(const MouseState *raw, MouseCounters *state, const unsigned long &count,
                                         bool idle)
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
    for (; i < 4; ++i)
        state->buttons[i] = 0;
    return idle;
}

// The repeat counters: started by a press, back to 0 past `limit`, and turned negative when pressed while running.
static __forceinline void RepeatButtons(const MouseCounters *state, MouseCounters *repeat, const int &limit)
{
    for (unsigned long i = 0; i < 4; ++i) {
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

// The same for the axes (moving counts as held).
static __forceinline bool UpdateAxes(const MouseState *raw, MouseCounters *state, const unsigned long &count,
                                      bool idle)
{
    unsigned long i;
    for (i = 0; i < count; ++i) {
        if (raw->axes[i]) {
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
    for (; i < 3; ++i)
        state->axes[i] = 0;
    return idle;
}

// The same for the axes.
static __forceinline void RepeatAxes(const MouseCounters *state, MouseCounters *repeat, const int &limit)
{
    for (unsigned long i = 0; i < 3; ++i) {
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

// The mouse update: hold/release counters for the buttons the device has (the others zeroed) and their repeat
// counters, then the same for the axes (moving counts as held); counts idle frames while nothing was active.
long __stdcall Object_001E2008::func_00165AB0()
{
    MouseState *input = &raw;
    MouseCounters *state = &counters;
    MouseCounters *repeat = &repeats;
    bool idle = true;

    idle = UpdateButtons(input, state, buttonCount, idle);
    RepeatButtons(state, repeat, repeatLimit);
    idle = UpdateAxes(input, state, axisCount, idle);
    RepeatAxes(state, repeat, repeatLimit);

    if (idle)
    {
        if (idleFrames < 0xFFFFFFFF)
            ++idleFrames;
    }
    else
    {
        idleFrames = 0;
    }
    return 0;
}
