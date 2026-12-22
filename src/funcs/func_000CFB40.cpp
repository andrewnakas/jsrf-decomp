struct Object_000CFB40 {
    char unknown_00[0x70];
    unsigned char flags;

    int func_000CFB40();
};

// True when bit 0 of the flags byte is clear.
int Object_000CFB40::func_000CFB40()
{
    unsigned char inverted = ~flags;
    int wide;
    // FAKEMATCH: the one-pass loop keeps the widening out of the byte's load. Retail inverts the byte first and widens
    // it afterwards (`not al` at 0x000CFB43, `movzx eax, al` at 0x000CFB45); without the loop the compiler clears eax
    // before the load instead.
    for (int pass = 0; pass < 1; pass++)
        wide = inverted;
    return wide & 1;
}
