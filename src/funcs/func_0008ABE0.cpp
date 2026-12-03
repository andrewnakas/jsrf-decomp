struct Vector3 {
    float x;
    float y;
    float z;
};

void func_001BAA00();
void __fastcall func_001BB2E0(int angle);
void __fastcall func_001BB330(int angle);
void __fastcall func_001BB380(int angle);
void __fastcall func_001BAC00(Vector3 *out, const Vector3 *in);
void __fastcall func_001BAA50();
float __fastcall func_0014C800(const Vector3 *a, const Vector3 *b);
int func_0004A7A0(float x, float y);

struct Target_0008E380 {
    int kind;
    int unknown_04;
    Vector3 position;
    int unknown_14;
    unsigned int flags;
    Vector3 side;
    float value;
    Vector3 axis;
    Target_0008E380 *next;
};

struct Object_000A1C50 {
    char unknown_000[0xc54];
    int yaw;
    char unknown_c58[0x64];
    int angle_cbc;
    int angle_cc0;
    int angle_cc4;

    int func_0008ABE0(Target_0008E380 *target);
};

int Object_000A1C50::func_0008ABE0(Target_0008E380 *target)
{
    Vector3 forward;
    Vector3 unitZ;
    int result;

    func_001BAA00();
    func_001BB2E0(angle_cbc);
    func_001BB380(angle_cc4);
    func_001BB330(angle_cc0);
    unitZ.x = 0.0f;
    unitZ.y = 0.0f;
    unitZ.z = 1.0f;
    func_001BAC00(&forward, &unitZ);
    func_001BAA50();

    if (func_0014C800(&target->axis, &forward) >= 0.0f) {
        if (func_0014C800(&target->side, &target->position) <= 0.0f) {
            switch (target->flags & 0xff) {
            case 1:
            case 2:
                result = 0;
                break;
            case 3:
                result = 1;
                break;
            case 4:
                result = 2;
                break;
            }
            yaw = func_0004A7A0(target->axis.x, target->axis.z);
        } else {
            switch (target->flags & 0xff) {
            case 1:
            case 2:
                result = 3;
                break;
            case 3:
                result = 4;
                break;
            case 4:
                result = 5;
                break;
            }
            yaw = func_0004A7A0(target->axis.x, target->axis.z);
        }
    } else {
        if (func_0014C800(&target->side, &target->position) <= 0.0f) {
            switch (target->flags & 0xff) {
            case 1:
            case 2:
                result = 6;
                break;
            case 3:
                result = 7;
                break;
            case 4:
                result = 8;
                break;
            }
        } else {
            switch (target->flags & 0xff) {
            case 1:
            case 2:
                result = 9;
                break;
            case 3:
                result = 10;
                break;
            case 4:
                result = 11;
                break;
            }
        }
        yaw = func_0004A7A0(-target->axis.x, -target->axis.z);
    }
    return result;
}
