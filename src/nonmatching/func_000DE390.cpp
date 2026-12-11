/* fuzzy: 38.5 */
struct Object_000DCBC0 {
    char unknown_000[0x8];
    int value_08;
    char unknown_00c[0x1b4];
    unsigned int value_1c0;

    void func_000DDEF0();
    void func_000DE390();
};

// Runs func_000DDEF0, sets +0x8 to 0x20 and +0x1c0 to 0x1a when it was 0xd to 0x12, else 0x18.
// Non-matching: retail keeps `this` in ecx across the call to func_000DDEF0 (that callee leaves ecx alone) and reads
// and stores the fields through it afterwards; the compiler cannot assume a thiscall keeps ecx, so this C++ reloads
// `this`.
void Object_000DCBC0::func_000DE390()
{
    func_000DDEF0();
    value_08 = 0x20;
    if (value_1c0 >= 0xd && value_1c0 <= 0x12) {
        value_1c0 = 0x1a;
    } else {
        value_1c0 = 0x18;
    }
}
