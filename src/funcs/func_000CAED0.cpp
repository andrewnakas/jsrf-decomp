struct Vector3 {
    float x;
    float y;
    float z;
};

struct Motion_0005F060;

int func_0005E030(Motion_0005F060 *motion, float *time, float speed, int loop);
int func_0005E7B0(void *target, int first, int second, int third, int fourth);
float func_0014C7F0(float);
float __fastcall func_0014CBA0(const Vector3 *a, const Vector3 *b);

// The model at 0x184: its target at 8.
struct Model_000CAD70 {
    char unknown_00[8];
    void *target;
};

// The motion set at 0x18c: an overlay at 0x24 and a movement motion at 0x9c.
struct Motions_000CAD70 {
    char unknown_00[0x24];
    Motion_0005F060 *overlay;
    char unknown_28[0x10];
    int value_38;
    Motion_0005F060 *base;
    char unknown_40[4];
    Motion_0005F060 *override;
    char unknown_48[0x54];
    Motion_0005F060 *moving;
};

// The child of Node whose table is at 0x1CE1C8 (destructor func_000C7240).
struct Object_000C7910 {
    virtual void func_000CAED0();

    char unknown_04[0x44];
    Vector3 point_48;
    char unknown_54[0x3c];
    unsigned int flags;
    char unknown_94[0x48];
    Vector3 point_dc;
    char unknown_e8[0x9c];
    Model_000CAD70 *model;
    char unknown_188[4];
    Motions_000CAD70 *motions;
    Motion_0005F060 *motion;
    int value_194;
    Motion_0005F060 *overlay;
    int value_19c;
    char unknown_1a0[4];
    int value_1a4;
    float time;
    float value_1ac;
    float overlayTime;
    float blend;
    float fade;
    int moved;
    char unknown_1c0[4];
    int count;
    char unknown_1c8[4];
    float movingTime;
    float movingBlend;

    void stepMoving(float rate) { func_0005E030(motion, &movingTime, rate, 0); }
};

// Updates the movement animation blend from the ground-plane displacement.
void Object_000C7910::func_000CAED0()
{
    Motion_0005F060 *next;
    if ((flags & 0x8000000) && (next = motions->overlay) != 0) {
        overlay = next;
        func_0005E030(next, &overlayTime, 0.5f, 0);
    } else {
        overlay = 0;
    }
    if (count == 0) {
        func_0005E7B0(model->target, value_1a4, 0, value_19c, 0);
        motion = motions->moving;
        func_0005E030(motion, &movingTime, 0.5f, 0);
        fade = 0.8f;
        blend = 0.8f;
        value_1ac = 0;
        movingBlend = 0;
        time = movingTime;
        value_194 = value_1a4;
        count++;
        return;
    }
    float distance = func_0014CBA0(&point_48, &point_dc);
    if (distance == 0.0f) {
        moved = 0;
        return;
    }
    if (fade > 0.0f) {
        fade -= 0.2f;
        if (fade < 0.0f) fade = 0.0f;
        blend = fade;
        movingBlend = 0.0f;
        stepMoving(0.35f);
    } else {
        motion = motions->moving;
        value_194 = motions->value_38;
        value_1ac = time = movingTime;
        distance *= 1.44f;
        if (distance > 1.0f) distance = 1.0f;
        float gap = distance - movingBlend;
        if (func_0014C7F0(gap) < 0.1f) movingBlend = distance;
        else if (gap > 0.0f) movingBlend += 0.1f;
        else movingBlend -= 0.1f;
        stepMoving(((blend = movingBlend) * 0.3f + 0.7f) * 0.5f);
    }
}
