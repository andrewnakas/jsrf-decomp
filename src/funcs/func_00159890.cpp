/* cflags: /Oy- */
// The device object at 0x265110: slot 9 gives a stage's three scale factors (asked with 7 or 8 and 0), slot 29 takes
// a stage's 4x4 matrix.
struct Interface_00265110 {
    virtual void __stdcall slot0();
    virtual void __stdcall slot1();
    virtual void __stdcall slot2();
    virtual void __stdcall slot3();
    virtual void __stdcall slot4();
    virtual void __stdcall slot5();
    virtual void __stdcall slot6();
    virtual void __stdcall slot7();
    virtual void __stdcall slot8();
    virtual const float *__stdcall slot9(unsigned long kind, unsigned long index);
    virtual void __stdcall slot10();
    virtual void __stdcall slot11();
    virtual void __stdcall slot12();
    virtual void __stdcall slot13();
    virtual void __stdcall slot14();
    virtual void __stdcall slot15();
    virtual void __stdcall slot16();
    virtual void __stdcall slot17();
    virtual void __stdcall slot18();
    virtual void __stdcall slot19();
    virtual void __stdcall slot20();
    virtual void __stdcall slot21();
    virtual void __stdcall slot22();
    virtual void __stdcall slot23();
    virtual void __stdcall slot24();
    virtual void __stdcall slot25();
    virtual void __stdcall slot26();
    virtual void __stdcall slot27();
    virtual void __stdcall slot28();
    virtual long __stdcall slot29(unsigned long index, const float *matrix);
};

extern Interface_00265110 *data_00265110;

// The mode of each entry (set by slot 12, 0x159700).
extern unsigned long data_002650F0[];

// The 4x4 matrix the entry's values are spread into; only the first two columns are written here.
extern float data_0022E9C0[4][4];

// A class whose table is at 0x1E1640 (26 slots; Release 0x159D40, created by 0x159D70).
struct Object_001E1640 {
    virtual void __stdcall func_00159890(unsigned long index, const float *values);  // slot 14
};

// Slot 14: builds the matrix for entry `index` from `values` the way the entry's mode (0x2650F0) wants it and passes
// it to slot 29 of the device; mode 8 passes `values` itself as the matrix. Nothing for a mode outside 1 to 8.
void __stdcall Object_001E1640::func_00159890(unsigned long index, const float *values)
{
    const float *scale;
    switch (data_002650F0[index]) {
    case 4:
        scale = data_00265110->slot9(7, 0);
        data_0022E9C0[0][0] = scale[0] * values[0];
        data_0022E9C0[0][1] = scale[0] * values[2];
        data_0022E9C0[1][0] = values[0] * scale[1];
        data_0022E9C0[1][1] = scale[1] * values[2];
        data_0022E9C0[2][0] = scale[2] * values[0];
        data_0022E9C0[2][1] = scale[2] * values[2];
        data_0022E9C0[3][0] = values[1];
        data_0022E9C0[3][1] = values[3];
        data_00265110->slot29(index, &data_0022E9C0[0][0]);
        break;
    case 1:
        data_0022E9C0[0][0] = values[0];
        data_0022E9C0[0][1] = 0.0f;
        data_0022E9C0[1][0] = 0.0f;
        data_0022E9C0[1][1] = -values[2];
        data_0022E9C0[2][0] = 0.0f;
        data_0022E9C0[2][1] = 0.0f;
        data_0022E9C0[3][0] = values[1];
        data_0022E9C0[3][1] = values[3];
        data_00265110->slot29(index, &data_0022E9C0[0][0]);
        break;
    case 5:
        scale = data_00265110->slot9(8, 0);
        data_0022E9C0[0][0] = scale[0] * values[0];
        data_0022E9C0[0][1] = scale[0] * values[2];
        data_0022E9C0[1][0] = values[0] * scale[1];
        data_0022E9C0[1][1] = scale[1] * values[2];
        data_0022E9C0[2][0] = scale[2] * values[0];
        data_0022E9C0[2][1] = scale[2] * values[2];
        data_0022E9C0[3][0] = values[1];
        data_0022E9C0[3][1] = values[3];
        data_00265110->slot29(index, &data_0022E9C0[0][0]);
        break;
    case 2:
        data_0022E9C0[0][0] = values[0];
        data_0022E9C0[0][1] = 0.0f;
        data_0022E9C0[1][0] = 0.0f;
        data_0022E9C0[1][1] = -values[2];
        data_0022E9C0[2][0] = 0.0f;
        data_0022E9C0[2][1] = 0.0f;
        data_0022E9C0[3][0] = values[1];
        data_0022E9C0[3][1] = values[3];
        data_00265110->slot29(index, &data_0022E9C0[0][0]);
        break;
    case 3:
        data_0022E9C0[0][0] = values[0];
        data_0022E9C0[0][1] = 0.0f;
        data_0022E9C0[1][0] = 0.0f;
        data_0022E9C0[1][1] = 0.0f;
        data_0022E9C0[2][0] = 0.0f;
        data_0022E9C0[2][1] = -values[2];
        data_0022E9C0[3][0] = values[1];
        data_0022E9C0[3][1] = values[3];
        data_00265110->slot29(index, &data_0022E9C0[0][0]);
        break;
    case 6:
        data_0022E9C0[0][0] = values[0];
        data_0022E9C0[0][1] = values[4];
        data_0022E9C0[1][0] = values[1];
        data_0022E9C0[1][1] = values[5];
        data_0022E9C0[2][0] = values[2];
        data_0022E9C0[2][1] = values[6];
        data_0022E9C0[3][0] = values[3];
        data_0022E9C0[3][1] = values[7];
        data_00265110->slot29(index, &data_0022E9C0[0][0]);
        break;
    case 7:
        data_0022E9C0[0][0] = values[0];
        data_0022E9C0[0][1] = values[3];
        data_0022E9C0[1][0] = values[1];
        data_0022E9C0[1][1] = values[4];
        data_0022E9C0[2][0] = values[2];
        data_0022E9C0[2][1] = values[5];
        data_0022E9C0[3][0] = 0.0f;
        data_0022E9C0[3][1] = 0.0f;
        data_00265110->slot29(index, &data_0022E9C0[0][0]);
        break;
    case 8:
        data_00265110->slot29(index, values);
        break;
    }
}
