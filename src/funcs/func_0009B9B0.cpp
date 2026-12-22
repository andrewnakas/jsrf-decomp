struct Vector3 {
    float x;
    float y;
    float z;
};

int func_0014C7D0(float x, float z);
void func_001BAA00();
void __fastcall func_001BAA50();
void __fastcall func_001BAAA0(float *vector);
void __fastcall func_001BAB20(Vector3 *out, const Vector3 *in);
void __fastcall func_001BB2E0(int angle);
void __fastcall func_001BB330(int angle);
void __fastcall func_001BB380(int angle);

// The player (object 0x2c).
struct Object_000A1C50 {
    char unknown_000[0xa28];
    int value_a28;
    int value_a2c;
    int value_a30;
    int value_a34;
    char unknown_a38[0x1d8];
    int value_c10;
    int value_c14;
    char unknown_c18[4];
    int value_c1c;
    char unknown_c20[4];
    int value_c24;
    Vector3 direction;
    int value_c34;
    char unknown_c38[4];
    int value_c3c;
    char unknown_c40[0x64];
    Vector3 position;
    char unknown_cb0[0xc];
    int angles[3];

    float func_000A0280(int kind);
    int func_000A0320();
    int func_0009B9B0();
};

// Once (0xc10): clears 0xc24 and 0xc14, 0xc1c -1; takes the point 100 behind the player (its angles at 0xcbc) and
// the heading toward it (func_0014C7D0), keeps that heading's forward axis at 0xc28, value 6 at 0xc3c, kind 0x102 (or
// 0x103) at 0xa28 with func_000A0280 of it at 0xa2c; returns 1, or 0 when already done.
int Object_000A1C50::func_0009B9B0()
{
    if (value_c10)
    {
        return 0;
    }
    value_c24 = 0;
    value_c14 = 0;
    value_c1c = -1;
    func_001BAA00();
    func_001BAAA0(&position.x);
    func_001BB2E0(angles[0]);
    func_001BB380(angles[2]);
    func_001BB330(angles[1]);
    Vector3 axis;
    Vector3 point;
    axis.x = 0.0f;
    axis.y = 0.0f;
    axis.z = -100.0f;
    func_001BAB20(&point, &axis);
    func_001BAA50();
    int side = func_000A0320() ? 7 : 0;
    axis.x = point.x - position.x;
    axis.z = point.z - position.z;
    int heading = func_0014C7D0(axis.x, axis.z);
    func_001BAA00();
    func_001BB330(heading);
    axis.x = 0.0f;
    axis.y = 0.0f;
    axis.z = 1.0f;
    func_001BAB20(&direction, &axis);
    func_001BAA50();
    value_c34 = 0;
    int kind;
    switch (side)
    {
    case 1:
        value_c3c = 6;
        kind = 0x103;
        break;
    default:
        value_c3c = 6;
        kind = 0x102;
        break;
    }
    value_a28 = kind;
    value_a2c = (int)func_000A0280(kind);
    value_a30 = 0;
    value_a34 = 0;
    value_c10 = 1;
    return 1;
}
