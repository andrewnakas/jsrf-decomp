/* fuzzy: 72.7 */
// The sine and cosine of each of the 4096 steps of a turn, filled by func_0014CB20 (0x8000 bytes).
struct SinCos {
    float sine;
    float cosine;
};

extern void *data_00264BA4;

// The cosine of a 16-bit angle (65536 to the turn) from the table, at 16 angle units to the step. Retail masks
// before the shift (`and ecx, 0xffff; sar ecx, 4`, assembler code with its alignment filler); the compiler
// shifts first and masks with 0xfff.
float __fastcall func_0014C640(int angle)
{
    return ((SinCos *)data_00264BA4)[(angle & 0xffff) >> 4].cosine;
}
