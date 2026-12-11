/* fuzzy: 41.5 */
struct Entry_00251DE4 {
    unsigned int held;
    unsigned int pressed;
    char unknown_08[0x38];
};

extern Entry_00251DE4 data_00251DE4[];

// A motion: its frame count at +0x2.
struct Motion_0005F060 {
    short unknown_00;
    short frames;
};

// A sprite with an alpha at +0x58.
struct Sprite_0007DAE0 {
    char unknown_00[0x58];
    float alpha;
};

// The sprites the title uses (+0x7c).
struct Sprites_0007DAE0 {
    char unknown_00[4];
    Sprite_0007DAE0 *logo;
    Sprite_0007DAE0 *prompt;
};

struct Object_0007C250 {
    char unknown_00[0x44];
    int step;
    char unknown_48[4];
    unsigned int time;
    int skipped;
    char unknown_54[8];
    float frame;
    float rate;
    char unknown_64[0x18];
    Sprites_0007DAE0 *sprites;
    Motion_0005F060 **motion;

    int func_0007D970();
    void func_0007DED0();
};

// A press of any of the first 12 buttons on a pad or func_0007D970 goes to step 3 at the motion's last frame with
// the prompt hidden; the logo's alpha then moves by the rate at +0x60, turning down (-1/60) above 1 and up (1/60)
// below 0.
// Non-matching: retail keeps `this` in ecx across the call to func_0007D970 (that callee leaves ecx alone) and
// reads and stores the fields through it afterwards; the compiler cannot assume a thiscall keeps ecx, so this C++
// reloads `this`.
void Object_0007C250::func_0007DED0()
{
    if ((data_00251DE4[0].pressed & 0xfff) || (data_00251DE4[1].pressed & 0xfff) ||
        (data_00251DE4[2].pressed & 0xfff) || (data_00251DE4[3].pressed & 0xfff) || func_0007D970()) {
        step = 3;
        sprites->prompt->alpha = 0.0f;
        time = 0;
        frame = (*motion)->frames - 1.0f;
    }
    sprites->logo->alpha += rate;
    if (sprites->logo->alpha > 1.0f) {
        sprites->logo->alpha = 1.0f;
        rate = -1.0f / 60.0f;
    }
    if (sprites->logo->alpha < 0.0f) {
        sprites->logo->alpha = 0.0f;
        rate = 1.0f / 60.0f;
    }
}
