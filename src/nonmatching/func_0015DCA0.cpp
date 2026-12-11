/* fuzzy: 65.8 */
// Fills `count` dwords of `dst` from `src`, repeating the first `period` source dwords when count >= period.
// Retail passes `dst` in edi, `src` in ebx and `count` in eax (custom convention from link-time code
// generation); only `period` is on the stack. Here all four are ordinary stack parameters.
void func_0015DCA0(unsigned long period, unsigned long *dst, const unsigned long *src, unsigned long count)
{
    unsigned long i;

    if (count >= period) {
        for (i = 0; i < count; i++) {
            dst[i] = src[i % period];
        }
    } else {
        for (i = 0; i < count; i++) {
            dst[i] = src[i];
        }
    }
}
