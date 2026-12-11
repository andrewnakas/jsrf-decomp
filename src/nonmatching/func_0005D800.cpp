/* fuzzy: 46.8 */
struct Vector3 {
    float x;
    float y;
    float z;
};

void __fastcall func_0014C8B0(Vector3 *out, const Vector3 *from, const Vector3 *to, float amount);
void __fastcall func_0014C300(Vector3 *out, const Vector3 *a, const Vector3 *b);

// The keys of an animation track: flags (bit 0: position keys, bit 2: scale keys) and the position keys at +4.
struct Track_0005D800 {
    unsigned char flags;
    char unknown_01[3];
    Vector3 *positions;
};

// A channel of an animation: its track, the two keys it is between and how far.
struct Channel_0005D800 {
    Track_0005D800 *track;
    int from;
    int to;
    float t;
};

// The position of `first` between its keys (zero without position keys) plus that of `second`, into `out`. Retail
// takes `first` in eax, `out` in edi and `second` in esi (a link-time convention; the conv row lists only eax); here
// they are ordinary parameters.
void func_0005D800(Channel_0005D800 *first, Vector3 *out, Channel_0005D800 *second)
{
    if (first->track->flags & 1) {
        func_0014C8B0(out, &first->track->positions[first->from], &first->track->positions[first->to], first->t);
    } else {
        out->x = 0;
        out->y = 0;
        out->z = 0;
    }
    if (second->track->flags & 1) {
        Vector3 add;
        func_0014C8B0(&add, &second->track->positions[second->from], &second->track->positions[second->to],
                      second->t);
        func_0014C300(out, out, &add);
    }
}
