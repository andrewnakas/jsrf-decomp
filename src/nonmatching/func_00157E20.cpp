/* fuzzy: 26.9 */
// One vertex unpacked from a flexible vertex buffer: the position and the diffuse colour.
struct Vertex_00157E20 {
    unsigned long position[3];
    unsigned long unknown_0C;
    unsigned long diffuse;
};

// Reads the position and the diffuse colour of the vertex at `src`, laid out by the vertex format `fvf`:
// the position is 12 bytes (+4 when (fvf & 0xE) == 6, +8 when it is 8), then a 12-byte normal if bit 0x10
// is set, then the diffuse colour if bit 0x40 is set (opaque black, 0xFF000000, otherwise).
// Retail passes `out` in ecx, `src` in eax and `fvf` in ebx (custom convention from link-time code
// generation); here they are ordinary stack parameters.
void func_00157E20(Vertex_00157E20 *out, const unsigned long *src, unsigned long fvf)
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
        src += 3;
    }
    if (fvf & 0x40) {
        out->diffuse = *src;
    } else {
        out->diffuse = 0xFF000000;
    }
}
