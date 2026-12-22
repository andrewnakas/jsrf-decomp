struct Object_000265A0 {
    char unknown_0000[0x15fc];
    int unknown_15fc;

    int func_00034830(int unused);
};

// Says whether the field at +0x15fc is set.
int Object_000265A0::func_00034830(int)
{
    // FAKEMATCH: the one-pass loops, one of them empty, only split the basic blocks. They steer the choice between a
    // branch and setne: retail branches (je at 0x34838) to a separate `xor eax, eax; ret 4` at 0x34842. The plain
    // forms (return x != 0, if/else, ?:) compile to setne; a kept result (if (r) r = 1;) has no second arm.
    for (bool once = true; once; once = false) {
        if (unknown_15fc) {
            for (int pass = 0; pass < 1; pass++) {
            }
            for (int pass = 0; pass < 1; pass++) {
                return 1;
            }
        }
    }
    return 0;
}
