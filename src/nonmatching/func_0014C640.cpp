/* fuzzy: 90.9 */
// The sine and cosine of each of the 4096 steps of a turn, filled by func_0014CB20 (0x8000 bytes).
struct SinCos {
    float sine;
    float cosine;
};

extern void *data_00264BA4;

// The cosine of a 16-bit angle (65536 to the turn) from the table, at 16 angle units to the step. The code is
// retail's up to and including the `ret`; the row ends in the assembler's filler (`jmp`
// over `lea esp, [esp]`), which the compiler does not emit.
float __fastcall func_0014C640(int angle)
{
    angle &= 0xffff;
    // FAKEMATCH: the one-pass loop leaves no code; it keeps the mask before the shift, as in retail
    // (0x0014C645 `and ecx, 0xffff`, 0x0014C64B `sar ecx, 4`). Without it the compiler shifts first
    // and masks with 0xfff.
    for (int pass = 0; pass < 1; pass++)
        angle >>= 4;
    return ((SinCos *)data_00264BA4)[angle].cosine;
}
