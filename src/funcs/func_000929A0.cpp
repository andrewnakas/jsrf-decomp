// The parameters at 0xc90 of the player: a move's distance at 0x90 and its frames at 0x94.
struct Params_00092410 {
    char unknown_00[0x90];
    float distance;
    unsigned int frames;
};

// The player (object 0x2c).
struct Object_000A1C50 {
    char unknown_0000[0x11c];
    int value_11c;
    char unknown_0120[0x970];
    int unknown_a90;
    char unknown_0a94[0x28];
    float step;
    int pitch;
    char unknown_0ac4[0x1cc];
    Params_00092410 *params;
    char unknown_0c94[0x28];
    int angleX;
    int unknown_cc0;
    int angleZ;
    char unknown_0cc8[0xc];
    float speed;
    char unknown_0cd8[0x4];
    int value_cdc;
    char unknown_0ce0[0x170];
    int value_e50;
    char unknown_0e54[0x2cc];
    int slopePitch;

    void func_00091A10(float distance, unsigned int frames);
    void func_00091A60();
    void func_000929A0();
    int func_000A02E0();
};

// Ramps the distance of 0xc90 over half its frames (func_00091A10, func_00091A60), clears the pitch at 0xac0, sets
// 0xe50 to 10 and 0x11c to 0x97 when func_000A02E0 holds, else 0x9a.
// Retail keeps `this` in ecx across the calls to func_00091A10 and func_00091A60 and calls func_00091A60 and
// func_000A02E0 with it without reloading: it was compiled seeing that those callees leave ecx alone. With their
// bodies in this file (they ride along below) the compiler knows that too; with plain declarations it reloads `this`.
void Object_000A1C50::func_000929A0()
{
    func_00091A10(params->distance, params->frames / 2);
    func_00091A60();
    pitch = 0;
    value_e50 = 10;
    value_11c = func_000A02E0() ? 0x97 : 0x9a;
}

// Rides along: the body of src/funcs/func_00091A10.cpp. Spreads the distance over the frames as an accelerating
// ramp: the step at 0xabc is the distance over 1 + 2 + ... + frames, and 0xcdc is cleared.
void Object_000A1C50::func_00091A10(float distance, unsigned int frames)
{
    unsigned int sum = 0;
    for (unsigned int i = 0; i < frames; i++) {
        sum += i + 1;
    }
    step = distance / sum;
    value_cdc = 0;
}

// Rides along: the body of src/funcs/func_00091A60.cpp. Zeroes angleX/angleZ and sets pitch (+0xac0) to slopePitch
// (+0x1120) or 0 depending on unknown_a90, slopePitch sign, and speed sign.
void Object_000A1C50::func_00091A60()
{
    angleX = 0;
    angleZ = 0;
    if (unknown_a90 != 0) {
        if (slopePitch > 0) {
            if (speed < 0.0f) {
                pitch = slopePitch;
            } else {
                pitch = 0;
            }
        } else {
            if (speed < 0.0f) {
                pitch = 0;
            } else {
                pitch = slopePitch;
            }
        }
    } else {
        if (slopePitch > 0) {
            if (speed < 0.0f) {
                pitch = 0;
            } else {
                pitch = slopePitch;
            }
        } else {
            if (speed < 0.0f) {
                pitch = slopePitch;
            } else {
                pitch = 0;
            }
        }
    }
}
