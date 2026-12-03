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

struct Entry_002104A0 {
    int unknown_00;
    float speed0;
    float speed1;
    int first;
    int second;
};

// The player (object 0x2c).
struct Object_000A1C50 {
    char unknown_000[0x130];
    float lean;
    char unknown_134[0x86c];
    int pose_9a0;
    int unknown_9a4;
    int pose_9a8;
    int pose_9ac;
    char unknown_9b0[0x14];
    int animState;
    char unknown_9c8[0x10];
    int finished;
    char unknown_9dc[8];
    int currentMotion;
    float ratio;
    char unknown_9ec[0x468];
    int motionFlag;
    char unknown_e58[0x14];
    int animId;
    char unknown_e70[0x10];
    float animTime;
    char unknown_e84[0x9c];
    Model_0009E5A0 *model;

    Entry_002104A0 *func_000A0120(int index);
    Motion_0005F060 *func_000A0150(int index, int plain);
    Motion_0005F060 *func_000A01F0(int index, int variant);
    int func_000A0240(int index);
    int func_000A0260(int index);
    void func_0009E5A0();
};

// Advances the player's 2-state lean-blended animation machine (0x9c4) for entry animId (func_000A0120):
// state 0 blends the primary motion into the lean-adjusted secondary motion by progress ratio, then switches
// to state 1 (or marks finished if second < 0); state 1 plays the lean-blended secondary motion.
void Object_000A1C50::func_0009E5A0()
{
    int first = func_000A0120(animId)->first;
    int second = func_000A0120(animId)->second;
    switch (animState) {
    case 0:
        func_0005E7B0(model->target, pose_9a8, 0, (int)func_000A0150(first, 0), *(int *)&animTime);
        if (lean > 0.0f) {
            func_0005EC20(model->target, pose_9ac, 0, (int)func_000A01F0(second, 0), 0, func_000A01F0(second, 1), 0.0f,
                lean);
        } else if (lean < 0.0f) {
            func_0005EC20(model->target, pose_9ac, 0, (int)func_000A01F0(second, 0), 0, func_000A01F0(second, 2), 0.0f,
                -lean);
        } else {
            func_0005E7B0(model->target, pose_9ac, 0, (int)func_000A01F0(second, 0), 0);
        }
        ratio = animTime / (float)func_000A0150(first, 0)->frames;
        func_0005EC20(model->target, pose_9a0, 0, pose_9a8, 0, (Motion_0005F060 *)pose_9ac, 0.0f, ratio);
        if (func_0005E030(func_000A0150(first, 0), &animTime, func_000A0120(animId)->speed0, 1)) {
            if (second >= 0) {
                animState = 1;
                animTime = 0.0f;
            } else {
                finished = 1;
            }
        }
        currentMotion = first;
        motionFlag = func_000A0260(first);
        break;
    case 1:
        if (lean > 0.0f) {
            func_0005EC20(model->target, pose_9a0, 0, (int)func_000A01F0(second, 0), *(int *)&animTime,
                func_000A01F0(second, 1), animTime, lean);
        } else if (lean < 0.0f) {
            func_0005EC20(model->target, pose_9a0, 0, (int)func_000A01F0(second, 0), *(int *)&animTime,
                func_000A01F0(second, 2), animTime, -lean);
        } else {
            func_0005E7B0(model->target, pose_9a0, 0, (int)func_000A01F0(second, 0), *(int *)&animTime);
        }
        if (!func_000A0240(second)) {
            func_0005E030(func_000A0150(second, 0), &animTime, func_000A0120(animId)->speed1, 0);
        } else {
            finished = func_0005E030(func_000A0150(second, 0), &animTime, func_000A0120(animId)->speed1, 1);
        }
        currentMotion = second;
        motionFlag = func_000A0260(second);
        break;
    }
}
