/* fuzzy: 40.5 */
/* sym: ??0Swizzle@@QAE@KKK@Z = 0x0014EA40 */
// A 0x24-byte description that its constructor (0x14EA40) fills from a width, a height and a depth.
struct Swizzle {
    char unknown_00[0x24];

    Swizzle(unsigned long width, unsigned long height, unsigned long depth);
};

long __stdcall func_0014EAC0(Swizzle *swizzle, void *swizzled, void *linear, unsigned long bits);
long __stdcall func_0014EC20(Swizzle *swizzle, void *swizzled, void *linear, unsigned long bits);

// Converts a `size` x `size` image of texture format `format` between `swizzled` and `linear` with a
// size x size x 1 description (func_0014EAC0), or, when bit 0x8000 of the format is set, with a
// size x size x `depth` description (func_0014EC20). The bits per pixel come from (format & 0xF): 32 for 5
// and 6, 8 for 15, 16 otherwise.
// Retail passes `format` in ecx, `size` in eax, `swizzled` in ebx and `linear` in edi (custom convention
// from link-time code generation) and only `depth` on the stack, removed by the caller; here all five are
// ordinary stack parameters. Retail returns whatever the callee left in eax.
// Each case of the format switch has its own call and return: retail repeats the whole call and epilogue
// per case in both halves (VC7 still merges the three calls of the last switch, which ends the function).
long func_0014EE50(unsigned long format, unsigned long size, void *swizzled, void *linear, unsigned long depth)
{
    if (!(format & 0x8000)) {
        Swizzle swizzle(size, size, 1);
        switch (format & 0xF) {
        case 5:
        case 6:
            return func_0014EAC0(&swizzle, swizzled, linear, 0x20);
        case 15:
            return func_0014EAC0(&swizzle, swizzled, linear, 8);
        default:
            return func_0014EAC0(&swizzle, swizzled, linear, 0x10);
        }
    } else {
        Swizzle swizzle(size, size, depth);
        switch (format & 0xF) {
        case 5:
        case 6:
            return func_0014EC20(&swizzle, swizzled, linear, 0x20);
        case 15:
            return func_0014EC20(&swizzle, swizzled, linear, 8);
        default:
            return func_0014EC20(&swizzle, swizzled, linear, 0x10);
        }
    }
}
