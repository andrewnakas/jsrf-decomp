/* fuzzy: 37.0 */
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
// The bits per pixel of texture format `format`.
inline unsigned long PixelBits(unsigned long format)
{
    format &= 0xF;
    if (format >= 5) {
        if (format <= 6) {
            return 0x20;
        }
        if (format == 15) {
            return 8;
        }
    }
    return 0x10;
}

long func_0014EE50(unsigned long format, unsigned long size, void *swizzled, void *linear, unsigned long depth)
{
    if (format & 0x8000) {
        Swizzle swizzle(size, size, depth);
        return func_0014EC20(&swizzle, swizzled, linear, PixelBits(format));
    }
    Swizzle swizzle(size, size, 1);
    return func_0014EAC0(&swizzle, swizzled, linear, PixelBits(format));
}
