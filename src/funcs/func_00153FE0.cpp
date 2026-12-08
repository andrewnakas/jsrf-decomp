struct Viewport {
    long x;
    long y;
    long width;
    long height;
    float min_z;
    float max_z;
};

extern Viewport data_00264ED0;
extern float data_00264EE8;
extern float data_00264EEC;
extern float data_00264EF0;
extern float data_00264EF4;

float __fastcall func_0014C660(int angle);

// The Direct3D device wrapper: table 0x1E0F00 (121 slots).
struct Object_001E0F00 {
    virtual long __stdcall func_00153FE0(long first, float second, float third);  // slot 31

    void func_00153A90();
    long func_00153EC0();

    char unknown_04[0x3C];
    float value_40;
    float value_44;
    long value_48;
    char unknown_4C[4];
    float value_50;
    float value_54;
    float value_58;
    float value_5C;
    float value_60;
};

// Slot 31: stores the field of view and near/far planes, computes the projection scale and screen-center globals
// from the current viewport, and rebuilds the projection matrix (0x153A90, 0x153EC0).
long __stdcall Object_001E0F00::func_00153FE0(long first, float second, float third)
{
    value_40 = second;
    value_44 = third;
    value_48 = first;

    float t = func_0014C660(first >> 1);
    value_54 = t;
    value_58 = third / (third - second);
    value_5C = 1.0f / third;

    float scale = (float)((unsigned long)data_00264ED0.width >> 1) / t;
    value_50 = scale;
    data_00264EE8 = scale;
    data_00264EEC = (float)(int)(data_00264ED0.x + ((unsigned long)data_00264ED0.width >> 1));
    data_00264EF0 = -(value_60 * value_50);
    data_00264EF4 = (float)(int)(data_00264ED0.y + ((unsigned long)data_00264ED0.height >> 1));

    func_00153A90();
    return func_00153EC0();
}
