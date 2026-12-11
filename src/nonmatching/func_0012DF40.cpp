/* fuzzy: 84.0 */
struct Sizes_0012DEA0 {
    unsigned int a;
    unsigned int b;
    unsigned int c;
    unsigned int d;
};

struct Object_00120420 {
    char unknown_000[0x438];
    unsigned long availableLow;
    unsigned long availableHigh;
    unsigned __int64 total;
    unsigned __int64 free;

    int func_0012DF40(int kind);
};

extern Sizes_0012DEA0 data_002285B8[];
int __stdcall func_0014646E(const char *path, unsigned __int64 *available, unsigned __int64 *total,
                            unsigned __int64 *free);

// Reads the free space of drive U into +0x438 (func_0014646E) and says whether it holds what a kind needs (its
// four sizes from data_002285B8 and 0xc494 bytes).
int Object_00120420::func_0012DF40(int kind)
{
    char path[4] = "X:\\";
    path[0] = 'U';
    if (func_0014646E(path, (unsigned __int64 *)&availableLow, &total, &free))
    {
        if (availableHigh > 0 || availableLow >= data_002285B8[kind].a + data_002285B8[kind].b +
                                                     data_002285B8[kind].c + data_002285B8[kind].d + 0xc494)
        {
            return 1;
        }
    }
    return 0;
}
