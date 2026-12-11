/* fuzzy: 70.6 */
// Reads the 2-bit field `index` of a packed word (bits 16 + 2 * index) and maps it to a count:
// 1 -> 3, 2 -> 4, 3 -> 1, 0 -> 2.
// Retail passes `bits` in eax (custom convention from link-time code generation); here it is the second
// fastcall parameter (edx). `index` is in ecx in both.
int __fastcall func_0015DC70(int index, unsigned long bits)
{
    switch ((bits >> (index * 2 + 16)) & 3) {
    case 1:
        return 3;
    case 2:
        return 4;
    case 3:
        return 1;
    }
    return 2;
}
