struct Game {
    void *func_000128C0(int id);
};

struct Target_000C05F0 {
    char unknown_00[0xa4];
    // FAKEMATCH: volatile keeps the whole-word load at 0xa4 with `shr eax, 0x10; and eax, 1` as retail
    // (0xC06E4-0xC06EA); without it VC7 narrows the test to a byte load of 0xa6.
    volatile unsigned int flags;
};

struct Object_000C05F0 {
    int func_000C06D0(int id);
};

extern Game *data_0022FCE0;

// Flag 0x10000 of the object with the given id; true when it does not exist. Does not read `this`:
// func_00056990 loads `ecx` before each call (`ret 4`).
int Object_000C05F0::func_000C06D0(int id)
{
    Target_000C05F0 *target = (Target_000C05F0 *)data_0022FCE0->func_000128C0(id);
    if (target) {
        return (target->flags >> 16) & 1;
    }
    return 1;
}
