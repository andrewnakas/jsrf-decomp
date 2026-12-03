struct Motion_0005F060;

int func_0005E7B0(void *target, int first, int second, int third, int fourth);
void func_0005EC20(void *target, int first, int second, int third, int fourth, Motion_0005F060 *blend,
                   float blendFrame, float weight);

struct Part_0009D7E0 {
    char unknown_00[8];
    void *target;
};

struct Object_000A1C50 {
    char unknown_000[0x9a8];
    int motion_9a8;
    int motion_9ac;
    int motion_9b0;
    char unknown_9b4[0x28];
    float blend_9dc;
    char unknown_9e0[4];
    int value_9e4;
    char unknown_9e8[0x88];
    float lean_a70;
    char unknown_a74[0x260];
    float speed_cd4;
    char unknown_cd8[0x17c];
    int value_e54;
    char unknown_e58[0x18];
    int flag_e70;
    char unknown_e74[0xc];
    float time;
    char unknown_e84[0x9c];
    Part_0009D7E0 *part;

    Motion_0005F060 *func_000A0150(int index, int plain);
    void func_0009D260();
};

// Poses the player's skating motion across speed tiers (+0xcd4), blending left/right lean motions (4..7 into
// +0x9a8/+0x9ac), base stride motions (0..3 into +0x9b0), optional overlay motion 8 (+0x9dc), and lean (+0xa70).
void Object_000A1C50::func_0009D260()
{
    if (flag_e70) {
        func_0005E7B0(part->target, motion_9b0, 0, (int)func_000A0150(0x49, 0), *(int *)&time);
        value_e54 = 0;
        value_9e4 = 0x49;
        return;
    }

    if (speed_cd4 < 0.46296296f) {
        func_0005E7B0(part->target, motion_9a8, 0, (int)func_000A0150(4, 0), *(int *)&time);
        func_0005E7B0(part->target, motion_9ac, 0, (int)func_000A0150(6, 0), *(int *)&time);
    } else if (speed_cd4 < 0.9259259f) {
        float w = (speed_cd4 - 0.46296296f) * 2.16f;
        func_0005EC20(part->target, motion_9a8, 0, (int)func_000A0150(4, 0), *(int *)&time, func_000A0150(5, 0),
                      time, w);
        func_0005EC20(part->target, motion_9ac, 0, (int)func_000A0150(6, 0), *(int *)&time, func_000A0150(7, 0),
                      time, w);
    } else {
        func_0005E7B0(part->target, motion_9a8, 0, (int)func_000A0150(5, 0), *(int *)&time);
        func_0005E7B0(part->target, motion_9ac, 0, (int)func_000A0150(7, 0), *(int *)&time);
    }

    int m0;
    int m1;
    float weight;
    value_9e4 = 3;
    if (speed_cd4 < 0.23148148f) {
        m0 = 0;
        m1 = 0;
        weight = 0.0f;
        value_9e4 = 0;
    } else if (speed_cd4 < 0.46296296f) {
        m0 = 0;
        m1 = 1;
        weight = (speed_cd4 - 0.23148148f) * 4.32f;
        value_9e4 = 0;
    } else if (speed_cd4 < 0.9259259f) {
        m0 = 1;
        m1 = 2;
        weight = (speed_cd4 - 0.46296296f) * 2.16f;
    } else if (speed_cd4 < 1.1574074f) {
        m0 = 2;
        m1 = 3;
        weight = (speed_cd4 - 0.9259259f) * 4.32f;
    } else {
        m0 = 3;
        m1 = 3;
        weight = 0.0f;
    }

    func_0005EC20(part->target, motion_9b0, 0, (int)func_000A0150(m0, 0), *(int *)&time, func_000A0150(m1, 0), time,
                  weight);

    if (blend_9dc > 0.0f) {
        func_0005EC20(part->target, motion_9b0, 0, motion_9b0, 0, func_000A0150(8, 0), time, blend_9dc);
        value_9e4 = 8;
    }

    if (lean_a70 >= 0.0f) {
        func_0005EC20(part->target, motion_9b0, 0, motion_9b0, 0, (Motion_0005F060 *)motion_9a8, 0.0f, lean_a70);
    } else if (lean_a70 < 0.0f) {
        func_0005EC20(part->target, motion_9b0, 0, motion_9b0, 0, (Motion_0005F060 *)motion_9ac, 0.0f, -lean_a70);
    }

    value_e54 = 0;
}
