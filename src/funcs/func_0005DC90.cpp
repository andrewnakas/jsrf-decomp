/* const: 0x10000 */
struct Vector3 {
    float x;
    float y;
    float z;
};

struct View_00050860 {
    Vector3 eye;
    Vector3 target;
    int unknown_18;
    int unknown_1c;
    char unknown_20[0x20];
};

struct VecKey_0005DC90 {
    unsigned int frame;
    Vector3 value;
};

struct IntKey_0005DC90 {
    unsigned int frame;
    int value;
};

struct PathData_0005DC90 {
    VecKey_0005DC90 *eyeKeys;
    VecKey_0005DC90 *targetKeys;
    IntKey_0005DC90 *rollKeys;
    IntKey_0005DC90 *fovKeys;
    unsigned int eyeCount;
    unsigned int targetCount;
    unsigned int rollCount;
    unsigned int fovCount;
};

struct Path_00050860 {
    PathData_0005DC90 *data;
};

unsigned int func_0014C690(float value);
void __fastcall func_0014C8B0(Vector3 *out, const Vector3 *from, const Vector3 *to, float amount);
void __fastcall func_001BAB20(Vector3 *out, const Vector3 *in);

// Evaluates a camera path at `time` into `out` (starting from `view`), interpolating eye, target, roll (+0x18)
// and fov (+0x1c) keyframe tracks and transforming eye/target through the current matrix.
void func_0005DC90(const View_00050860 *view, Path_00050860 *path, float time, View_00050860 *out)
{
    PathData_0005DC90 *data = path->data;
    *out = *view;

    if (data->eyeKeys) {
        VecKey_0005DC90 *keys = data->eyeKeys;
        unsigned int base = keys[0].frame;
        unsigned int i;
        for (i = data->eyeCount - 1; i >= 0; i--) {
            if ((float)(keys[i].frame - base) <= time) {
                break;
            }
        }
        keys += i;
        if (i == data->eyeCount - 1) {
            func_001BAB20(&out->eye, &keys->value);
        } else {
            Vector3 temp;
            float t = time - (float)(keys->frame - base);
            func_0014C8B0(&temp, &keys->value, &keys[1].value, t);
            func_001BAB20(&out->eye, &temp);
        }
    }

    if (data->targetKeys) {
        VecKey_0005DC90 *keys = data->targetKeys;
        unsigned int base = keys[0].frame;
        unsigned int i;
        for (i = data->targetCount - 1; i >= 0; i--) {
            if ((float)(keys[i].frame - base) <= time) {
                break;
            }
        }
        keys += i;
        if (i == data->targetCount - 1) {
            func_001BAB20(&out->target, &keys->value);
        } else {
            Vector3 temp;
            float t = time - (float)(keys->frame - base);
            func_0014C8B0(&temp, &keys->value, &keys[1].value, t);
            func_001BAB20(&out->target, &temp);
        }
    }

    if (data->rollKeys) {
        IntKey_0005DC90 *keys = data->rollKeys;
        unsigned int base = keys[0].frame;
        unsigned int i;
        for (i = data->rollCount - 1; i >= 0; i--) {
            if ((float)(keys[i].frame - base) <= time) {
                break;
            }
        }
        if (i == data->rollCount - 1) {
            out->unknown_18 = keys[i].value;
        } else {
            float t = time - (float)(keys[i].frame - base);
            int v0 = keys[i].value;
            int diff = keys[i + 1].value - v0;
            if (diff > 0x8000) {
                diff -= 0x10000;
            } else if (diff < -0x8000) {
                diff += 0x10000;
            }
            out->unknown_18 = func_0014C690((float)diff * t + (float)v0);
        }
    }

    if (data->fovKeys) {
        IntKey_0005DC90 *keys = data->fovKeys;
        unsigned int base = keys[0].frame;
        unsigned int i;
        for (i = data->fovCount - 1; i >= 0; i--) {
            if ((float)(keys[i].frame - base) <= time) {
                break;
            }
        }
        if (i == data->fovCount - 1) {
            out->unknown_1c = keys[i].value;
        } else {
            float t = time - (float)(keys[i].frame - base);
            int v0 = keys[i].value;
            int diff = keys[i + 1].value - v0;
            if (diff > 0x8000) {
                diff -= 0x10000;
            } else if (diff < -0x8000) {
                diff += 0x10000;
            }
            out->unknown_1c = func_0014C690((float)diff * t + (float)v0);
        }
    }
}
