extern unsigned int data_0022E58C;

// The next number from the random-number generator (seeded by func_0014C2A0): state = state * 85 + 127, and the
// low 15 bits of the new state. Every byte up to the `ret` is retail's; the assembler's alignment filler after it
// (`jmp` over `lea esp, [esp]`) is not compared (owner ruling, `jump_filler` in xbx.toml).
unsigned int func_0014C2B0()
{
    data_0022E58C = data_0022E58C * 0x55 + 0x7f;
    return data_0022E58C & 0x7fff;
}
