// The parameters at 0xc90 of the player: a move's distance at 0x90 and its frames at 0x94.
struct Params_00092410 {
    char unknown_00[0x44];
    int value_44;
    char unknown_48[0x48];
    float distance;
    unsigned int frames;
};

// The object at 0x2a0 of the player.
struct Data_00092300 {
    char unknown_00[0xf0];
    float scale;
    float value_f4;
};

struct Vector3 {
    float x;
    float y;
    float z;
};

// The player (object 0x2c).
struct Object_000A1C50 {
    char unknown_000[0x11c];
    int value_11c;
    char unknown_120[0xc];
    float value_12c;
    char unknown_130[0x60];
    Vector3 point_190;
    char unknown_19c[4];
    Vector3 point_1a0;
    char unknown_1ac[0xf4];
    Data_00092300 *data_2a0;
    char unknown_2a4[0x7ec];
    int unknown_a90;
    char unknown_a94[0x24];
    float rise;
    float fall;
    int pitch;
    char unknown_ac4[0x40];
    int value_b04;
    char unknown_b08[0x188];
    Params_00092410 *params;
    char unknown_c94[0x28];
    int angleX;
    int unknown_cc0;
    int angleZ;
    char unknown_cc8[0xc];
    float speed;
    char unknown_cd8[4];
    float value_cdc;
    char unknown_ce0[0x170];
    int value_e50;
    char unknown_e54[4];
    int value_e58;
    char unknown_e5c[0x2c4];
    int slopePitch;

    void func_00091980(float distance, unsigned int riseFrames, unsigned int fallFrames);
    void func_00091A10(float distance, unsigned int frames);
    void func_00091A60();
    void func_00092FF0(int value, int kind, int mode, int flag);
    int func_00092100();
};

// A move of the player's tables: 0x11c = 0x96, 0xe58 = 3, 0xe50 = 10, 0xb04 = 1, 0x12c and the pitch at 0xac0
// cleared, the speed at 0xcd4 -25/27; the distance of 0xc90 rises and falls over half its frames each
// (func_00091980, func_00091A60), and the point at 0x190 is copied to 0x1a0 with its y cleared. Retail keeps `this`
// in ecx across the calls to func_00091980 and func_00091A60 and stores through it afterwards: it was compiled
// seeing that those callees leave ecx alone. With their bodies in this file (they ride along below) the compiler
// knows that too; with plain declarations it reloads `this`.
int Object_000A1C50::func_00092100()
{
    value_e58 = 3;
    speed = -0.92592591f;
    value_12c = 0.0f;
    value_b04 = 1;
    func_00091980(params->distance, params->frames / 2, params->frames / 2);
    func_00091A60();
    point_1a0 = point_190;
    pitch = 0;
    value_e50 = 10;
    value_11c = 0x96;
    point_1a0.y = 0.0f;
    return 1;
}

// Rides along: the body of src/funcs/func_00091980.cpp. Spreads the distance over two ramps: the step at 0xab8 is
// the distance over 1 + 2 + ... + riseFrames, the value at 0xcdc is where that ramp ends (riseFrames steps), and
// the step at 0xabc is the distance over 1 + 2 + ... + fallFrames. The single-ramp form is func_00091A10.
void Object_000A1C50::func_00091980(float distance, unsigned int riseFrames, unsigned int fallFrames)
{
    unsigned int sum = 0;
    for (unsigned int i = 0; i < riseFrames; i++) {
        sum += i + 1;
    }
    rise = distance / sum;
    value_cdc = riseFrames * rise;
    sum = 0;
    for (unsigned int j = 0; j < fallFrames; j++) {
        sum += j + 1;
    }
    fall = distance / sum;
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
