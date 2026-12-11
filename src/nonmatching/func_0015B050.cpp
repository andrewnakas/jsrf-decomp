/* fuzzy: 15.4 */
// One vertex unpacked from a flexible vertex buffer: the position and the normal.
struct Vertex_0015B050 {
    unsigned long position[3];
    unsigned long normal[3];
};

// Reads the position and, when bit 0x10 of `fvf` is set, the normal of the vertex at `src`, laid out by the
// vertex format `fvf`: the position is 12 bytes (+4 when (fvf & 0xE) == 6, +8 when it is 8), then the normal.
// Without the normal bit `out->normal` is left as it is.
// Retail passes `out` in ecx, `src` in eax and `fvf` in ebx (custom convention from link-time code
// generation); here they are ordinary stack parameters.
void func_0015B050(Vertex_0015B050 *out, const unsigned long *src, unsigned long fvf)
{
    unsigned long position = fvf & 0xE;

    out->position[0] = src[0];
    out->position[1] = src[1];
    out->position[2] = src[2];
    if (position == 6) {
        src += 4;
    } else if (position == 8) {
        src += 5;
    } else {
        src += 3;
    }
    if (fvf & 0x10) {
        out->normal[0] = src[0];
        out->normal[1] = src[1];
        out->normal[2] = src[2];
    }
}
