struct Entry_00251DE4 {
    unsigned int held;
    unsigned int pressed;
    char unknown_08[8];
    float stickX;
    float stickY;
    char unknown_18[0x28];
};

extern Entry_00251DE4 data_00251DE4[];
extern unsigned int data_002577D0;

// The class whose table is at 0x1CCA80 (slot 1, 0x71CB0, calls this on itself).
struct Object_00071040 {
    unsigned int func_0006FAC0();
};

// Menu input of all four pads: a press of 1 or 4 (2 or 8) reports 5 (0xa), a press of 0x1000..0x8000 reports
// 0x10..0x80 and sets a 15-frame repeat delay; held 0x1000..0x8000 report again (delay 10) once the delay has run
// out. The delay counts down once per call. Returns the bits.
unsigned int Object_00071040::func_0006FAC0()
{
    unsigned int delay = data_002577D0;
    unsigned int bits = 0;
    for (unsigned int i = 0; i < 4; i++) {
        unsigned int pressed = data_00251DE4[i].pressed;
        if (pressed & 1 || pressed & 4) {
            bits |= 5;
        }
        if (pressed & 2 || pressed & 8) {
            bits |= 0xa;
        }
        if (pressed & 0x1000) {
            bits |= 0x10;
            delay = 15;
        }
        if (pressed & 0x2000) {
            bits |= 0x20;
            delay = 15;
        }
        if (pressed & 0x4000) {
            bits |= 0x40;
            delay = 15;
        }
        if (pressed & 0x8000) {
            bits |= 0x80;
            delay = 15;
        }
        unsigned int held = data_00251DE4[i].held;
        if (held & 0x1000 && delay == 0) {
            bits |= 0x10;
            delay = 10;
        }
        if (held & 0x2000 && delay == 0) {
            bits |= 0x20;
            delay = 10;
        }
        if (held & 0x4000 && delay == 0) {
            bits |= 0x40;
            delay = 10;
        }
        if (held & 0x8000 && delay == 0) {
            bits |= 0x80;
            delay = 10;
        }
    }
    data_002577D0 = delay;
    if (data_002577D0 > 0) {
        data_002577D0--;
    }
    return bits;
}
