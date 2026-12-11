/* fuzzy: 32.9 */
// The base of the tables at 0x1CA490, 0x1CA5A8, 0x1CA5CC and 0x1CAA8C (constructor 0x48100).
struct Object_00047470 {
    Object_00047470();
    virtual ~Object_00047470();

    char unknown_04[0xc];
    int mode;
    char unknown_14[0x10];
    unsigned int flags;
    char unknown_28[0x20];
    float unknown_48;
    float unknown_4c;
    float unknown_50;
    float unknown_54;
    char unknown_58[0x1c];
};

// The class whose table is at 0x1CA5CC.
struct Object_000416C0 : Object_00047470 {
    Object_000416C0();

    int unknown_74;
    int unknown_78;
    int unknown_7c;
    int unknown_80;
    int unknown_84;
    int unknown_88;

    int func_00027CD0(unsigned int bits);
};

// The mode for an object built from the bits of its entry (func_00027F70 stores the result at +0x10): with bit 0,
// 6 or 13 set it is 5 for bit 11, 3 for bit 9, else 4; without them 2 for bit 11, 0 for bit 9, else 1. The two
// last cases also set +0x48 and +0x4c to 0.25 and clear +0x50 and +0x54.
// Retail passes `bits` in eax (custom convention, see the conv column); here it is an ordinary parameter.
int Object_000416C0::func_00027CD0(unsigned int bits)
{
    if ((bits & 0x41) || (bits & 0x2000)) {
        if (bits & 0x800)
            return 5;
        if (bits & 0x200)
            return 3;
        unknown_48 = 0.25f;
        unknown_4c = 0.25f;
        unknown_54 = 0.0f;
        unknown_50 = 0.0f;
        return 4;
    }
    if (bits & 0x800)
        return 2;
    if (bits & 0x200)
        return 0;
    unknown_48 = 0.25f;
    unknown_4c = 0.25f;
    unknown_54 = 0.0f;
    unknown_50 = 0.0f;
    return 1;
}
