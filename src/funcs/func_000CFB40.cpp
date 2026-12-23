struct Object_000CFB40 {
    char unknown_00[0x70];
    unsigned char flags;

    int func_000CFB40();
};

// True when bit 0 of the flags byte is clear.
int Object_000CFB40::func_000CFB40()
{
    if (flags & 1) {
        return 0;
    }
    return 1;
}
