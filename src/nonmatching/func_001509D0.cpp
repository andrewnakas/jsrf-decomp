/* fuzzy: 61.5 */
// Compares three dwords of `a` and `b` bit for bit; returns 1 when all are equal.
// Retail passes `b` in eax (custom convention from link-time code generation); `a` is in ecx in both.
// Here `b` is the second fastcall parameter (edx).
int __fastcall func_001509D0(const unsigned long *a, const unsigned long *b)
{
    if (a[0] == b[0] && a[1] == b[1] && a[2] == b[2]) {
        return 1;
    }
    return 0;
}
