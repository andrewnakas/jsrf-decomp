/* fuzzy: 75.4 */
/* const: 0x1c0300 */
// The byte size of a square `size` x `size` image in texture format `format`: block-compressed formats
// (any of bits 0x1C0300) take 8 bytes per 4x4 block, 16 when (format & 0xF) is 4 or 6; the others take
// 2 bytes per pixel, 4 when (format & 0xF) is 5 or 6, 1 when it is 15.
// Retail passes `size` in eax (custom convention from link-time code generation); `format` is in ecx in
// both. Here `size` is the second fastcall parameter (edx).
unsigned long __fastcall func_0014E4F0(unsigned long format, unsigned long size)
{
    if (format & 0x1C0300) {
        format &= 0xF;
        if (format == 4 || format == 6) {
            return size * size / 16 * 16;
        }
        return size * size / 16 * 8;
    }
    format &= 0xF;
    if (format >= 5) {
        if (format <= 6) {
            return size * size * 4;
        }
        if (format == 15) {
            return size * size;
        }
    }
    return size * size * 2;
}
