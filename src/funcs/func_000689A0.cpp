// One controller's state (0x40 bytes): the buttons held and newly pressed, and the left stick.
struct Entry_00251DE4 {
    unsigned int held;
    unsigned int pressed;
    char unknown_08[8];
    float stickX;
    float stickY;
    char unknown_18[0x28];
};

extern Entry_00251DE4 data_00251DE4[];
extern int data_00251F20;

// An auto-repeat: frames held and the frames to wait before the next step.
struct Repeat_000689A0 {
    int count;
    int limit;
};

// The node class whose table is at 0x1CB0F8 (constructor 0x67B60, destructor 0x67980).
struct Object_00067980 {
    char unknown_000[0x61c];
    Repeat_000689A0 dpadUp;
    Repeat_000689A0 dpadDown;
    Repeat_000689A0 dpadRight;
    Repeat_000689A0 dpadLeft;
    Repeat_000689A0 stickUp;
    Repeat_000689A0 stickDown;
    Repeat_000689A0 stickRight;
    Repeat_000689A0 stickLeft;

    void func_00068250();
    void func_00068570();
    void func_000685E0();
    void func_000686D0();
    void func_000687D0();
    void func_000688B0();
    void func_000689A0();
};

// Whether any of the four controllers has newly pressed one of the buttons in mask.
static __forceinline bool AnyPressed(unsigned int mask)
{
    return (data_00251DE4[0].pressed & mask) || (data_00251DE4[1].pressed & mask) ||
           (data_00251DE4[2].pressed & mask) || (data_00251DE4[3].pressed & mask);
}

// Whether any of the four controllers holds one of the buttons in mask.
static __forceinline bool AnyHeld(unsigned int mask)
{
    return (data_00251DE4[0].held & mask) || (data_00251DE4[1].held & mask) || (data_00251DE4[2].held & mask) ||
           (data_00251DE4[3].held & mask);
}

// Menu input over all four controllers: confirm (0x4 / 0x1) runs func_00068250 and records the first controller
// that pressed it in data_00251F20, cancel (0x8 / 0x2) runs func_00068570, and the d-pad and the left stick move the
// cursor up (func_000685E0), down (func_000686D0), left (func_000687D0) and right (func_000688B0), repeating while
// held: first after 15 frames, then a frame sooner each step down to 10.
void Object_00067980::func_000689A0()
{
    if (AnyPressed(4)) {
        func_00068250();
        for (unsigned int i = 0; i < 4; i++) {
            if (data_00251DE4[i].pressed & 5) {
                data_00251F20 = i;
                break;
            }
        }
        return;
    }
    if (AnyPressed(1)) {
        func_00068250();
        for (unsigned int i = 0; i < 4; i++) {
            if (data_00251DE4[i].pressed & 5) {
                data_00251F20 = i;
                break;
            }
        }
        return;
    }
    if (AnyPressed(8)) {
        func_00068570();
        return;
    }
    if (AnyPressed(2)) {
        func_00068570();
        return;
    }

    if (AnyPressed(0x1000)) {
        func_000685E0();
        return;
    }
    if (AnyHeld(0x1000)) {
        if (++dpadUp.count > dpadUp.limit) {
            func_000685E0();
            dpadUp.count = 0;
            if (--dpadUp.limit < 10) {
                dpadUp.limit = 10;
            }
            return;
        }
    } else {
        dpadUp.count = 0;
        dpadUp.limit = 15;
    }
    if (data_00251DE4[0].stickY <= -0.5f || data_00251DE4[1].stickY <= -0.5f || data_00251DE4[2].stickY <= -0.5f ||
        data_00251DE4[3].stickY <= -0.5f) {
        if (stickUp.count == -1) {
            stickUp.count = 0;
            func_000685E0();
            return;
        }
        if (++stickUp.count > stickUp.limit) {
            func_000685E0();
            stickUp.count = 0;
            if (--stickUp.limit < 10) {
                stickUp.limit = 10;
            }
            return;
        }
    } else {
        stickUp.count = -1;
        stickUp.limit = 15;
    }

    if (AnyPressed(0x2000)) {
        func_000686D0();
        return;
    }
    if (AnyHeld(0x2000)) {
        if (++dpadDown.count > dpadDown.limit) {
            func_000686D0();
            dpadDown.count = 0;
            if (--dpadDown.limit < 10) {
                dpadDown.limit = 10;
            }
            return;
        }
    } else {
        dpadDown.count = 0;
        dpadDown.limit = 15;
    }
    if (data_00251DE4[0].stickY >= 0.5f || data_00251DE4[1].stickY >= 0.5f || data_00251DE4[2].stickY >= 0.5f ||
        data_00251DE4[3].stickY >= 0.5f) {
        if (stickDown.count == -1) {
            stickDown.count = 0;
            func_000686D0();
            return;
        }
        if (++stickDown.count > stickDown.limit) {
            func_000686D0();
            stickDown.count = 0;
            if (--stickDown.limit < 10) {
                stickDown.limit = 10;
            }
            return;
        }
    } else {
        stickDown.count = -1;
        stickDown.limit = 15;
    }

    if (AnyPressed(0x4000)) {
        func_000687D0();
        return;
    }
    if (AnyHeld(0x4000)) {
        if (++dpadLeft.count > dpadLeft.limit) {
            func_000687D0();
            dpadLeft.count = 0;
            if (--dpadLeft.limit < 10) {
                dpadLeft.limit = 10;
            }
            return;
        }
    } else {
        dpadLeft.count = 0;
        dpadLeft.limit = 15;
    }
    if (data_00251DE4[0].stickX <= -0.5f || data_00251DE4[1].stickX <= -0.5f || data_00251DE4[2].stickX <= -0.5f ||
        data_00251DE4[3].stickX <= -0.5f) {
        if (stickLeft.count == -1) {
            stickLeft.count = 0;
            func_000687D0();
            return;
        }
        if (++stickLeft.count > stickLeft.limit) {
            func_000687D0();
            stickLeft.count = 0;
            if (--stickLeft.limit < 10) {
                stickLeft.limit = 10;
            }
            return;
        }
    } else {
        stickLeft.count = -1;
        stickLeft.limit = 15;
    }

    if (AnyPressed(0x8000)) {
        func_000688B0();
        return;
    }
    if (AnyHeld(0x8000)) {
        if (++dpadRight.count > dpadRight.limit) {
            func_000688B0();
            dpadRight.count = 0;
            if (--dpadRight.limit < 10) {
                dpadRight.limit = 10;
            }
            return;
        }
    } else {
        dpadRight.count = 0;
        dpadRight.limit = 15;
    }
    if (data_00251DE4[0].stickX >= 0.5f || data_00251DE4[1].stickX >= 0.5f || data_00251DE4[2].stickX >= 0.5f ||
        data_00251DE4[3].stickX >= 0.5f) {
        if (stickRight.count == -1) {
            stickRight.count = 0;
            func_000688B0();
            return;
        }
        if (++stickRight.count > stickRight.limit) {
            func_000688B0();
            stickRight.count = 0;
            if (--stickRight.limit < 10) {
                stickRight.limit = 10;
            }
        }
    } else {
        stickRight.count = -1;
        stickRight.limit = 15;
    }
}
