// Fills out[0..count-1] with fill, then writes the base-10 digits of value right-aligned into out (or 0 in out[count-1] if value == 0).
void func_001087D0(int value, unsigned int count, int *out, int fill)
{
    unsigned int v = (unsigned int)value;
    for (unsigned int i = 0; i < count; i++) {
        out[i] = fill;
    }
    if (v == 0) {
        out[count - 1] = 0;
        return;
    }
    unsigned int idx = count;
    do {
        out[idx - 1] = v % 10;
        v /= 10;
        idx--;
    } while (idx > 0 && v != 0);
}
