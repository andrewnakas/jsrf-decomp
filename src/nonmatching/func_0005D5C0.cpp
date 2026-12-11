/* fuzzy: 32.3 */
struct Vector3 {
    float x;
    float y;
    float z;
};

void __fastcall func_0014C8B0(Vector3 *out, const Vector3 *from, const Vector3 *to, float amount);

// A channel of an animation: its flags (bit 0: position keys), the two keys it is between and how far.
struct Channel_0005D5C0 {
    unsigned char *flags;
    int from;
    int to;
    float t;
};

// Blends the positions of two channels: each channel's position between its two keys (zero without position keys),
// then `t` of the way from the first to the second into `out`. Retail takes `first` in eax, `firstKeys` in edx,
// `second` in esi and `secondKeys` in edi (a link-time convention; the conv row lists only eax); here they are
// ordinary parameters. `unused` is pushed by the caller but never read.
void func_0005D5C0(Channel_0005D5C0 *first, const Vector3 *firstKeys, Channel_0005D5C0 *second,
                   const Vector3 *secondKeys, int unused, Vector3 *out, float t)
{
    Vector3 b;
    Vector3 a;
    if (*first->flags & 1) {
        func_0014C8B0(&a, &firstKeys[first->from], &firstKeys[first->to], first->t);
    } else {
        a.x = 0;
        a.y = 0;
        a.z = 0;
    }
    if (*second->flags & 1) {
        func_0014C8B0(&b, &secondKeys[second->from], &secondKeys[second->to], second->t);
    } else {
        b.x = 0;
        b.y = 0;
        b.z = 0;
    }
    func_0014C8B0(out, &a, &b, t);
}
