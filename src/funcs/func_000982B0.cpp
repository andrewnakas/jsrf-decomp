/* const: 0x10000 */
/* const: 0x80000 */
/* const: 0x100000 */
/* const: 0x200000 */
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

struct Entry_00015090;

struct Object_00015130 {
    void func_00015010(Entry_00015090 *entry, const Vector3 *position, int kind, int flag);
};

extern Object_00015130 data_001EB994;

struct Params_000982B0 {
    char unknown_00[0xac];
    int turnLimit;
    float brakeDecel;
};

int func_0004A7F0(int first, int second);

struct Object_000A1C50 {
    char unknown_000[0x11c];
    int motion_11c;
    char unknown_120[0x180];
    Params_000982B0 *params_2a0;
    char unknown_2a4[0x17c];
    Entry_00015090 *soundEntry_420;
    char unknown_424[0x640];
    int autoTrick_a64;
    char unknown_a68[0x98];
    int stopTimer_b00;
    int flag_b04;
    char unknown_b08[0x34];
    int lockedOut_b3c;
    unsigned int trickTimer_b40;
    unsigned int minWindow_b44;
    unsigned int maxWindow_b48;
    unsigned int cooldown_b4c;
    unsigned int boostFrames_b50;
    float boostStep_b54;
    unsigned int flags_b58;
    char unknown_b5c[0xe8];
    int forceExit_c44;
    char unknown_c48[0x1c];
    float targetSpeed_c64;
    char unknown_c68[0x3c];
    Vector3 position;
    char unknown_cb0[0x10];
    int yaw_cc0;
    char unknown_cc4[0x10];
    float speed_cd4;
    char unknown_cd8[0x12c];
    int flag_e04;
    char unknown_e08[0x234];
    int hasKey_103c;
    int key_1040;
    char unknown_1044[0x18];
    int count_105c;
    int maxCount_1060;
    char unknown_1064[0x14];
    int count2_1078;
    int maxCount2_107c;
    char unknown_1080[0x18];
    int flag_1098;
    int unknown_109c;
    int streakA_10a0;
    int streakB_10a4;
    char unknown_10a8[0x24];
    int value_10cc;
    char unknown_10d0[0x50];
    int value_1120;
    char unknown_1124[0x20];
    int flag_1144;
    char unknown_1148[0x28];
    int rampTimer_1170;

    int func_0007F520();
    float func_0007F820();
    int func_0007F850();
    int func_0007F880();
    unsigned int func_0007F9B0(unsigned int range);
    int func_0008C790();
    void func_00097DC0();
    void func_0009B190(int index);
    void func_0009BB10();
    void func_0009BB30();
    void func_0009BCA0();
    void func_0009BF70(int index, int flag);
    void func_0009BFE0(int kind);
    int func_0009C690(int mode);
    void func_000992D0(int first, int second, int third, float value);
    int func_000A0400();
    int func_000A0490();
    void func_000A1E20();
    void func_000A2330();
    void func_000A24D0();
    int func_000982B0();
};

// Main grind-state step: handles bail/exit checks, jump/wall-transfer transitions, reverse-stick braking,
// timed grind-trick chains (0x80000 / 0x100000), speed update, stop timeout, and grind sound update.
int Object_000A1C50::func_000982B0()
{
    if (forceExit_c44) {
        flag_b04 = 1;
        func_0009B190(5);
        return 1;
    }
    if (hasKey_103c) {
        Entry_0003E720 *entry = data_002314B0.func_0003E720(key_1040);
        if (entry && entry->value_c8 <= 0.0f) {
            flag_b04 = 1;
            func_0009B190(5);
            return 1;
        }
    }

    if (maxCount_1060 < ++count_105c) {
        maxCount_1060 = count_105c;
    }
    if (flag_e04) {
        if (maxCount2_107c < ++count2_1078) {
            maxCount2_107c = count2_1078;
        }
    }

    if (rampTimer_1170 > 0) {
        if (rampTimer_1170 > 0x12) {
            speed_cd4 += 0.011022927f;
        } else {
            speed_cd4 -= 0.025720164f;
        }
        if (speed_cd4 < targetSpeed_c64) {
            rampTimer_1170 = 0;
        }
        return 1;
    }

    if (func_0007F880() & 0x10000) {
        if (flag_e04) {
            func_0009B190(3);
            return 1;
        }
        func_0009B190(2);
        return 1;
    }

    if ((func_0007F880() & 0x200000) && (flags_b58 & 2) && speed_cd4 > 0.0f && func_0008C790()) {
        func_000992D0(1, 0, 0, 0.0f);
        return 1;
    }

    int diff = func_0004A7F0(func_0007F850(), yaw_cc0);
    if (diff < 0) {
        diff = -diff;
    }
    if (diff > params_2a0->turnLimit && func_0007F820() > 0.5f && speed_cd4 > 0.92592591f && !func_0007F520()) {
        speed_cd4 -= params_2a0->brakeDecel;
        flag_1144 = 1;
        flag_1098 = 1;
        if (boostFrames_b50 > 0) {
            boostFrames_b50 = 0;
        }
    }

    if (boostFrames_b50 > 0) {
        speed_cd4 += boostStep_b54;
        boostFrames_b50--;
    }

    if (++trickTimer_b40 > cooldown_b4c) {
        if (lockedOut_b3c) {
            lockedOut_b3c = 0;
        }
    }

    int trickA = 0;
    int trickB = 0;
    if (autoTrick_a64 && trickTimer_b40 > minWindow_b44) {
        if (func_0007F9B0(10) < 5) {
            trickA = 1;
        } else {
            trickB = 1;
        }
    }

    if ((func_0007F880() & 0x80000) || trickB) {
        int landed = 0;
        if (!lockedOut_b3c) {
            if ((trickTimer_b40 >= minWindow_b44 && trickTimer_b40 <= maxWindow_b48) ||
                trickTimer_b40 > cooldown_b4c) {
                landed = 1;
            } else {
                lockedOut_b3c = 1;
            }
        }
        if (landed) {
            int m = func_000A0400();
            motion_11c = m;
            func_0009BF70(m, 2);
            func_0009BFE0(3);
            boostFrames_b50 += 0x1e;
            minWindow_b44 = 0x1a;
            maxWindow_b48 = 0x30;
            func_000A2330();
            func_000A1E20();
            streakB_10a4++;
            streakA_10a0 = 0;
            trickTimer_b40 = 0;
            func_0009BCA0();
        } else {
            func_000A24D0();
            func_0009BB10();
            func_0009BB30();
            streakA_10a0 = 0;
            streakB_10a4 = 0;
            value_10cc = 0;
            trickTimer_b40 = 0;
        }
    } else if ((func_0007F880() & 0x100000) || trickA) {
        int landed = 0;
        if (!lockedOut_b3c) {
            if ((trickTimer_b40 >= minWindow_b44 && trickTimer_b40 <= maxWindow_b48) ||
                trickTimer_b40 > cooldown_b4c) {
                landed = 1;
            } else {
                lockedOut_b3c = 1;
            }
        }
        if (landed) {
            int m = func_000A0490();
            motion_11c = m;
            func_0009BF70(m, 2);
            func_0009BFE0(2);
            boostFrames_b50 += 0x1e;
            minWindow_b44 = 0x14;
            maxWindow_b48 = 0x29;
            func_000A2330();
            func_000A1E20();
            streakA_10a0++;
            streakB_10a4 = 0;
            trickTimer_b40 = 0;
            func_0009BCA0();
        } else {
            func_000A24D0();
            func_0009BB10();
            func_0009BB30();
            streakA_10a0 = 0;
            streakB_10a4 = 0;
            value_10cc = 0;
            trickTimer_b40 = 0;
        }
    }

    func_0009C690(1);
    func_00097DC0();
    if (speed_cd4 < 1.3888888f) {
        func_0009BB10();
    }

    if (speed_cd4 == 0.0f) {
        if (--stopTimer_b00 < 0) {
            value_1120 = 0;
            flag_b04 = 1;
            func_0009B190(9);
        }
    } else {
        stopTimer_b00 = 0xc;
    }

    data_001EB994.func_00015010(soundEntry_420, &position, 1, *(int *)&speed_cd4);
    return 1;
}
