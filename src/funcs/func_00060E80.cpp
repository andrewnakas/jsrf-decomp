struct Desc_00060E80 {
    float value_000;
    float value_004;
    float value_008;
    char unknown_00c[0x18];
    float vec_024[3][3];
    char unknown_048[0xc];
    int color_054[3][4];
    char unknown_084[0x60];
    float value_0e4;
    char unknown_0e8[0x10];
    int value_0f8;
    int unknown_0fc;
    float value_100;
    int value_104;
    float value_108;
    float value_10c;
    float value_110;
    int unknown_114;
    float value_118;
    float value_11c;
    float value_120;
    char unknown_124[8];
    int value_12c;
    char unknown_130[0x14];
    int value_144;
    float value_148;
    int unknown_14c;
    float value_150;
    char unknown_154[0x60];
    float value_1b4;
    int value_1b8;
    int unknown_1bc;
    float value_1c0;
    int value_1c4;
    char unknown_1c8[0x5b0 - 0x1c8];
};

struct Object_00062390 {
    char unknown_000[0x294];
    Desc_00060E80 current;
    char unknown_844[0x900 - 0x844];
    Desc_00060E80 start;
    char unknown_eb0[0xf6c - 0xeb0];
    Desc_00060E80 target;
    float blend;

    void func_00060E80();
};

static inline float LerpFloat(float from, float to, float t)
{
    return (1.0f - t) * from + t * to;
}

static inline int LerpInt(int from, int to, float t)
{
    return (int)(from * (1.0f - t) + to * t);
}

// Linearly interpolates the active effect parameters (+0x294) between start (+0x900) and target (+0xf6c) using
// blend (+0x151c).
void Object_00062390::func_00060E80()
{
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 2; j++) {
            current.vec_024[i][j] = LerpFloat(start.vec_024[i][j], target.vec_024[i][j], blend);
        }
        for (int j = 0; j < 4; j++) {
            current.color_054[i][j] = LerpInt(start.color_054[i][j], target.color_054[i][j], blend);
        }
    }

    current.value_000 = LerpFloat(start.value_000, target.value_000, blend);
    current.value_004 = LerpFloat(start.value_004, target.value_004, blend);
    current.value_008 = LerpFloat(start.value_008, target.value_008, blend);
    current.value_0e4 = LerpFloat(start.value_0e4, target.value_0e4, blend);
    current.value_0f8 = LerpInt(start.value_0f8, target.value_0f8, blend);
    current.value_100 = LerpFloat(start.value_100, target.value_100, blend);
    current.value_104 = LerpInt(start.value_104, target.value_104, blend);
    current.value_108 = LerpFloat(start.value_108, target.value_108, blend);
    current.value_10c = LerpFloat(start.value_10c, target.value_10c, blend);
    current.value_110 = LerpFloat(start.value_110, target.value_110, blend);
    current.value_118 = LerpFloat(start.value_118, target.value_118, blend);
    current.value_11c = LerpFloat(start.value_11c, target.value_11c, blend);
    current.value_120 = LerpFloat(start.value_120, target.value_120, blend);
    current.value_12c = LerpInt(start.value_12c, target.value_12c, blend);
    current.value_144 = LerpInt(start.value_144, target.value_144, blend);
    current.value_148 = LerpFloat(start.value_148, target.value_148, blend);
    current.value_150 = LerpFloat(start.value_150, target.value_150, blend);
    current.value_1b4 = LerpFloat(start.value_1b4, target.value_1b4, blend);
    current.value_1b8 = LerpInt(start.value_1b8, target.value_1b8, blend);
    current.value_1c0 = LerpFloat(start.value_1c0, target.value_1c0, blend);
    current.value_1c4 = LerpInt(start.value_1c4, target.value_1c4, blend);
}
