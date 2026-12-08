extern float data_002152C0;

struct Surface_000A0B30 {
    char unknown_000[0x108];
    float accelScale;
};

struct Entry_000A0B30 {
    char unknown_00[0xc];
    float boostSpeed;
    float normalSpeed;
    float accel;
    float maxSpeed;
    char unknown_1c[4];
    int upMax;
    float upPenalty;
    int upMin;
    int downMax;
    float downBonus;
    int downMin;
    char unknown_38[0x60];
};

struct Params_000A0B30 {
    char unknown_00[0x54];
    float value_54;
    char unknown_58[0x48];
    Entry_000A0B30 entries[1];
};

struct Object_000A1C50 {
    char unknown_000[0x2a0];
    Surface_000A0B30 *surface;
    char unknown_2a4[0x73c];
    float value_9e0;
    char unknown_9e4[0xb0];
    int unknown_a94;
    char unknown_a98[0x1f8];
    Params_000A0B30 *params;
    char unknown_c94[0x40];
    float speed;
    char unknown_cd8[0x188];
    unsigned int boostTimer;
    char unknown_e64[0x2bc];
    int slope;
    unsigned int unknown_1124;
    char unknown_1128[0x40];
    int level;

    float func_0007F820();
    unsigned int func_0007FCC0();
    void func_000A0B30();
};

// Updates player forward speed (+0xcd4) and acceleration ratio (+0x9e0) from stick input, boost state,
// slope penalties/bonuses, surface modifiers, dead-zone snap, and speed clamping.
void Object_000A1C50::func_000A0B30()
{
    float stick = func_0007F820();
    float target;
    if (func_0007FCC0()) {
        target = params->value_54;
    } else if (boostTimer > 0) {
        stick = 1.0f;
        target = params->entries[level].boostSpeed;
    } else {
        target = params->entries[level].normalSpeed;
    }

    int s = slope;
    unsigned int boost = boostTimer;
    float cap;
    if (boost > 0) {
        target = params->entries[level].boostSpeed;
        cap = target;
    } else {
        if (s > params->entries[level].upMin) {
            if (s > params->entries[level].upMax) {
                target = -params->entries[level].upPenalty;
            } else {
                target = target * stick - (float)(s - params->entries[level].upMin) * params->entries[level].upPenalty / (float)(params->entries[level].upMax - params->entries[level].upMin);
            }
        } else if (s < -params->entries[level].downMin) {
            int absSlope = s < 0 ? -s : s;
            if (absSlope > params->entries[level].downMax) {
                target = target * stick + params->entries[level].downBonus;
            } else {
                target = target * stick + (float)(absSlope - params->entries[level].downMin) * params->entries[level].downBonus / (float)(params->entries[level].downMax - params->entries[level].downMin);
            }
        } else {
            target *= stick;
        }
        cap = params->entries[level].maxSpeed;
    }

    float accel = (target - speed) / params->entries[level].maxSpeed * params->entries[level].accel;
    if (accel >= 0.0f) {
        value_9e0 = (target - speed) / params->entries[level].normalSpeed + 1.0f;
    } else {
        value_9e0 = 1.0f;
    }

    if (unknown_a94 > 0) {
        accel *= 0.2f;
    } else if (boost > 0) {
        if (accel > 0.0f) {
            accel *= data_002152C0;
        }
    } else if (unknown_1124 > 0) {
        if (accel > 0.0f) {
            accel *= surface->accelScale;
        }
    }

    speed += accel;
    if (target == 0.0f) {
        if ((speed < 0.0f ? -speed : speed) < params->entries[level].accel) {
            speed = 0.0f;
        }
    }
    if (!boost) {
        if (speed > cap) {
            speed = cap;
        }
        if (speed < -cap) {
            speed = -cap;
        }
    }
}
