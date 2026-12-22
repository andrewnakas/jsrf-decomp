struct Object_000265A0 {
    char unknown_0000[0x15bc];
    int unknown_15bc;

    int func_0002BFF0(int unused);
};

// Says whether the field at +0x15bc is set.
int Object_000265A0::func_0002BFF0(int)
{
    // FAKEMATCH: the one-pass loops, one of them empty, only split the basic blocks. They steer the choice between a
    // branch and setne: retail branches (je at 0x2BFF8) to a separate `xor eax, eax; ret 4` at 0x2C002. The plain
    // forms (return x != 0, if/else, ?:) compile to setne; a kept result (if (r) r = 1;) has no second arm.
    for (bool once = true; once; once = false) {
        if (unknown_15bc) {
            for (int pass = 0; pass < 1; pass++) {
            }
            for (int pass = 0; pass < 1; pass++) {
                return 1;
            }
        }
    }
    return 0;
}
