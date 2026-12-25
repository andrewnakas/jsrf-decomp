// "JSRF Game Save Data"
extern unsigned short data_001F9678[];

int __stdcall func_0014646E(const char *path, unsigned __int64 *available, unsigned __int64 *total,
                            unsigned __int64 *free);
unsigned long __stdcall func_00146FA7(const char *root, const unsigned short *title, unsigned long disposition,
                                      unsigned long flags, char *path, unsigned int size);

struct Object_00039BE0 {
    int func_0003A910();
};

extern Object_00039BE0 data_001EFFB0;

// A 64-bit byte count returned by the disk-space query.
union Size_00046FD0 {
    unsigned __int64 quad;
    struct {
        unsigned long low;
        unsigned long high;
    };
};

struct Object_00047110 {
    int func_00046B60(int index);
};

// True when the queried space holds the needed bytes. The 64-bit count is split into its two words first: retail stores
// the high word back into the slot it was loaded from (0x00046BBE, 0x00046BC4).
inline bool Fits(Size_00046FD0 &size, unsigned int needed)
{
    unsigned __int64 quad = size.quad;
    size.low = (unsigned long)quad;
    size.high = (unsigned long)(quad >> 32);
    return size.high > 0 || size.low >= needed;
}

// For slot 8 (the hard disk, drive U) when its free space does not hold the save (func_0003A910 * 3 + 0x8060
// bytes): the number of 16 KB blocks still missing, counted from 5 when "JSRF Game Save Data" is there
// (func_00146FA7) and from 3 when it is not. 0 otherwise.
int Object_00047110::func_00046B60(int index)
{
    int result = 0;
    char root[] = "X:\\";
    if (index == 8) {
        char path[] = "X:\\";
        unsigned int needed = data_001EFFB0.func_0003A910() * 3 + 0x8060;
        Size_00046FD0 available;
        Size_00046FD0 total;
        Size_00046FD0 free;
        path[0] = 'U';
        if (!func_0014646E(path, &available.quad, &total.quad, &free.quad) || !Fits(available, needed)) {
            int blocks = available.low >> 14;
            char save[0x130];
            root[0] = 'U';
            if (func_00146FA7(root, data_001F9678, 3, 0, save, 0x104)) {
                result = 5 - blocks;
            } else {
                result = 3 - blocks;
            }
        }
    }
    return result;
}
