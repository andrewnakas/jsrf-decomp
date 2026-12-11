/* fuzzy: 35.7 */
struct Object_000C7910 {
    char unknown_000[0xbc];
    int state;
    char unknown_0c0[0xfc];
    unsigned int value_1bc;

    void func_000C8600();
    void func_000C8BD0();
};

// Runs func_000C8600, sets the state at +0xbc to 0x1c and +0x1bc to 0x1c when it was 0xc to 0x11, else 0x1a.
// Non-matching: retail keeps `this` in ecx across the call to func_000C8600 (that callee leaves ecx alone) and reads
// and stores the fields through it afterwards; the compiler cannot assume a thiscall keeps ecx, so this C++ reloads
// `this`.
void Object_000C7910::func_000C8BD0()
{
    func_000C8600();
    state = 0x1c;
    if (value_1bc >= 0xc && value_1bc <= 0x11) {
        value_1bc = 0x1c;
    } else {
        value_1bc = 0x1a;
    }
}
