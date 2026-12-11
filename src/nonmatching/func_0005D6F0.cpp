/* fuzzy: 17.0 */
void __fastcall func_0005D3B0(const short *to, const short *from, int *out, float t, int either);

// A channel of an animation: its flags (bit 4: rotation keys), the two keys it is between and how far.
struct Channel_0005D6F0 {
    unsigned char *flags;
    int from;
    int to;
    float t;
};

// Blends the rotations of two channels: each channel's rotation between its two keys (func_0005D3B0, the shorter
// way when the keys run backwards; zero when the channel has no rotation keys), then `t` of the way from the first
// to the second into `out`. Retail takes `first` in eax, `firstKeys` in edx, `second` in ebx and `secondKeys` in edi
// (a link-time convention; the conv row lists only eax); here they are ordinary parameters. `unused` is pushed by
// the caller but never read.
void func_0005D6F0(Channel_0005D6F0 *first, const short (*firstKeys)[3], Channel_0005D6F0 *second,
                   const short (*secondKeys)[3], int unused, int *out, float t)
{
    int a[3];
    int b[3];
    if (*first->flags & 0x10) {
        if (first->from > first->to) {
            func_0005D3B0(firstKeys[first->to], firstKeys[first->from], a, first->t, 1);
        } else {
            func_0005D3B0(firstKeys[first->to], firstKeys[first->from], a, first->t, 0);
        }
    } else {
        a[0] = 0;
        a[1] = 0;
        a[2] = 0;
    }
    if (*second->flags & 0x10) {
        if (second->from > second->to) {
            func_0005D3B0(secondKeys[second->to], secondKeys[second->from], b, second->t, 1);
        } else {
            func_0005D3B0(secondKeys[second->to], secondKeys[second->from], b, second->t, 0);
        }
    } else {
        b[0] = 0;
        b[1] = 0;
        b[2] = 0;
    }
    short from[3];
    short to[3];
    from[0] = a[0];
    from[1] = a[1];
    from[2] = a[2];
    to[0] = b[0];
    to[1] = b[1];
    to[2] = b[2];
    func_0005D3B0(to, from, out, t, 1);
}
