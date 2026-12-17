extern unsigned long data_0019DED8;
extern unsigned long data_0019DEE0[4][32];
static __forceinline void SetStage(unsigned long stage, unsigned long state, unsigned long value)
{
    data_0019DED8 |= 1 << stage;
    data_0019DEE0[stage][state] = value;
}

// Sets states 0 to 2 of a stage to the same value.
static __forceinline void SetFilters(unsigned long stage, unsigned long value)
{
    SetStage(stage, 0, value);
    SetStage(stage, 1, value);
    SetStage(stage, 2, value);
}
struct Object_001E0F00 {
    virtual long __stdcall func_00150170(unsigned long stage, unsigned long value);
};

// Maps the value (0, 1 or 2 beside the bits 0x700) to 3, 1 or 2 and sets it as states 0 to 2 of the stage;
// E_INVALIDARG for another value.
long __stdcall Object_001E0F00::func_00150170(unsigned long stage, unsigned long value)
{
    if ((value & 0x700) == 0)
        value |= 0x700;
    switch (value & ~0x700) {
    case 0:
        SetFilters(stage, 3);
        return 0;
    case 1:
        SetFilters(stage, 1);
        return 0;
    case 2:
        SetFilters(stage, 2);
        return 0;
    }
    return 0x80070057;
}
