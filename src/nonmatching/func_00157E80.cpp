/* fuzzy: 26.5 */
// A 0x14-byte face record; its first four words are vertex indices.
struct Face_00157E80 {
    unsigned short index[4];
    unsigned char unknown_08[0xC];
};

// Returns the first face other than `skip` that has the edge a-b, in either direction, between index
// pairs (0,1), (1,2) or (2,3); returns `count` when there is none.
// Retail passes `faces` in ecx and `a` in esi (custom convention from link-time code generation) and
// `count`, `b` and `skip` on the stack, removed by the caller; here all five are ordinary stack parameters.
unsigned long func_00157E80(const Face_00157E80 *faces, unsigned short a, unsigned long count, unsigned short b,
                            unsigned long skip)
{
    unsigned long i;

    for (i = 0; i < count; i++, faces++) {
        if (i == skip) {
            continue;
        }
        unsigned short i0 = faces->index[0];
        unsigned short i1 = faces->index[1];
        unsigned short i2 = faces->index[2];
        if ((i0 == a && i1 == b) || (i1 == a && i2 == b) || (i2 == a && faces->index[3] == b) ||
            (i0 == b && i1 == a) || (i1 == b && i2 == a) || (i2 == b && faces->index[3] == a)) {
            break;
        }
    }
    return i;
}
