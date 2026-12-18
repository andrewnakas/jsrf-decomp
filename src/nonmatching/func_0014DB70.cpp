/* cflags: /Oy- */
/* fuzzy: 92.3 */
struct Vector3 {
    float x;
    float y;
    float z;
};

struct Matrix {
    unsigned long m[4][4];
};

// A 4x4 matrix row (0x10 bytes); only the first three components are read by func_0014DB40.
struct Row_0014DB40 {
    Vector3 xyz;
    float w;
};

// Laid out like Direct3D 8's D3DMATERIAL8 (the start of each 0x50-byte material entry).
struct Material_44 {
    float diffuse[4];
    float ambient[4];
    float specular[4];
    float emissive[4];
    float power;
};

struct Entry_50 {
    Material_44 material;
    unsigned long used;
    unsigned long unknown_48;
    unsigned long unknown_4C;
};

struct Params;
struct Source;
struct Rect6;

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
    virtual long __stdcall func_0014FA40(unsigned long argument1, unsigned long argument2);  // slot 19
    virtual long __stdcall func_0014FB20(unsigned long argument1);  // slot 20
    virtual long __stdcall func_0014FBB0(unsigned long color);  // slot 21
    virtual void __stdcall func_0014FDB0(unsigned long color);  // slot 22
    virtual long __stdcall func_00154560(unsigned long argument1, unsigned long argument2, unsigned long argument3, unsigned long argument4);  // slot 23
    virtual void __stdcall func_0014D020(unsigned long value);  // slot 24
    virtual long __stdcall func_0014D030(unsigned long flags);  // slot 25
    virtual long __stdcall func_001542A0(unsigned long argument1, unsigned long argument2, unsigned long argument3);  // slot 26

    void func_00154360(Matrix *out);

    char unknown_04[0x60];
    Matrix **stack;
};

extern Object_001E0F00 *data_002650D8;

// The constant block handed to the vertex shader: data_00264C60 to data_00264C9F.
extern Matrix data_00264C60;
// Light 0's diffuse and specular colours.
extern Vector3 data_00264CA4;
extern Vector3 data_00264CB4;
extern Vector3 data_00264D08;
extern Vector3 data_00264D18;
extern float data_00264D28[3];
extern float data_00264D38[3];
// The current material entry.
extern Entry_50 *data_00264D48;

void __stdcall func_001905F0(long reg, const void *data, unsigned long count);
void *__fastcall func_0014DA30(const Matrix *a, const Matrix *b);
void __fastcall func_00186990(Vector3 *out, const float *scale, const float *a, const float *b);
void __fastcall func_00186950(Vector3 *destination, const Vector3 *first, const Vector3 *second);
void __fastcall func_0014C410(Vector3 *out, const Vector3 *in);
static void func_0014DB40(Vector3 *out, const Vector3 *v, const Row_0014DB40 *rows);

// A class whose table is at 0x1E1220 (6 slots; created by 0x14E430).
struct Object_001E1220 {
    virtual long __stdcall func_0014E200(const void *iid, void **object);  // slot 0
    virtual unsigned long __stdcall func_0014E1F0();  // slot 1
    virtual unsigned long __stdcall func_0014E2B0();  // slot 2
    virtual long __stdcall func_0014D9F0();  // slot 3
    virtual void __stdcall func_0014DA20();  // slot 4
    virtual long __stdcall func_0014DB70(unsigned long first, unsigned long second, unsigned long third);  // slot 5
};

// Slot 5: sets vertex shader constants from register `first` (func_001905F0). With data (`second`), `third`
// registers of it. Otherwise `third` names what to load:
// - 1 to 7 (low nibble): four registers of a matrix: the device's slot-26 matrix 1 combined with the matrix
//   stack top (func_0014DA30), the transposed stack top (func_00154360) or slot-26 matrices 1, 6, 7, 8, 9;
// - 0x10 to 0x80: one to four of the vectors at 0x264D28, 0x264D38, 0x264D08, 0x264D18, the last two possibly
//   turned by the stack top (func_0014DB40);
// - 0x100: the current material entry (5 registers); 0x200: the lit material colours (4 registers);
// - 0x1000 to 0x3000: column 0 to 2 of the stack top; 0x4000 to 0x6000: rows 0 to 2 of that column, normalized.
// Returns 0, or 0x80070057 for any other `third`.
// func_0014DB40 is a static function with this one caller; the compiler passes its arguments in registers
// (out in esi, the vector in ebx, the rows in edi), as retail does. Retail keeps the shared 0x80070057 return
// right after the first switch; this form keeps it after the second (VC7 keeps the last jump table's copy).
long __stdcall Object_001E1220::func_0014DB70(unsigned long first, unsigned long second, unsigned long third)
{
    long reg = (long)first;
    Vector3 *block = (Vector3 *)&data_00264C60;
    const Matrix *top;
    long result;

    if (!second) {
        if (third & 0xF) {
            switch (third) {
            case 1:
                data_002650D8->func_001542A0(1, (unsigned long)&data_00264C60, 0);
                func_001905F0(reg, func_0014DA30(&data_00264C60, *data_002650D8->stack), 4);
                result = 0;
                break;
            case 2:
                data_002650D8->func_00154360(&data_00264C60);
                func_001905F0(reg, &data_00264C60, 4);
                result = 0;
                break;
            case 3:
                data_002650D8->func_001542A0(1, (unsigned long)&data_00264C60, 1);
                func_001905F0(reg, &data_00264C60, 4);
                result = 0;
                break;
            case 4:
                data_002650D8->func_001542A0(6, (unsigned long)&data_00264C60, 1);
                func_001905F0(reg, &data_00264C60, 4);
                result = 0;
                break;
            case 5:
                data_002650D8->func_001542A0(7, (unsigned long)&data_00264C60, 1);
                func_001905F0(reg, &data_00264C60, 4);
                result = 0;
                break;
            case 6:
                data_002650D8->func_001542A0(8, (unsigned long)&data_00264C60, 1);
                func_001905F0(reg, &data_00264C60, 4);
                result = 0;
                break;
            case 7:
                data_002650D8->func_001542A0(9, (unsigned long)&data_00264C60, 1);
                func_001905F0(reg, &data_00264C60, 4);
                result = 0;
                break;
            default:
                result = 0x80070057;
                break;
            }
        } else if (third & 0xF0) {
            switch (third) {
            case 0x20:
                func_001905F0(reg, data_00264D28, 1);
                func_001905F0(reg + 1, data_00264D38, 1);
                func_0014DB40(block, &data_00264D08, (const Row_0014DB40 *)*data_002650D8->stack);
                func_001905F0(reg + 2, block, 1);
                func_0014DB40(block, &data_00264D18, (const Row_0014DB40 *)*data_002650D8->stack);
                func_001905F0(reg + 3, block, 1);
                result = 0;
                break;
            case 0x50:
                func_0014DB40(block, &data_00264D08, (const Row_0014DB40 *)*data_002650D8->stack);
                func_001905F0(reg, block, 1);
                result = 0;
                break;
            case 0x60:
                func_0014DB40(block, &data_00264D18, (const Row_0014DB40 *)*data_002650D8->stack);
                func_001905F0(reg, block, 1);
                result = 0;
                break;
            case 0x70:
                func_001905F0(reg, data_00264D28, 1);
                result = 0;
                break;
            case 0x80:
                func_001905F0(reg, data_00264D38, 1);
                result = 0;
                break;
            case 0x30:
                func_001905F0(reg, &data_00264D08, 1);
                result = 0;
                break;
            case 0x40:
                func_001905F0(reg, &data_00264D18, 1);
                result = 0;
                break;
            case 0x10:
                func_001905F0(reg, data_00264D28, 1);
                func_001905F0(reg + 1, data_00264D38, 1);
                func_001905F0(reg + 2, &data_00264D08, 1);
                func_001905F0(reg + 3, &data_00264D18, 1);
                result = 0;
                break;
            default:
                result = 0x80070057;
                break;
            }
        } else if (third & 0xF00) {
            switch (third) {
            case 0x100:
                func_001905F0(reg, data_00264D48, 5);
                result = 0;
                break;
            case 0x200: {
                Entry_50 *entry = data_00264D48;
                func_00186990(&block[0], data_00264D38, entry->material.ambient, entry->material.emissive);
                func_00186950((Vector3 *)data_00264C60.m[1], (const Vector3 *)entry->material.diffuse, &data_00264CA4);
                data_00264C60.m[1][3] = *(const unsigned long *)&entry->material.diffuse[3];
                func_00186950((Vector3 *)data_00264C60.m[2], (const Vector3 *)entry->material.specular, &data_00264CB4);
                data_00264C60.m[3][0] = *(const unsigned long *)&entry->material.power;
                data_00264C60.m[3][1] = entry->used;
                data_00264C60.m[3][2] = entry->unknown_48;
                data_00264C60.m[3][3] = 0;
                func_001905F0(reg, &data_00264C60, 4);
                result = 0;
                break;
            }
            default:
                result = 0x80070057;
                break;
            }
        } else if (third & 0xF000) {
            switch (third) {
            case 0x1000:
                top = *data_002650D8->stack;
                data_00264C60.m[0][0] = top->m[0][0];
                data_00264C60.m[0][1] = top->m[1][0];
                data_00264C60.m[0][2] = top->m[2][0];
                data_00264C60.m[0][3] = top->m[3][0];
                func_001905F0(reg, &data_00264C60, 1);
                result = 0;
                break;
            case 0x2000:
                top = *data_002650D8->stack;
                data_00264C60.m[0][0] = top->m[0][1];
                data_00264C60.m[0][1] = top->m[1][1];
                data_00264C60.m[0][2] = top->m[2][1];
                data_00264C60.m[0][3] = top->m[3][1];
                func_001905F0(reg, &data_00264C60, 1);
                result = 0;
                break;
            case 0x3000:
                top = *data_002650D8->stack;
                data_00264C60.m[0][0] = top->m[0][2];
                data_00264C60.m[0][1] = top->m[1][2];
                data_00264C60.m[0][2] = top->m[2][2];
                data_00264C60.m[0][3] = top->m[3][2];
                func_001905F0(reg, &data_00264C60, 1);
                result = 0;
                break;
            case 0x4000:
                top = *data_002650D8->stack;
                data_00264C60.m[0][0] = top->m[0][0];
                data_00264C60.m[0][1] = top->m[1][0];
                data_00264C60.m[0][2] = top->m[2][0];
                func_0014C410(block, block);
                func_001905F0(reg, &data_00264C60, 1);
                result = 0;
                break;
            case 0x5000:
                top = *data_002650D8->stack;
                data_00264C60.m[0][0] = top->m[0][1];
                data_00264C60.m[0][1] = top->m[1][1];
                data_00264C60.m[0][2] = top->m[2][1];
                func_0014C410(block, block);
                func_001905F0(reg, &data_00264C60, 1);
                result = 0;
                break;
            case 0x6000:
                top = *data_002650D8->stack;
                data_00264C60.m[0][0] = top->m[0][2];
                data_00264C60.m[0][1] = top->m[1][2];
                data_00264C60.m[0][2] = top->m[2][2];
                func_0014C410(block, block);
                func_001905F0(reg, &data_00264C60, 1);
                result = 0;
                break;
            default:
                result = 0x80070057;
                break;
            }
        } else {
            result = 0x80070057;
        }
    } else {
        func_001905F0(reg, (const void *)second, third);
        result = 0;
    }
    return result;
}

float __fastcall func_0014C800(const Vector3 *a, const Vector3 *b);

// Transforms `v` by the three rows of `rows` (dot products) and normalizes the result into `out`.
static void func_0014DB40(Vector3 *out, const Vector3 *v, const Row_0014DB40 *rows)
{
    out->x = func_0014C800(&rows[0].xyz, v);
    out->y = func_0014C800(&rows[1].xyz, v);
    out->z = func_0014C800(&rows[2].xyz, v);
    func_0014C410(out, out);
}
