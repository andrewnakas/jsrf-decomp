struct Motion_0005F060 {
    short unknown_00;
    short frames;
};

int func_0005E030(Motion_0005F060 *motion, float *time, float speed, int loop);
int func_0005E7B0(void *target, int first, int second, int third, int fourth);
void func_0005EC20(void *target, int first, int second, int third, int fourth, Motion_0005F060 *blend, float blendTime,
    float weight);

struct __declspec(align(16)) Vector4_0009DC60 {
    float x;
    float y;
    float z;
    float w;
};

struct Curve_0009DC60 {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void __stdcall slot8(Vector4_0009DC60 *out, float t);
};

struct Model_0009DC60 {
    char unknown_00[8];
    void *target;
};

struct Entry_002104A0 {
    int unknown_00;
    float speed0;
    float speed1;
    int first;
    int second;
    int unknown_14;
    int unknown_18;
    unsigned int blendMode;
    float blendStep;
};

// The player (object 0x2c).
struct Object_000A1C50 {
    char unknown_000[0x80];
    Curve_0009DC60 *curve;
    char unknown_084[0x91c];
    int pose_9a0;
    char unknown_9a4[0x20];
    int animState;
    float savedTime;
    float blendTime;
    char unknown_9d0[8];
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
    Model_0009DC60 *model;

    Entry_002104A0 *func_000A0120(int index);
    Motion_0005F060 *func_000A0150(int index, int plain);
    int func_000A0240(int index);
    int func_000A0260(int index);
    void func_0009DC60();
};

// Advances the player's 3-state primary/blend/secondary animation machine (0x9c4) for entry animId (func_000A0120):
// state 0 plays the primary motion and transitions to blend (1) when complete; state 1 blends primary into secondary
// via func_0005EC20 (evaluating curve slot 8 when blendMode == 2); state 2 plays the secondary motion.
void Object_000A1C50::func_0009DC60()
{
    int first = func_000A0120(animId)->first;
    int second = func_000A0120(animId)->second;
    switch (animState) {
    case 0:
        func_0005E7B0(model->target, pose_9a0, 0, (int)func_000A0150(first, 0), *(int *)&animTime);
        ratio = animTime / (float)func_000A0150(first, 0)->frames;
        if (!func_000A0240(first)) {
            func_0005E030(func_000A0150(first, 0), &animTime, func_000A0120(animId)->speed0, 0);
        } else if (func_0005E030(func_000A0150(first, 0), &animTime, func_000A0120(animId)->speed0, 1)) {
            if (second >= 0) {
                savedTime = animTime;
                blendTime = func_000A0120(animId)->blendStep;
                animState = 1;
                animTime = 0.0f;
            } else {
                finished = 1;
            }
        }
        currentMotion = first;
        motionFlag = func_000A0260(first);
        break;
    case 1: {
        float weight;
        switch (func_000A0120(animId)->blendMode) {
        case 0:
        case 1:
            weight = blendTime;
            break;
        case 2: {
            Vector4_0009DC60 out;
            curve->slot8(&out, blendTime);
            weight = out.y;
            break;
        }
        }
        func_0005EC20(model->target, pose_9a0, 0, (int)func_000A0150(first, 0), *(int *)&savedTime,
            func_000A0150(second, 0), 0.0f, weight);
        motionFlag = func_000A0260(first);
        blendTime += func_000A0120(animId)->blendStep;
        if (blendTime >= 1.0f) {
            animState = 2;
            blendTime = 1.0f;
        }
        currentMotion = second;
        motionFlag = func_000A0260(second);
        break;
    }
    case 2:
        func_0005E7B0(model->target, pose_9a0, 0, (int)func_000A0150(second, 0), *(int *)&animTime);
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
