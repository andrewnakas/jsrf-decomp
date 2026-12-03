extern unsigned int data_00251EE4;
extern unsigned int data_00251EE8;
extern float data_00251EF4;
extern float data_00251EF8;

struct Repeat_0007A170 {
    int count;
    int limit;
};

struct Object_00079B50 {
    char unknown_000[0xf4];
    Repeat_0007A170 dpadUp;
    Repeat_0007A170 dpadDown;
    Repeat_0007A170 dpadRight;
    Repeat_0007A170 dpadLeft;
    Repeat_0007A170 stickUp;
    Repeat_0007A170 stickDown;
    Repeat_0007A170 stickRight;
    Repeat_0007A170 stickLeft;

    void func_0007A010();
    void func_0007A080();
    void func_0007A0B0();
    void func_0007A110();
    void func_0007A170();
};

// Single-pad input handler for Object_00079B50: dispatches confirm (func_0007A010), cancel (func_0007A080), and
// left/right navigation (func_0007A0B0 / func_0007A110) with accelerating hold-repeat timers (15 down to 10 frames).
void Object_00079B50::func_0007A170()
{
    if (data_00251EE8 & 4) {
        func_0007A010();
        return;
    }
    if (data_00251EE8 & 1) {
        func_0007A010();
        return;
    }
    if (data_00251EE8 & 8) {
        func_0007A080();
        return;
    }
    if (data_00251EE8 & 2) {
        func_0007A080();
        return;
    }

    if (data_00251EE4 & 0x1000) {
        if (++dpadUp.count > dpadUp.limit) {
            dpadUp.count = 0;
            if (--dpadUp.limit < 10) {
                dpadUp.limit = 10;
            }
        }
    } else {
        dpadUp.count = 0;
        dpadUp.limit = 15;
    }

    if (data_00251EF8 <= -0.5f) {
        if (stickUp.count == -1) {
            stickUp.count = 0;
        } else if (++stickUp.count > stickUp.limit) {
            stickUp.count = 0;
            if (--stickUp.limit < 10) {
                stickUp.limit = 10;
            }
        }
    } else {
        stickUp.count = -1;
        stickUp.limit = 15;
    }

    if (data_00251EE4 & 0x2000) {
        if (++dpadDown.count > dpadDown.limit) {
            dpadDown.count = 0;
            if (--dpadDown.limit < 10) {
                dpadDown.limit = 10;
            }
        }
    } else {
        dpadDown.count = 0;
        dpadDown.limit = 15;
    }

    if (data_00251EF8 >= 0.5f) {
        if (stickDown.count == -1) {
            stickDown.count = 0;
        } else if (++stickDown.count > stickDown.limit) {
            stickDown.count = 0;
            if (--stickDown.limit < 10) {
                stickDown.limit = 10;
            }
        }
    } else {
        stickDown.count = -1;
        stickDown.limit = 15;
    }

    if (data_00251EE8 & 0x4000) {
        func_0007A0B0();
    }
    if (data_00251EE4 & 0x4000) {
        if (++dpadLeft.count > dpadLeft.limit) {
            func_0007A0B0();
            dpadLeft.count = 0;
            if (--dpadLeft.limit < 10) {
                dpadLeft.limit = 10;
            }
        }
    } else {
        dpadLeft.count = 0;
        dpadLeft.limit = 15;
    }

    if (data_00251EF4 <= -0.5f) {
        if (stickLeft.count == -1) {
            stickLeft.count = 0;
            func_0007A0B0();
        } else if (++stickLeft.count > stickLeft.limit) {
            func_0007A0B0();
            stickLeft.count = 0;
            if (--stickLeft.limit < 10) {
                stickLeft.limit = 10;
            }
        }
    } else {
        stickLeft.count = -1;
        stickLeft.limit = 15;
    }

    if (data_00251EE8 & 0x8000) {
        func_0007A110();
    }
    if (data_00251EE4 & 0x8000) {
        if (++dpadRight.count > dpadRight.limit) {
            func_0007A110();
            dpadRight.count = 0;
            if (--dpadRight.limit < 10) {
                dpadRight.limit = 10;
            }
        }
    } else {
        dpadRight.count = 0;
        dpadRight.limit = 15;
    }

    if (data_00251EF4 >= 0.5f) {
        if (stickRight.count == -1) {
            stickRight.count = 0;
            func_0007A110();
        } else if (++stickRight.count > stickRight.limit) {
            func_0007A110();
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
