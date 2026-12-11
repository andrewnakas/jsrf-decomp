/* fuzzy: 27.8 */
void __fastcall func_0005D3B0(const short *to, const short *from, int *out, float t, int either);

// The keys of an animation track: flags (bit 4: rotation keys) and the rotation keys at +8.
struct Track_0005D900 {
    unsigned char flags;
    char unknown_01[7];
    const short (*keys)[3];
};

// A channel of an animation: its track, the two keys it is between and how far.
struct Channel_0005D900 {
    Track_0005D900 *track;
    int from;
    int to;
    float t;
};

// The rotation of `first` between its keys (func_0005D3B0, the shorter way when the keys run backwards; zero
// without rotation keys) plus that of `second`, into `out`. Retail takes `first` in ecx, `second` in eax and `out`
// in ebx (a link-time convention; the conv row lists only eax); here they are ordinary parameters.
void func_0005D900(Channel_0005D900 *first, Channel_0005D900 *second, int *out)
{
    if (first->track->flags & 0x10) {
        if (first->from > first->to) {
            func_0005D3B0(first->track->keys[first->to], first->track->keys[first->from], out, first->t, 1);
        } else {
            func_0005D3B0(first->track->keys[first->to], first->track->keys[first->from], out, first->t, 0);
        }
    } else {
        out[0] = 0;
        out[1] = 0;
        out[2] = 0;
    }
    if (second->track->flags & 0x10) {
        int add[3];
        func_0005D3B0(second->track->keys[second->to], second->track->keys[second->from], add, second->t,
                      second->from > second->to ? 1 : 0);
        out[0] += add[0];
        out[1] += add[1];
        out[2] += add[2];
    }
}
