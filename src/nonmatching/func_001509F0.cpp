/* fuzzy: 18.0 */
// A 0x44-byte record compared field by field (dwords bit for bit, the last field as a float).
struct Record_001509F0 {
    unsigned long unknown_00[4];
    unsigned long unknown_10[3];
    unsigned long unknown_1C;
    unsigned long unknown_20[3];
    unsigned long unknown_2C;
    unsigned long unknown_30[3];
    unsigned long unknown_3C;
    float unknown_40;
};

int __fastcall func_001509D0(const unsigned long *a, const unsigned long *b);

// Returns 1 when `a` and `b` are equal in the dwords at 0x00-0x0C and 0x20-0x28 and, when bit 0 of
// `flags` is set, also at 0x10-0x18, 0x30-0x38 (through 0x1509D0) and the float at 0x40.
// Retail passes `a` in edi and `b` in esi (custom convention from link-time code generation); only `flags`
// is on the stack. Here all three are ordinary stack parameters.
int func_001509F0(unsigned long flags, const Record_001509F0 *a, const Record_001509F0 *b)
{
    if (a->unknown_00[0] != b->unknown_00[0] || a->unknown_00[1] != b->unknown_00[1] ||
        a->unknown_00[2] != b->unknown_00[2] || a->unknown_00[3] != b->unknown_00[3] ||
        a->unknown_20[0] != b->unknown_20[0] || a->unknown_20[1] != b->unknown_20[1] ||
        a->unknown_20[2] != b->unknown_20[2]) {
        return 0;
    }
    if (flags & 1) {
        if (a->unknown_10[0] != b->unknown_10[0] || a->unknown_10[1] != b->unknown_10[1] ||
            a->unknown_10[2] != b->unknown_10[2] || !func_001509D0(a->unknown_30, b->unknown_30) ||
            a->unknown_40 != b->unknown_40) {
            return 0;
        }
    }
    return 1;
}
