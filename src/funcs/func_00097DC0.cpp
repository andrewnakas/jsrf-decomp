struct Object_0007F570 {
    int func_0007F570();
};

struct Stats_00097DC0 {
    char unknown_00[0x80];
    float maxReverse;
    float maxForward;
    int deadzone;
    float decel;
    float lowSpeed;
    float lowDecel;
    int limitForward;
    float accelForward;
    int limitReverse;
    float brakeReverse;
};

struct ParamEntry_00097DC0 {
    char unknown_00[0x98];
};

struct Params_00097DC0 {
    char unknown_00[0xac];
    float speed_ac;
};

// The player (object 0x2c).
struct Object_000A1C50 {
    char unknown_000[0x2a0];
    Stats_00097DC0 *stats;
    char unknown_2a4[0x7b4];
    int flag_a58;
    char unknown_a5c[8];
    int flag_a64;
    char unknown_a68[0x228];
    char *params;
    char unknown_c94[0x40];
    float speed;
    char unknown_cd8[0x188];
    unsigned int timer_e60;
    char unknown_e64[0x2bc];
    int input;
    char unknown_1124[0x44];
    int paramIndex;

    void func_00097DC0();
};

// Updates forward/reverse speed at 0xcd4 from boost timer (0xe60) or slope/stick input (0x1120) against stats at 0x2a0,
// stops at zero crossings, clamps to [-maxSpeed, maxSpeed] (and 25/18 when flag_a58 is set), and toggles flag_a64
// hysteresis when parent is in state 4 (func_0007F570).
void Object_000A1C50::func_00097DC0()
{
    float accel;
    float maxSpeed;
    if (timer_e60 > 0) {
        accel = stats->accelForward * 6.0f;
        maxSpeed = *(float *)(params + paramIndex * 0x98 + 0xac);
    } else if (input < -stats->deadzone) {
        if (input < -stats->limitForward) {
            accel = stats->accelForward;
        } else {
            int absInput = input < 0 ? -input : input;
            accel = (float)(absInput - stats->deadzone) * stats->accelForward / (float)(stats->limitForward - stats->deadzone);
        }
        maxSpeed = stats->maxForward;
    } else if (input > stats->deadzone) {
        if (input > stats->limitReverse) {
            accel = -stats->decel - stats->brakeReverse;
        } else {
            int absInput = input < 0 ? -input : input;
            accel = -stats->decel - (float)(absInput - stats->deadzone) * stats->brakeReverse / (float)(stats->limitReverse - stats->deadzone);
        }
        if (speed < stats->lowSpeed) {
            accel = -stats->decel - stats->lowDecel;
        }
        maxSpeed = stats->maxReverse;
    } else {
        if (speed < 0.0f) {
            if (-stats->lowSpeed < speed) {
                accel = stats->lowDecel;
            } else {
                accel = stats->decel;
            }
        } else if (speed > 0.0f) {
            if (speed < stats->lowSpeed) {
                accel = -stats->lowDecel;
            } else {
                accel = -stats->decel;
            }
        } else {
            accel = 0.0f;
        }
        maxSpeed = stats->maxReverse;
    }

    float prev = speed;
    float next = speed + accel;
    speed = next;
    if ((prev > 0.0f && next <= 0.0f) || (prev < 0.0f && next >= 0.0f)) {
        speed = 0.0f;
    } else if (next > maxSpeed) {
        speed = maxSpeed;
    } else if (next < -maxSpeed) {
        speed = -maxSpeed;
    }
    if (flag_a58 && speed > 25.0f / 18.0f) {
        speed = 25.0f / 18.0f;
    }
    if (((Object_0007F570 *)this)->func_0007F570()) {
        if (speed < 25.0f / 21.6f) {
            flag_a64 = 1;
        }
        if (speed > 50.0f / 27.0f) {
            flag_a64 = 0;
        }
    }
}
