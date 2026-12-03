int func_00119540(int group, int index, void *position);

struct Game {
    int func_000127E0(int index);
};

extern Game *data_0022FCE0;

struct Entry_00251DE4 {
    unsigned int held;
    unsigned int pressed;
    char unknown_08[8];
    float stickX;
    float stickY;
    char unknown_18[0x28];
};

extern Entry_00251DE4 data_00251DE4[];

struct Repeat_0007A170 {
    int count;
    int limit;
};

struct Object_00079B50 {
    char unknown_000[0x98];
    int handle;
    char unknown_09c[0x54];
    int state;
    Repeat_0007A170 dpadUp;
    Repeat_0007A170 dpadDown;
    Repeat_0007A170 dpadRight;
    Repeat_0007A170 dpadLeft;
    Repeat_0007A170 stickUp;
    Repeat_0007A170 stickDown;
    Repeat_0007A170 stickRight;
    Repeat_0007A170 stickLeft;

    void func_0007A010();
    void func_0007A0B0();
    void func_0007A110();
    void func_0007A4E0();
};

// Multi-pad input handler for Object_00079B50: scans all four enabled pads (game values 0x1bc..0x1bf) for confirm,
// cancel (inlined state-5/sound-8-2), and left/right hold-repeat navigation.
void Object_00079B50::func_0007A4E0()
{
    for (int i = 0; i < 4; i++) {
        if (data_0022FCE0->func_000127E0(i + 0x1bc) <= 0) {
            continue;
        }
        if (data_00251DE4[i].pressed & 4) {
            func_0007A010();
            return;
        }
        if (data_00251DE4[i].pressed & 1) {
            func_0007A010();
            return;
        }
        if (data_00251DE4[i].pressed & 8) {
            if (state == 3 && handle == 0) {
                state = 5;
                func_00119540(8, 2, 0);
            }
            return;
        }
        if (data_00251DE4[i].pressed & 2) {
            if (state == 3 && handle == 0) {
                state = 5;
                func_00119540(8, 2, 0);
            }
            return;
        }

        if (data_00251DE4[i].held & 0x1000) {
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

        if (data_00251DE4[i].stickY <= -0.5f) {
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

        if (data_00251DE4[i].held & 0x2000) {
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

        if (data_00251DE4[i].stickY >= 0.5f) {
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

        if (data_00251DE4[i].pressed & 0x4000) {
            func_0007A0B0();
        }
        if (data_00251DE4[i].held & 0x4000) {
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

        if (data_00251DE4[i].stickX <= -0.5f) {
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

        if (data_00251DE4[i].pressed & 0x8000) {
            func_0007A110();
        }
        if (data_00251DE4[i].held & 0x8000) {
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

        if (data_00251DE4[i].stickX >= 0.5f) {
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
}
