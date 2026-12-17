// Laid out like Direct3D 8's D3DMATERIAL8 (the start of each 0x50-byte material entry).
struct Material_44 {
    float diffuse[4];
    float ambient[4];
    float specular[4];
    float emissive[4];
    float power;
};

// One entry of the device's material table: the material and whether the slot is in use.
struct Entry_50 {
    Material_44 material;
    unsigned long used;
    char unknown_48[8];
};

// The same 0x44 bytes seen as dwords, as func_001509F0 compares them (bit for bit).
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

struct Params;
struct Source;
struct Rect6;

extern Entry_50 *data_00264D4C;
extern unsigned int data_00264D50;

void __fastcall func_00186A30(float *rgba, unsigned long color);
void __fastcall func_001869E0(float *rgb, unsigned long color);
static int func_001509F0(unsigned long flags, const Record_001509F0 *a, const Record_001509F0 *b);


// The Direct3D device wrapper: table 0x1E0F00 (121 slots), constructor 0x14CDB0, 0xE4 bytes.
struct Object_001E0F00 {
    virtual long __stdcall func_0014CF20(const void *iid, void **object);  // slot 0
    virtual unsigned long __stdcall func_0014CF00();  // slot 1
    virtual unsigned long __stdcall func_0014CF80();  // slot 2
    virtual long __stdcall func_00155A60(unsigned long argument1);  // slot 3
    virtual void __stdcall func_00155540(void *handle);  // slot 4
    virtual long __stdcall func_00155560(unsigned long argument1, unsigned long argument2, unsigned long argument3);  // slot 5
    virtual long __stdcall func_00155380(Params *params);  // slot 6
    virtual long __stdcall func_00154D70(int kind, Source *source);  // slot 7
    virtual void *__stdcall func_00154DC0(int kind);  // slot 8
    virtual long __stdcall func_00155150(unsigned long argument1, unsigned long argument2);  // slot 9
    virtual long __stdcall func_00155050(const Params *desc, int again);  // slot 10
    virtual int __stdcall func_00154CF0(Rect6 *out);  // slot 11
    virtual void __stdcall func_00154BB0(unsigned long mode);  // slot 12
    virtual int __stdcall func_001548E0(int index);  // slot 13
    virtual long __stdcall func_0014F720(unsigned long argument1, unsigned long argument2);  // slot 14
    virtual void __stdcall func_0014F6D0(unsigned int index);  // slot 15
    virtual long __stdcall func_00150A70(unsigned long argument1, unsigned long argument2, unsigned long argument3);  // slot 16
    virtual long __stdcall func_00150C00(int index);  // slot 17
    virtual long __stdcall func_00150C70(int index);  // slot 18
};

static int func_001509D0(const unsigned long *a, const unsigned long *b);
static int func_001509F0(unsigned long flags, const Record_001509F0 *a, const Record_001509F0 *b);

// Compares a colour with its alpha: the three dwords through func_001509D0, then the fourth.
static inline int EqualColor4(const unsigned long *a, const unsigned long *b)
{
    return func_001509D0(a, b) && a[3] == b[3];
}

// Returns 1 when `a` and `b` are equal in the dwords at 0x00-0x0C and 0x20-0x28 and, when bit 0 of `flags` is set,
// also at 0x10-0x18, 0x30-0x38 and the float at 0x40. The compiler inlines the first three compares (func_001509D0)
// and calls the last.
static int func_001509F0(unsigned long flags, const Record_001509F0 *a, const Record_001509F0 *b)
{
    if (EqualColor4(a->unknown_00, b->unknown_00) && func_001509D0(a->unknown_20, b->unknown_20)) {
        if (!(flags & 1))
            return 1;
        if (func_001509D0(a->unknown_10, b->unknown_10) && func_001509D0(a->unknown_30, b->unknown_30) &&
            a->unknown_40 == b->unknown_40)
            return 1;
    }
    return 0;
}

// Rides along: the body of src/funcs/func_001509D0.cpp. The function is static, so the
// compiler passes its pointers in registers.
// Compares three dwords of `a` and `b` bit for bit; returns 1 when all are equal.
static int func_001509D0(const unsigned long *a, const unsigned long *b)
{
    if (a[0] == b[0] && a[1] == b[1] && a[2] == b[2])
        return 1;
    return 0;
}

// Rides along: the body of src/funcs/func_00150A70.cpp. It is the only caller: func_001509F0 is static,
// so it needs the caller in view, and the compiler passes `a` in edi and `b` in esi.
// Slot 16: stores a material in entry `argument1` of the material table and makes it current (slot 18).
// `argument2` points at the material itself when bit 0x100 of `argument3` is set, otherwise at five dwords:
// packed diffuse, specular, ambient and emissive colours and the power. When bit 0 or 1 of `argument3` is
// set, an entry in use that already holds an equal material (func_001509F0 with those flags) is made current
// instead, and otherwise the first unused entry (if any) is taken in place of `argument1`. Returns the entry,
// or 0x80070057 when `argument1` is past the end of the table.
long __stdcall Object_001E0F00::func_00150A70(unsigned long argument1, unsigned long argument2,
                                              unsigned long argument3)
{
    unsigned int i;

    if (argument1 < data_00264D50) {
        Material_44 material;
        if (argument3 & 0x100) {
            material = *(const Material_44 *)argument2;
        } else {
            const unsigned long *colors = (const unsigned long *)argument2;
            func_00186A30(material.diffuse, colors[0]);
            func_001869E0(material.ambient, colors[2]);
            func_001869E0(material.specular, colors[1]);
            func_001869E0(material.emissive, colors[3]);
            material.power = *(const float *)&colors[4];
        }
        if (argument3 & 3) {
            for (i = 0; i < data_00264D50; i++) {
                if (data_00264D4C[i].used &&
                    func_001509F0(argument3, (const Record_001509F0 *)&material,
                                  (const Record_001509F0 *)&data_00264D4C[i].material)) {
                    func_00150C70(i);
                    return i;
                }
            }
            for (i = 0; i < data_00264D50; i++) {
                if (!data_00264D4C[i].used) {
                    argument1 = i;
                    break;
                }
            }
        }
        data_00264D4C[argument1].material = material;
        data_00264D4C[argument1].used = 1;
        func_00150C70(argument1);
        return argument1;
    }
    return 0x80070057;
}
