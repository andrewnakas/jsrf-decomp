/* fuzzy: 73.5 */
extern unsigned long data_0019DED8;
extern unsigned long data_0019DEE0[4][32];
static __forceinline void SetStage(unsigned long stage, unsigned long state, unsigned long value)
{
    data_0019DED8 |= 1 << stage;
    data_0019DEE0[stage][state] = value;
}
struct Object_001E0F00 {
    virtual long __stdcall func_00150170(unsigned long stage, unsigned long value);
};
long __stdcall Object_001E0F00::func_00150170(unsigned long stage, unsigned long value)
{
    if ((value & 0x700) == 0)
        value |= 0x700;
    unsigned long mapped;
    switch (value & ~0x700) {
    case 0: mapped = 3; break;
    case 1: mapped = 1; break;
    case 2: mapped = 2; break;
    default: return 0x80070057;
    }
    SetStage(stage, 0, mapped);
    SetStage(stage, 1, mapped);
    SetStage(stage, 2, mapped);
    return 0;
}
