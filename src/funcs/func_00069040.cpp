extern unsigned int data_00251EE4;
extern unsigned int data_00251EE8;
extern float data_00251EF4;
extern float data_00251EF8;

struct Repeat_00069040 {
    int count;
    int limit;
};

struct Object_00067980 {
    char unknown_000[0x61c];
    Repeat_00069040 dpadUp;
    Repeat_00069040 dpadDown;
    Repeat_00069040 dpadRight;
    Repeat_00069040 dpadLeft;
    Repeat_00069040 stickUp;
    Repeat_00069040 stickDown;
    Repeat_00069040 stickRight;
    Repeat_00069040 stickLeft;

    void func_00068250();
    void func_00068570();
    void func_000685E0();
    void func_000686D0();
    void func_000687D0();
    void func_000688B0();
    void func_00069040();
};

// Single-pad input handler for Object_00067980: dispatches confirm (func_00068250), cancel (func_00068570), and
// up/down/left/right navigation (func_000685E0/686D0/687D0/688B0) with accelerating hold-repeat timers (15 down to 10).
void Object_00067980::func_00069040()
{
    if (data_00251EE8 & 4) {
        func_00068250();
        return;
    }
    if (data_00251EE8 & 1) {
        func_00068250();
        return;
    }
    if (data_00251EE8 & 8) {
        func_00068570();
        return;
    }
    if (data_00251EE8 & 2) {
        func_00068570();
        return;
    }

    if (data_00251EE8 & 0x1000) {
        func_000685E0();
        return;
    }
    if (data_00251EE4 & 0x1000) {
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

    if (data_00251EF8 <= -0.5f) {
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

    if (data_00251EE8 & 0x2000) {
        func_000686D0();
        return;
    }
    if (data_00251EE4 & 0x2000) {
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

    if (data_00251EF8 >= 0.5f) {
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

    if (data_00251EE8 & 0x4000) {
        func_000687D0();
        return;
    }
    if (data_00251EE4 & 0x4000) {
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

    if (data_00251EF4 <= -0.5f) {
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

    if (data_00251EE8 & 0x8000) {
        func_000688B0();
        return;
    }
    if (data_00251EE4 & 0x8000) {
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

    if (data_00251EF4 >= 0.5f) {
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
            return;
        }
    } else {
        stickRight.count = -1;
        stickRight.limit = 15;
    }
}
