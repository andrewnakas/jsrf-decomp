/* fuzzy: 10.1 */
// A triangle of an indexed mesh (0x20 bytes): its corner indices (the first one repeated at +6, so the words at +0
// and +4 are the pairs of the first and the third edge), the triangles across its three edges and a flag at +0x1c.
struct Face {
    union {
        unsigned short index[4];
        unsigned long pair[2];
    };
    unsigned short neighbour[3];
    char unknown_0e[0xe];
    unsigned long flags;
};

// For each of the `count` faces without the flag, writes three index pairs (the edge, the edge one index on, and that
// pair swapped and one on) for every edge whose neighbouring face has the flag; returns twice the number of edges
// written.
unsigned long __fastcall func_0015AB50(void *dst, void *src, unsigned long count)
{
    unsigned long *out = (unsigned long *)dst;
    Face *faces = (Face *)src;
    unsigned long written = 0;
    Face *face = faces;
    do {
        if (face->flags == 0) {
            if (faces[face->neighbour[0]].flags) {
                unsigned long pair = face->pair[0];
                out[0] = pair;
                pair++;
                out[1] = pair;
                pair = (pair << 16) | (pair >> 16);
                out[2] = pair + 1;
                out += 3;
                written += 2;
            }
            if (faces[face->neighbour[1]].flags) {
                unsigned long pair = face->index[1] | (unsigned long)face->index[2] << 16;
                out[0] = pair;
                pair++;
                out[1] = pair;
                pair = (pair << 16) | (pair >> 16);
                out[2] = pair + 1;
                out += 3;
                written += 2;
            }
            if (faces[face->neighbour[2]].flags) {
                unsigned long pair = face->pair[1];
                out[0] = pair;
                pair++;
                out[1] = pair;
                pair = (pair << 16) | (pair >> 16);
                out[2] = pair + 1;
                out += 3;
                written += 2;
            }
        }
        face++;
    } while (--count);
    return written;
}
