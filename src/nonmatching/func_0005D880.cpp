/* fuzzy: 62.4 */
struct Vector3 {
    float x;
    float y;
    float z;
};

void __fastcall func_0014C8B0(Vector3 *out, const Vector3 *from, const Vector3 *to, float amount);
void __fastcall func_0014C300(Vector3 *out, const Vector3 *a, const Vector3 *b);

// The keys of an animation track: flags (bit 0: position keys, bit 2: scale keys) and the scale keys at +0xc.
struct Track_0005D880 {
    unsigned char flags;
    char unknown_01[0xb];
    Vector3 *scales;
};

// A channel of an animation: its track, the two keys it is between and how far.
struct Channel_0005D880 {
    Track_0005D880 *track;
    int from;
    int to;
    float t;
};

// The scale of `first` between its keys (1 without scale keys) plus that of `second`, into `out`. Retail takes
// `first` in eax, `out` in esi and `second` in edi (a link-time convention; the conv row lists only eax); here
// they are ordinary parameters.
void func_0005D880(Channel_0005D880 *first, Vector3 *out, Channel_0005D880 *second)
{
    if (first->track->flags & 4) {
        func_0014C8B0(out, &first->track->scales[first->from], &first->track->scales[first->to], first->t);
    } else {
        out->x = out->y = out->z = 1.0f;
    }
    if (second->track->flags & 4) {
        Vector3 add;
        func_0014C8B0(&add, &second->track->scales[second->from], &second->track->scales[second->to],
                      second->t);
        func_0014C300(out, out, &add);
    }
}
