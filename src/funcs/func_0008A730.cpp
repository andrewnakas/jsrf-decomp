struct Vector3 {
    float x;
    float y;
    float z;
};

void func_001BAA00();
void __fastcall func_001BAA50();
void __fastcall func_001BAC00(Vector3 *out, const Vector3 *in);
void __fastcall func_001BB2E0(int angle);
void __fastcall func_001BB330(int angle);
void __fastcall func_001BB380(int angle);
float __fastcall func_0014C800(const Vector3 *a, const Vector3 *b);
int func_0004A7A0(float x, float y);

struct Target_0008E380 {
    int unknown_00;
    unsigned int kind;
    Vector3 vec_08;
    int unknown_14;
    unsigned int subKind;
    char unknown_1c[0x10];
    Vector3 dir;
};

struct Object_000A1C50 {
    char unknown_000[0xc54];
    int yaw_c54;
    char unknown_c58[0x64];
    int angles[3];

    int func_0008A730(Target_0008E380 *target);
};

// Classifies an obstacle/wall target's approach type (0..11) from its kind/subKind and dot product against
// the player's forward vector, storing the resulting alignment yaw in yaw_c54.
int Object_000A1C50::func_0008A730(Target_0008E380 *target)
{
    Vector3 forward;
    {
        func_001BAA00();
        func_001BB2E0(angles[0]);
        func_001BB380(angles[2]);
        func_001BB330(angles[1]);
        Vector3 axis;
        axis.x = 0.0f;
        axis.y = 0.0f;
        axis.z = 1.0f;
        func_001BAC00(&forward, &axis);
        func_001BAA50();
    }

    int result;
    switch (target->kind & 0xff) {
    case 1:
        switch (target->subKind & 0xff) {
        case 1:
            result = 0;
            yaw_c54 = func_0004A7A0(-target->dir.x, -target->dir.z);
            break;
        case 2:
            result = 6;
            yaw_c54 = func_0004A7A0(-target->dir.x, -target->dir.z);
            break;
        case 3:
            if (func_0014C800(&forward, &target->dir) < 0.0f) {
                result = 7;
                yaw_c54 = func_0004A7A0(-target->dir.x, -target->dir.z);
            } else {
                result = 1;
                yaw_c54 = func_0004A7A0(-target->dir.x, -target->dir.z);
            }
            break;
        case 4:
            if (func_0014C800(&forward, &target->dir) < 0.0f) {
                result = 8;
                yaw_c54 = func_0004A7A0(-target->dir.x, -target->dir.z);
            } else {
                result = 2;
                yaw_c54 = func_0004A7A0(-target->dir.x, -target->dir.z);
            }
            break;
        }
        break;
    case 2:
        switch (target->subKind & 0xff) {
        case 1:
            result = 3;
            yaw_c54 = func_0004A7A0(target->dir.x, target->dir.z);
            break;
        case 2:
            result = 9;
            yaw_c54 = func_0004A7A0(target->dir.x, target->dir.z);
            break;
        case 3:
            if (func_0014C800(&forward, &target->dir) < 0.0f) {
                result = 10;
                yaw_c54 = func_0004A7A0(target->dir.x, target->dir.z);
            } else {
                result = 4;
                yaw_c54 = func_0004A7A0(target->dir.x, target->dir.z);
            }
            break;
        case 4:
            if (func_0014C800(&forward, &target->dir) < 0.0f) {
                result = 11;
                yaw_c54 = func_0004A7A0(target->dir.x, target->dir.z);
            } else {
                result = 5;
                yaw_c54 = func_0004A7A0(target->dir.x, target->dir.z);
            }
            break;
        }
        break;
    case 3:
    case 4:
        if (func_0014C800(&forward, &target->vec_08) < 0.0f) {
            switch (target->subKind & 0xff) {
            case 1:
                result = 0;
                yaw_c54 = func_0004A7A0(target->dir.x, target->dir.z);
                goto done;
                break;
            case 2:
                result = 6;
                yaw_c54 = func_0004A7A0(target->dir.x, target->dir.z);
                break;
            case 3:
                result = 1;
                yaw_c54 = func_0004A7A0(target->dir.x, target->dir.z);
                break;
            case 4:
                result = 2;
                yaw_c54 = func_0004A7A0(target->dir.x, target->dir.z);
                break;
            }
        } else {
            switch (target->subKind & 0xff) {
            case 1:
                result = 3;
                yaw_c54 = func_0004A7A0(-target->dir.x, -target->dir.z);
                break;
            case 2:
                result = 9;
                yaw_c54 = func_0004A7A0(-target->dir.x, -target->dir.z);
                break;
            case 3:
                result = 4;
                yaw_c54 = func_0004A7A0(-target->dir.x, -target->dir.z);
                break;
            case 4:
                result = 5;
                yaw_c54 = func_0004A7A0(-target->dir.x, -target->dir.z);
                break;
            }
        }
        break;
    }
done:
    return result;
}
