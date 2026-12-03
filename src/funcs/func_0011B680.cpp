struct Entry_0011B240 {
    int id;
    int unknown_04;
    int enabled;
    char unknown_0c[0x14];
};

// The key repeat of one direction: frames held and the frames to wait before the next step.
struct Repeat_0011B680 {
    int count;
    int delay;
};

// The menu of 24 entries (merged units name it after func_0011B240); its key repeats follow the entries.
struct Object_0011B240 {
    char unknown_00[0x5c];
    int index;
    char unknown_60[0x84];
    Entry_0011B240 entries[24];
    Repeat_0011B680 repeats[8];

    void func_0011B290();
    void func_0011B330();
    void func_0011B3A0();
};

struct Object_0011B2F0 {
    void func_0011B2F0();
};

// The class whose table is at 0x1D7D00 (destructor 0x11AC40).
struct Object_0011AC40 {
    void func_0011B680();
};

struct Game {
    int func_000127E0(int index);
};

extern Game *data_0022FCE0;
extern unsigned int data_00251EE4;
extern unsigned int data_00251EE8;
extern float data_00251EF4;
extern float data_00251EF8;

// The menu's input: buttons 4 or 1 choose the entry (func_0011B290); with game value 0x1b0 at 1, buttons 8 or 2
// leave (func_0011B2F0). Otherwise steps through the entries: up (0x1000), down (0x2000) and the stick's y only
// count their repeats; left (0x4000, or the stick's x at -0.5 or less) moves back with func_0011B330 and right
// (0x8000, or x at 0.5 or more) forward with func_0011B3A0, on the press and then each time the held frames pass
// the delay, which starts at 15 and shrinks by one per step down to 10.
void Object_0011AC40::func_0011B680()
{
    Object_0011B240 *menu = (Object_0011B240 *)this;
    if (data_00251EE8 & 4) {
        menu->func_0011B290();
        return;
    }
    if (data_00251EE8 & 1) {
        menu->func_0011B290();
        return;
    }
    if (data_0022FCE0->func_000127E0(0x1b0) == 1) {
        if (data_00251EE8 & 8) {
            ((Object_0011B2F0 *)this)->func_0011B2F0();
            return;
        }
        if (data_00251EE8 & 2) {
            ((Object_0011B2F0 *)this)->func_0011B2F0();
            return;
        }
    }
    if (data_00251EE4 & 0x1000) {
        if (++menu->repeats[0].count > menu->repeats[0].delay) {
            menu->repeats[0].count = 0;
            if (--menu->repeats[0].delay < 10) {
                menu->repeats[0].delay = 10;
            }
        }
    } else {
        menu->repeats[0].count = 0;
        menu->repeats[0].delay = 15;
    }
    if (data_00251EF8 <= -0.5f) {
        if (menu->repeats[4].count == -1) {
            menu->repeats[4].count = 0;
        } else if (++menu->repeats[4].count > menu->repeats[4].delay) {
            menu->repeats[4].count = 0;
            if (--menu->repeats[4].delay < 10) {
                menu->repeats[4].delay = 10;
            }
        }
    } else {
        menu->repeats[4].count = -1;
        menu->repeats[4].delay = 15;
    }
    if (data_00251EE4 & 0x2000) {
        if (++menu->repeats[1].count > menu->repeats[1].delay) {
            menu->repeats[1].count = 0;
            if (--menu->repeats[1].delay < 10) {
                menu->repeats[1].delay = 10;
            }
        }
    } else {
        menu->repeats[1].count = 0;
        menu->repeats[1].delay = 15;
    }
    if (data_00251EF8 >= 0.5f) {
        if (menu->repeats[5].count == -1) {
            menu->repeats[5].count = 0;
        } else if (++menu->repeats[5].count > menu->repeats[5].delay) {
            menu->repeats[5].count = 0;
            if (--menu->repeats[5].delay < 10) {
                menu->repeats[5].delay = 10;
            }
        }
    } else {
        menu->repeats[5].count = -1;
        menu->repeats[5].delay = 15;
    }
    if (data_00251EE8 & 0x4000) {
        menu->func_0011B330();
    }
    if (data_00251EE4 & 0x4000) {
        if (++menu->repeats[3].count > menu->repeats[3].delay) {
            menu->func_0011B330();
            menu->repeats[3].count = 0;
            if (--menu->repeats[3].delay < 10) {
                menu->repeats[3].delay = 10;
            }
        }
    } else {
        menu->repeats[3].count = 0;
        menu->repeats[3].delay = 15;
    }
    if (data_00251EF4 <= -0.5f) {
        if (menu->repeats[7].count == -1) {
            menu->repeats[7].count = 0;
            menu->func_0011B330();
        } else if (++menu->repeats[7].count > menu->repeats[7].delay) {
            menu->func_0011B330();
            menu->repeats[7].count = 0;
            if (--menu->repeats[7].delay < 10) {
                menu->repeats[7].delay = 10;
            }
        }
    } else {
        menu->repeats[7].count = -1;
        menu->repeats[7].delay = 15;
    }
    if (data_00251EE8 & 0x8000) {
        menu->func_0011B3A0();
    }
    if (data_00251EE4 & 0x8000) {
        if (++menu->repeats[2].count > menu->repeats[2].delay) {
            menu->func_0011B3A0();
            menu->repeats[2].count = 0;
            if (--menu->repeats[2].delay < 10) {
                menu->repeats[2].delay = 10;
            }
        }
    } else {
        menu->repeats[2].count = 0;
        menu->repeats[2].delay = 15;
    }
    if (data_00251EF4 >= 0.5f) {
        if (menu->repeats[6].count == -1) {
            menu->repeats[6].count = 0;
            menu->func_0011B3A0();
        } else if (++menu->repeats[6].count > menu->repeats[6].delay) {
            menu->func_0011B3A0();
            menu->repeats[6].count = 0;
            if (--menu->repeats[6].delay < 10) {
                menu->repeats[6].delay = 10;
            }
        }
    } else {
        menu->repeats[6].count = -1;
        menu->repeats[6].delay = 15;
    }
}
