/* fuzzy: 73.5 */
/* const: 0x1c0300 */
// The byte size of a row of `width` pixels in texture format `format`: block-compressed formats (any of
// bits 0x1C0300) take 8 bytes per 4-pixel block, 16 when (format & 0xF) is 4 or 6; the others take 2 bytes
// per pixel, 4 when (format & 0xF) is 5 or 6, 1 when it is 15.
// Retail passes `width` in eax (custom convention from link-time code generation); `format` is in ecx in
// both. Here `width` is the second fastcall parameter (edx).
unsigned long __fastcall func_0014E540(unsigned long format, unsigned long width)
{
    if (format & 0x1C0300) {
        format &= 0xF;
        if (format == 4 || format == 6) {
            return width / 4 * 16;
        }
        return width / 4 * 8;
    }
    format &= 0xF;
    if (format >= 5) {
        if (format <= 6) {
            return width * 4;
        }
        if (format == 15) {
            return width;
        }
    }
    return width * 2;
}
