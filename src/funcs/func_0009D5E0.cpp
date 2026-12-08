struct Motion_0005F060 {
    short unknown_00;
    short frames;
};

int func_0005E030(Motion_0005F060 *motion, float *time, float speed, int loop);
int func_0005E7B0(void *target, int first, int second, int third, int fourth);
void func_0005EC20(void *target, int first, int second, int third, int fourth, Motion_0005F060 *blend, float blendTime,
    float weight);

struct Model_0009E5A0 {
    char unknown_00[8];
    void *target;
};

// The player (object 0x2c).
struct Object_000A1C50 {
    char unknown_000[0x9a8];
    int pose_9a8;
    int pose_9ac;
    char unknown_9b0[4];
    int pose_9b4;
    char unknown_9b8[0x24];
    float weight_9dc;
    char unknown_9e0[0x90];
    float lean_a70;
    char unknown_a74[0x260];
    float speed;
    char unknown_cd8[0x17c];
    int motionFlag;
    char unknown_e58[0x18];
    int override;
    char unknown_e74[0xc];
    float animTime;
    char unknown_e84[0x9c];
    Model_0009E5A0 *model;

    Motion_0005F060 *func_000A0150(int index, int plain);
    void func_0009D5E0();
};

// Poses the player's three layers (0x9a8, 0x9ac, 0x9b4) at animTime: with the override at 0xe70 only motion 0x49;
// otherwise motions 5 and 7, then motion 2 or 3 by speed (blended between them from 0.463 to 1.157), motion 8 by the
// weight at 0x9dc, and the lean at 0xa70 towards the 0x9a8 or 0x9ac layer.
void Object_000A1C50::func_0009D5E0()
{
    if (override) {
        func_0005E7B0(model->target, pose_9b4, 0, (int)func_000A0150(0x49, 0), *(int *)&animTime);
    } else {
        func_0005E7B0(model->target, pose_9a8, 0, (int)func_000A0150(5, 0), *(int *)&animTime);
        func_0005E7B0(model->target, pose_9ac, 0, (int)func_000A0150(7, 0), *(int *)&animTime);
        int base;
        int blend;
        float weight;
        if (speed < 0.46296296f) {
            base = 2;
            blend = 2;
            weight = 0.0f;
        } else if (speed < 1.1574074f) {
            base = 2;
            blend = 3;
            weight = (speed - 0.46296296f) * 1.44f;
        } else {
            base = 3;
            blend = 3;
            weight = 0.0f;
        }
        func_0005EC20(model->target, pose_9b4, 0, (int)func_000A0150(base, 0), *(int *)&animTime,
            func_000A0150(blend, 0), animTime, weight);
        if (weight_9dc > 0.0f) {
            func_0005EC20(model->target, pose_9b4, 0, pose_9b4, 0, func_000A0150(8, 0), animTime, weight_9dc);
        }
        if (lean_a70 >= 0.0f) {
            func_0005EC20(model->target, pose_9b4, 0, pose_9b4, 0, (Motion_0005F060 *)pose_9a8, 0.0f, lean_a70);
        } else if (lean_a70 < 0.0f) {
            func_0005EC20(model->target, pose_9b4, 0, pose_9b4, 0, (Motion_0005F060 *)pose_9ac, 0.0f, -lean_a70);
        }
    }
    motionFlag = 0;
}
