/* fuzzy: 37.5 */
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
    char unknown_2a4[0x81c];
    int value_ac0;
    char unknown_ac4[0x40];
    int value_b04;
    char unknown_b08[0x188];
    Params_00092410 *params;
    char unknown_c94[0x40];
    float speed;
    char unknown_cd8[0x178];
    int value_e50;
    char unknown_e54[4];
    int value_e58;

    void func_00091980(float distance, unsigned int riseFrames, unsigned int fallFrames);
    void func_00091A10(float distance, unsigned int frames);
    void func_00091A60();
    void func_00092FF0(int value, int kind, int mode, int flag);
    int func_00091FC0();
};

// A move of the player's tables: 0x11c = 0x96, 0xe58 = 3, 0xe50 = 10, 0xb04 = 1, 0xac0 cleared; the speed at 0xcd4
// turns round scaled by 0.3, 0x12c is minus it over +0xf4 of 0x2a0, the distance of 0xc90 ramps over half
// its frames (func_00091A10, func_00091A60) and func_00092FF0(+0x44 of 0xc90, 2, 2, 1) runs.
// Non-matching: retail keeps `this` in ecx across the calls to func_00091A10 and func_00091A60 (they leave ecx alone) and stores
// through it afterwards; the compiler cannot assume a thiscall keeps ecx, so this C++ reloads `this`.
int Object_000A1C50::func_00091FC0()
{
    value_e58 = 3;
    speed *= -0.3f;
    value_b04 = 1;
    value_12c = -(speed / data_2a0->value_f4);
    func_00091A10(params->distance, params->frames / 2);
    func_00091A60();
    value_ac0 = 0;
    value_e50 = 10;
    value_11c = 0x96;
    func_00092FF0(params->value_44, 2, 2, 1);
    return 1;
}
