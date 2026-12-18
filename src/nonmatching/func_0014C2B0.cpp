/* fuzzy: 92.3 */
extern unsigned int data_0022E58C;

// The next number from the random-number generator (seeded by func_0014C2A0): state = state * 85 + 127, and the
// low 15 bits of the new state. The code is retail's; the row ends in the assembler's alignment filler (`jmp` over
// `lea esp, [esp]`), which the compiler does not emit, so this unit stays in the non-matching tier.
unsigned int func_0014C2B0()
{
    data_0022E58C = data_0022E58C * 0x55 + 0x7f;
    return data_0022E58C & 0x7fff;
}
