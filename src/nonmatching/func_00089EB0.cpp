/* fuzzy: 85.7 */
struct Vector3 {
    float x;
    float y;
    float z;
};

void __fastcall func_001BA9C0();
void __fastcall func_001BAA50();
void __fastcall func_001BAAA0(float *vector);
void __fastcall func_001BAB20(Vector3 *out, const Vector3 *in);
void __fastcall func_001BB2E0(int angle);
void __fastcall func_001BB330(int angle);
void __fastcall func_001BB380(int angle);
void func_001BB460();
int func_0004A7A0(float x, float y);
float func_0014C820(float value);

static __forceinline float DistXZ_00089EB0(const Vector3 &v)
{
    return func_0014C820(v.x * v.x + v.z * v.z);
}

struct Object_000A1C50 {
    char unknown_000[0xca4];
    float position[3];
    char unknown_cb0[0xc];
    int angle_cbc;
    int angle_cc0;
    int angle_cc4;
    char unknown_cc8[0x1a8];
    int value_e70;

    int func_00089EB0(const Vector3 *point);
};

// Transforms a world point into the player's reversed local frame and classifies its relative height, horizontal
// distance, and bearing into a reaction motion id (0xf0..0xf6) depending on stance flag +0xe70.
int Object_000A1C50::func_00089EB0(const Vector3 *point)
{
    func_001BA9C0();
    func_001BAAA0(position);
    func_001BB2E0(angle_cbc);
    func_001BB380(angle_cc4);
    func_001BB330(angle_cc0 + 0x8000);
    func_001BB460();
    Vector3 local;
    func_001BAB20(&local, point);
    func_001BAA50();

    int angle = func_0004A7A0(-local.x, -local.z);
    float dist = DistXZ_00089EB0(local);
    if (value_e70) {
        if (local.y < 5.0f && dist < 20.0f) {
            if (angle > 0x4000 && dist > 5.0f) {
                return 0xf0;
            }
            if (angle < -0x4000 && dist > 5.0f) {
                return 0xf0;
            }
            return 0xf1;
        }
        if (local.y > 20.0f && dist < 20.0f) {
            if (angle > 0x4000 && dist > 5.0f) {
                return 0xf0;
            }
            if (angle < -0x4000 && dist > 5.0f) {
                return 0xf0;
            }
            return 0xf2;
        }
        if (angle <= 0x5555 && angle >= -0x5555) {
            if (angle > 0x2aaa) {
                return 0xf5;
            }
            if (angle < -0x2aaa) {
                return 0xf6;
            }
            return (angle < 0) ? 0xf4 : 0xf3;
        }
        return 0xf0;
    } else {
        if (local.y < 5.0f && dist < 20.0f) {
            if (angle > 0x4000 && dist > 5.0f) {
                return 0xf4;
            }
            if (angle < -0x4000 && dist > 5.0f) {
                return 0xf3;
            }
            return 0xf1;
        }
        if (local.y > 20.0f && dist < 20.0f) {
            if (angle > 0x4000 && dist > 5.0f) {
                return 0xf4;
            }
            if (angle < -0x4000 && dist > 5.0f) {
                return 0xf3;
            }
            return 0xf2;
        }
        if (angle > 0x2aaa) {
            return (angle <= 0x5555) ? 0xf6 : 0xf4;
        }
        if (angle < -0x2aaa) {
            return (angle >= -0x5555) ? 0xf5 : 0xf3;
        }
        return 0xf0;
    }
}
