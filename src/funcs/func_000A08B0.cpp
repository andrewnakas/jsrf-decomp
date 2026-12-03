/* const: 0x10000 */
struct Vector3 {
    float x;
    float y;
    float z;
};

struct Entry_0003E720 {
    char unknown_00[0xc8];
    float value_c8;
};

struct Object_0003E750 {
    Entry_0003E720 *func_0003E720(int key);
};

extern Object_0003E750 data_002314B0;

int func_0014C7D0(float x, float z);
void func_001BAA00();
void __fastcall func_001BAA50();
void __fastcall func_001BAC00(Vector3 *out, const Vector3 *in);
void __fastcall func_001BB2E0(int angle);
void __fastcall func_001BB380(int angle);
void func_001BB5E0();

struct Stats_000A08B0 {
    char unknown_000[0x104];
    unsigned int duration;
};

// The player (object 0x2c).
struct Object_000A1C50 {
    char unknown_000[0x118];
    int value_118;
    int value_11c;
    char unknown_120[0x7c];
    int turnStep;
    char unknown_1a0[0x100];
    Stats_000A08B0 *stats;
    char unknown_2a4[0x1cc];
    int flag_470;
    int value_474;
    char unknown_478[0x5fc];
    unsigned int timer_a74;
    unsigned char flags_a78;
    char unknown_a79[0xf];
    int flag_a88;
    char unknown_a8c[0x1b8];
    int dead;
    char unknown_c48[0x5c];
    Vector3 position;
    char unknown_cb0[0xc];
    int angleX;
    int angleY;
    int angleZ;
    char unknown_cc8[0x198];
    unsigned int timer_e60;
    char unknown_e64[0xb0];
    int flag_f14;
    char unknown_f18[0xbc];
    int hasTarget;
    int unknown_fd8;
    Vector3 target;
    char unknown_fe8[0x54];
    int hasEffect;
    int effectKey;
    char unknown_1044[0xe0];
    unsigned int timer_1124;

    float func_0007F820();
    int func_0007F880();
    int func_000836A0();
    void func_000992D0(int first, int second, int third, float value);
    void func_0009B190(int index);
    void func_0009C550(int value);
    int func_0009C690(int mode);
    int func_000A0320();
    int func_000A08B0(int argument);
};

// State handler: advances angleY by turnStep, checks death/effect transitions (func_0009C550), jump/trick triggers
// (func_0009B190, func_000992D0), target alignment via matrix transform when func_0009C690(1) succeeds, and ticks
// timers at 0xe60, 0x1124 and 0xa74.
int Object_000A1C50::func_000A08B0(int argument)
{
    angleY += turnStep;
    if (dead && !flag_f14) {
        func_0009C550(0x16);
        return 1;
    }
    if (hasEffect) {
        Entry_0003E720 *entry = data_002314B0.func_0003E720(effectKey);
        if (entry && entry->value_c8 <= 0.0f && !flag_f14) {
            func_0009C550(0x15);
            return 1;
        }
    }
    if (func_0007F880() & 0x10000) {
        func_0009B190(0);
        return 0;
    }
    if (func_000836A0()) {
        func_000992D0(1, 0, 0, 0.0f);
        return 0;
    }
    if (func_000A0320() || (flags_a78 & 0x10)) {
        func_0009C690(0);
    } else if (func_0009C690(1)) {
        if (hasTarget) {
            Vector3 delta;
            Vector3 local;
            delta.x = target.x - position.x;
            delta.y = target.y - position.y;
            delta.z = target.z - position.z;
            func_001BAA00();
            func_001BB2E0(angleX);
            func_001BB380(angleZ);
            func_001BB5E0();
            func_001BAC00(&local, &delta);
            func_001BAA50();
            angleY = func_0014C7D0(local.x, local.z);
        }
    } else if (flag_a88 && !timer_a74) {
        timer_1124 = stats->duration;
        timer_a74 = stats->duration;
    }
    if (timer_e60 > 0) {
        value_11c = 7;
        if (flags_a78 & 0x10) {
            timer_e60 = 0;
        }
        value_118 = 0;
    } else if (timer_1124 > 0) {
        if (func_0007F820() == 1.0f && !(flags_a78 & 0x10)) {
            timer_1124--;
        } else {
            timer_1124 = 0;
        }
    }
    if (timer_a74 > 0) {
        timer_a74--;
    }
    if (flag_470 && !value_118) {
        value_11c = value_474;
    }
    return 0;
}
