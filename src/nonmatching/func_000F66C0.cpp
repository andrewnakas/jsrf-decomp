/* fuzzy: 38.5 */
struct Object_000F55E0 {
    char unknown_000[0xbc];
    int state;
    char unknown_0c0[0xa8];
    unsigned int mode;

    void func_000F5930();
    void func_000F66C0();
};

// Runs func_000F5930, sets the state at +0xbc to 0x11 and the mode at +0x168 to 0xf when it was 6 to 8, else 0xd.
// Non-matching: retail keeps `this` in ecx across the call to func_000F5930 (that callee leaves ecx alone) and reads
// and stores the fields through it afterwards; the compiler cannot assume a thiscall keeps ecx, so this C++ reloads
// `this`.
void Object_000F55E0::func_000F66C0()
{
    func_000F5930();
    state = 0x11;
    if (mode >= 6 && mode <= 8) {
        mode = 0xf;
    } else {
        mode = 0xd;
    }
}
