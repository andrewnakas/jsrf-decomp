extern unsigned int data_00251EE4;
extern unsigned int data_00251EE8;
extern float data_00251EF4;
extern float data_00251EF8;

struct Repeat_00079740 {
    int count;
    int limit;
};

struct Object_000780F0 {
    char unknown_000[0xd8];
    Repeat_00079740 dpadUp;
    Repeat_00079740 dpadDown;
    Repeat_00079740 dpadRight;
    Repeat_00079740 dpadLeft;
    Repeat_00079740 stickUp;
    Repeat_00079740 stickDown;
    Repeat_00079740 stickRight;
    Repeat_00079740 stickLeft;

    void func_00078CC0();
    void func_00079030();
    void func_000790D0();
    void func_00079140();
    void func_00079360();
    void func_00079440();
    void func_00079520();
    void func_00079630();
    void func_00079740();
};

// Single-pad input handler for Object_000780F0: dispatches confirm (func_00078CC0), cancel (func_00079030),
// up/down/left/right navigation (func_00079360/79440/79520/79630) with repeat timers, and L/R page triggers
// (func_000790D0/79140).
void Object_000780F0::func_00079740()
{
    if (data_00251EE8 & 4) {
        func_00078CC0();
        return;
    }
    if (data_00251EE8 & 1) {
        func_00078CC0();
        return;
    }
    if (data_00251EE8 & 8) {
        func_00079030();
        return;
    }
    if (data_00251EE8 & 2) {
        func_00079030();
        return;
    }

    if (data_00251EE8 & 0x1000) {
        func_00079360();
        return;
    }
    if (data_00251EE4 & 0x1000) {
        if (++dpadUp.count > dpadUp.limit) {
            func_00079360();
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
            func_00079360();
            return;
        }
        if (++stickUp.count > stickUp.limit) {
            func_00079360();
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
        func_00079440();
        return;
    }
    if (data_00251EE4 & 0x2000) {
        if (++dpadDown.count > dpadDown.limit) {
            func_00079440();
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
            func_00079440();
            return;
        }
        if (++stickDown.count > stickDown.limit) {
            func_00079440();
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
        func_00079520();
        return;
    }
    if (data_00251EE4 & 0x4000) {
        if (++dpadLeft.count > dpadLeft.limit) {
            func_00079520();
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
            func_00079520();
            return;
        }
        if (++stickLeft.count > stickLeft.limit) {
            func_00079520();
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
        func_00079630();
        return;
    }
    if (data_00251EE4 & 0x8000) {
        if (++dpadRight.count > dpadRight.limit) {
            func_00079630();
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
            func_00079630();
            return;
        }
        if (++stickRight.count > stickRight.limit) {
            func_00079630();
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

    if (data_00251EE8 & 0x100) {
        func_000790D0();
        return;
    }
    if (data_00251EE8 & 0x200) {
        func_00079140();
    }
}
