int func_00119540(int group, int index, void *position);

// A port's state (0x40 bytes, 4 bytes before data_00251DE8): the buttons held (+0x0) and just pressed (+0x4), and
// the stick's y (+0x14).
struct Entry_00251DE4 {
    unsigned int held;
    unsigned int pressed;
    char unknown_08[0xc];
    float stickY;
    char unknown_18[0x28];
};

extern Entry_00251DE4 data_00251DE4[];

// An auto-repeat: frames held and the frames to wait before the next step.
struct Repeat_00074460 {
    int count;
    int delay;
};

// The node class whose table is at 0x1CCC58 (slot 1 0x74680).
struct Object_00074260 {
    char unknown_00[0x44];
    Repeat_00074460 repeats[10];
    char unknown_94[4];
    int timer;
    unsigned int mode;
    char unknown_a0[4];
    int port;

    void func_00074260();
    void func_000742F0();
    void func_00074360();
    void func_00074460();
};

// Reads the pad at +0xa4: buttons 4 or 1 play sound 8 / 0, clear +0x98 and run func_00074260; 8 or 2 clear +0x98.
// Otherwise, in mode 1, moves the choice back (func_000742F0) for button 0x1000 or the stick at -0.5 and forth
// (func_00074360) for 0x2000 or the stick at 0.5, repeating while held (first after 15 frames, then a frame sooner
// each time down to 10).
void Object_00074260::func_00074460()
{
    unsigned int pressed = data_00251DE4[port].pressed;
    if (pressed & 4) {
        func_00119540(8, 0, 0);
        timer = 0;
        func_00074260();
        return;
    }
    if (pressed & 1) {
        func_00119540(8, 0, 0);
        timer = 0;
        func_00074260();
        return;
    }
    if (pressed & 8) {
        timer = 0;
        return;
    }
    if (pressed & 2) {
        timer = 0;
        return;
    }
    if (!(mode & 1))
        return;
    if (pressed & 0x1000)
        func_000742F0();
    if (data_00251DE4[port].held & 0x1000) {
        if (++repeats[0].count > repeats[0].delay) {
            func_000742F0();
            repeats[0].count = 0;
            repeats[0].delay--;
            if (repeats[0].delay < 10)
                repeats[0].delay = 10;
        }
    } else {
        repeats[0].count = 0;
        repeats[0].delay = 15;
    }
    if (data_00251DE4[port].stickY <= -0.5f) {
        if (repeats[4].count == -1) {
            repeats[4].count = 0;
            func_000742F0();
        } else if (++repeats[4].count > repeats[4].delay) {
            func_000742F0();
            repeats[4].count = 0;
            repeats[4].delay--;
            if (repeats[4].delay < 10)
                repeats[4].delay = 10;
        }
    } else {
        repeats[4].count = -1;
        repeats[4].delay = 15;
    }
    if (data_00251DE4[port].pressed & 0x2000)
        func_00074360();
    if (data_00251DE4[port].held & 0x2000) {
        if (++repeats[1].count > repeats[1].delay) {
            func_00074360();
            repeats[1].count = 0;
            repeats[1].delay--;
            if (repeats[1].delay < 10)
                repeats[1].delay = 10;
        }
    } else {
        repeats[1].count = 0;
        repeats[1].delay = 15;
    }
    if (data_00251DE4[port].stickY >= 0.5f) {
        if (repeats[5].count == -1) {
            repeats[5].count = 0;
            func_00074360();
        } else if (++repeats[5].count > repeats[5].delay) {
            func_00074360();
            repeats[5].count = 0;
            repeats[5].delay--;
            if (repeats[5].delay < 10)
                repeats[5].delay = 10;
        }
    } else {
        repeats[5].count = -1;
        repeats[5].delay = 15;
    }
}
