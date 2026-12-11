/* fuzzy: 98.3 */
struct Viewport {
    long x;
    long y;
    long width;
    long height;
    float min_z;
    float max_z;
};

extern Viewport data_00264ED0;
extern float data_00264E78;
extern float data_00264E7C;
extern float data_00264E80;
extern float data_00264E84;
extern float data_00264E88;
extern float data_00264E8C;
extern float data_00264E90;
extern float data_00264E94;
// File-static in retail: only this function refers to it (one store, at 0x153B5D).
static float data_00264E98;
extern float data_0022E6AC;
extern float data_0022E6B0;

float __fastcall func_0014C640(int angle);
int __cdecl func_0014C7D0(float y, float x);

// The Direct3D device wrapper: table 0x1E0F00 (121 slots).
struct Object_001E0F00 {
    void func_00153A90();

    char unknown_00[0x40];
    float value_40;
    float value_44;
    long value_48;
    char unknown_4C[4];
    float value_50;
    float value_54;
    char unknown_58[8];
    float value_60;
    float value_64;
};

// Rebuilds the frustum-culling plane and depth globals from the viewport, FOV and near/far planes.
void Object_001E0F00::func_00153A90()
{
    int halfFov = value_48 >> 1;
    data_00264E80 = 1.0f / func_0014C640(halfFov);
    data_00264E84 = -value_54;
    data_00264E88 = 1.0f / func_0014C640(halfFov);
    data_00264E8C = value_54;

    float scaled = (float)(int)((unsigned long)data_00264ED0.height >> 1) * value_60;
    int vertAngle = func_0014C7D0(scaled, value_50);
    data_00264E78 = 1.0f / func_0014C640(vertAngle);
    data_00264E7C = (scaled * value_54) / (float)(int)((unsigned long)data_00264ED0.width >> 1);
    data_00264E90 = 1.0f / func_0014C640(vertAngle);
    data_00264E94 = -data_00264E7C;
    data_00264E98 = value_64;
    data_0022E6AC = value_40;
    data_0022E6B0 = value_44;
}
