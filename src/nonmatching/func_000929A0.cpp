/* fuzzy: 95.5 */
// The parameters at 0xc90 of the player: a move's distance at 0x90 and its frames at 0x94.
struct Params_00092410 {
    char unknown_00[0x90];
    float distance;
    unsigned int frames;
};

// The player (object 0x2c).
struct Object_000A1C50 {
    char unknown_000[0x11c];
    int value_11c;
    char unknown_120[0x9a0];
    int value_ac0;
    char unknown_ac4[0x1cc];
    Params_00092410 *params;
    char unknown_c94[0x1bc];
    int value_e50;

    void func_00091A10(float distance, unsigned int frames);
    void func_00091A60();
    void func_000929A0();
    int func_000A02E0();
};

// Ramps the distance of 0xc90 over half its frames (func_00091A10, func_00091A60), clears 0xac0, sets 0xe50 to 10 and
// 0x11c to 0x97 when func_000A02E0 holds, else 0x9a.
// Non-matching: retail keeps `this` in ecx across the calls to func_00091A10 and func_00091A60 (they leave ecx alone)
// and calls func_00091A60 and func_000A02E0 with it without reloading; the compiler cannot assume a thiscall keeps
// ecx, so this C++ reloads `this` before each call.
void Object_000A1C50::func_000929A0()
{
    func_00091A10(params->distance, params->frames / 2);
    func_00091A60();
    value_ac0 = 0;
    value_e50 = 10;
    value_11c = func_000A02E0() ? 0x97 : 0x9a;
}
