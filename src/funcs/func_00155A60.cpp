struct DisplayMode;
struct Format;

typedef long (__stdcall *ModeCallback)(DisplayMode *mode, unsigned int index, void *context);

unsigned long __stdcall func_00199820(unsigned int version);
long __stdcall func_00199A30(unsigned int adapter, unsigned long type, void *caps);
void *__stdcall func_0014A83E(unsigned long flags, unsigned long size);
int __stdcall func_0014A85B(void *handle);
long __cdecl func_001559D0(unsigned long d3d, ModeCallback callback, void *context);
long __stdcall func_001554F0(void *first, void *second, unsigned long *count);
long __stdcall func_00155500(const Format *format, void *unused, unsigned long *out);

extern unsigned long data_002650DC;

struct CapsInfo {
    char unknown_00[0xD4];
    unsigned long value_d4;
    unsigned long modes[1];
};

// The Direct3D device wrapper: table 0x1E0F00.
struct Object_001E0F00 {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual long __stdcall func_00155A60(unsigned long argument1);  // slot 3
};

// Slot 3: creates a temporary Direct3D handle, counts and fills the supported display modes into a newly allocated
// CapsInfo block, queries device caps into it, and returns the block pointer (or -1 on failure).
long __stdcall Object_001E0F00::func_00155A60(unsigned long argument1)
{
    if (!data_002650DC) {
        long result = 0;
        data_002650DC = func_00199820(0);
        if (data_002650DC) {
            unsigned long count = 0;
            func_001559D0(data_002650DC, (ModeCallback)func_001554F0, &count);
            if (count) {
                CapsInfo *info = (CapsInfo *)func_0014A83E(0x40, count * 4 + 0xDC);
                if (info) {
                    func_001559D0(data_002650DC, (ModeCallback)func_00155500, info->modes);
                    info->value_d4 = count;
                    if (func_00199A30(0, 1, info) >= 0)
                        result = (long)info;
                    else
                        func_0014A85B(info);
                }
            }
            data_002650DC = 0;
        }
        return result ? result : -1;
    }
    return -1;
}
