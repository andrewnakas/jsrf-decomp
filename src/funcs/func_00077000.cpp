extern unsigned int data_00251EE4;
extern unsigned int data_00251EE8;
extern float data_00251EF4;
extern float data_00251EF8;

// An auto-repeat: frames held and the frames to wait before the next step.
struct Repeat_00077000 {
    int count;
    int delay;
};

struct Object_00074D60 {
    char unknown_000[0xa4];
    int active;
    char unknown_0a8[0x54];
    Repeat_00077000 repeats[8];

    void func_00075E90();
    void func_00076660();
    void func_00076850();
    void func_000769F0();
    void func_00076BA0();
    void func_00076DC0();
    void func_00077000();
};

// While +0xa4 is set, reads the pads (0x251EE4 held, 0x251EE8 pressed, sticks at 0x251EF4 / 0x251EF8): buttons 4 or 1
// pick (func_00075E90), 8 or 2 go back (func_00076660); up, down, left and right (buttons 0x1000, 0x2000, 0x4000 and
// 0x8000 or the stick past 0.5) move the pick (func_00076850, func_000769F0, func_00076BA0, func_00076DC0), repeating
// while held (first after 15 frames, then a frame sooner each time down to 10). Does at most one thing a frame.
void Object_00074D60::func_00077000()
{
    if (!active)
        return;
    if (data_00251EE8 & 4) {
        func_00075E90();
        return;
    }
    if (data_00251EE8 & 1) {
        func_00075E90();
        return;
    }
    if (data_00251EE8 & 8) {
        func_00076660();
        return;
    }
    if (data_00251EE8 & 2) {
        func_00076660();
        return;
    }
    if (data_00251EE8 & 4096) {
        func_00076850();
        return;
    }
    if (data_00251EE4 & 4096) {
        if (++repeats[0].count > repeats[0].delay) {
            func_00076850();
            repeats[0].count = 0;
            repeats[0].delay--;
            if (repeats[0].delay < 10)
                repeats[0].delay = 10;
            return;
        }
    } else {
        repeats[0].count = 0;
        repeats[0].delay = 15;
    }
    if (data_00251EF8 <= -0.5f) {
        if (repeats[4].count == -1) {
            repeats[4].count = 0;
            func_00076850();
            return;
        }
        if (++repeats[4].count > repeats[4].delay) {
            func_00076850();
            repeats[4].count = 0;
            repeats[4].delay--;
            if (repeats[4].delay < 10)
                repeats[4].delay = 10;
            return;
        }
    } else {
        repeats[4].count = -1;
        repeats[4].delay = 15;
    }
    if (data_00251EE8 & 8192) {
        func_000769F0();
        return;
    }
    if (data_00251EE4 & 8192) {
        if (++repeats[1].count > repeats[1].delay) {
            func_000769F0();
            repeats[1].count = 0;
            repeats[1].delay--;
            if (repeats[1].delay < 10)
                repeats[1].delay = 10;
            return;
        }
    } else {
        repeats[1].count = 0;
        repeats[1].delay = 15;
    }
    if (data_00251EF8 >= 0.5f) {
        if (repeats[5].count == -1) {
            repeats[5].count = 0;
            func_000769F0();
            return;
        }
        if (++repeats[5].count > repeats[5].delay) {
            func_000769F0();
            repeats[5].count = 0;
            repeats[5].delay--;
            if (repeats[5].delay < 10)
                repeats[5].delay = 10;
            return;
        }
    } else {
        repeats[5].count = -1;
        repeats[5].delay = 15;
    }
    if (data_00251EE8 & 16384) {
        func_00076BA0();
        return;
    }
    if (data_00251EE4 & 16384) {
        if (++repeats[3].count > repeats[3].delay) {
            func_00076BA0();
            repeats[3].count = 0;
            repeats[3].delay--;
            if (repeats[3].delay < 10)
                repeats[3].delay = 10;
            return;
        }
    } else {
        repeats[3].count = 0;
        repeats[3].delay = 15;
    }
    if (data_00251EF4 <= -0.5f) {
        if (repeats[7].count == -1) {
            repeats[7].count = 0;
            func_00076BA0();
            return;
        }
        if (++repeats[7].count > repeats[7].delay) {
            func_00076BA0();
            repeats[7].count = 0;
            repeats[7].delay--;
            if (repeats[7].delay < 10)
                repeats[7].delay = 10;
            return;
        }
    } else {
        repeats[7].count = -1;
        repeats[7].delay = 15;
    }
    if (data_00251EE8 & 32768) {
        func_00076DC0();
        return;
    }
    if (data_00251EE4 & 32768) {
        if (++repeats[2].count > repeats[2].delay) {
            func_00076DC0();
            repeats[2].count = 0;
            repeats[2].delay--;
            if (repeats[2].delay < 10)
                repeats[2].delay = 10;
            return;
        }
    } else {
        repeats[2].count = 0;
        repeats[2].delay = 15;
    }
    if (data_00251EF4 >= 0.5f) {
        if (repeats[6].count == -1) {
            repeats[6].count = 0;
            func_00076DC0();
            return;
        }
        if (++repeats[6].count > repeats[6].delay) {
            func_00076DC0();
            repeats[6].count = 0;
            repeats[6].delay--;
            if (repeats[6].delay < 10)
                repeats[6].delay = 10;
            return;
        }
    } else {
        repeats[6].count = -1;
        repeats[6].delay = 15;
    }
}
