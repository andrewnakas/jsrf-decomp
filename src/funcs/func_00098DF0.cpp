/* sym: ??0Object_00097350@@QAE@PAUNode@@HIHH@Z = 0x00097190 */
/* const: 0x100000 */
/* const: 0x80000 */
struct Node {
    virtual ~Node();

    char unknown_04[0x3c];
};

struct Object_00097350 : Node {
    Object_00097350(Node *owner, int id, unsigned int flags, int first, int second);

    char unknown_40[0x10];
};

struct Object_0007F570 {
    int func_0007F570();
};

struct Script_00098DF0 {
    int *items;
    unsigned int count;
};

struct Stats_00098DF0 {
    char unknown_00[0x80];
    float maxFall;
};

int func_0004A7F0(int first, int second);

struct Object_000A1C50 : Node {
    char unknown_040[0xdc];
    int motion_11c;
    char unknown_120[0x8b8];
    int flag_9d8;
    char unknown_9dc[0x8c];
    Script_00098DF0 *script_a68;
    unsigned int scriptIdx_a6c;
    char unknown_a70[0x28];
    float peakY_a98;
    char unknown_a9c[8];
    unsigned int fallStage_aa4;
    float fallStartY_aa8;
    int unknown_aac;
    int curMotion_ab0;
    char unknown_ab4[8];
    float gravity_abc;
    char unknown_ac0[0x1c];
    int canTrick_adc;
    unsigned int timer_ae0;
    unsigned int min_ae4;
    unsigned int max_ae8;
    char unknown_aec[0xd4];
    float thresh_bc0;
    char unknown_bc4[0x10];
    float blend_bd4;
    char unknown_bd8[0xb8];
    Stats_00098DF0 *stats_c90;
    char unknown_c94[0x14];
    float posY_ca8;
    char unknown_cac[0x14];
    int yaw_cc0;
    char unknown_cc4[0x18];
    float velY_cdc;
    char unknown_ce0[0x18c];
    int prevMotion_e6c;
    char unknown_e70[0x54];
    int flag_ec4;
    char unknown_ec8[0x1f0];
    int countA_10b8;
    int unknown_10bc;
    int countB_10c0;
    char unknown_10c4[0xc];
    int countTotal_10d0;
    char unknown_10d4[0x8c];
    int baseYaw_1160;
    int targetYaw_1164;

    int func_0007F880();
    void func_0009C0C0(int index);
    void func_0009C130(int kind);
    int func_000A0520();
    int func_000A0550();
    void func_000A1C70();
    void func_000A1F50();
    void func_000A24D0();
    void func_00098DF0();
};

// Airborne trick-chain and fall-stage updater: handles button 0x100000/0x80000 (or scripted) air tricks,
// advances fall stages 0..3 by drop height, applies gravity, blends yaw near the apex, and tracks peak height.
void Object_000A1C50::func_00098DF0()
{
    int ended = 0;
    if (flag_ec4 && flag_9d8) {
        motion_11c = 0x7e;
    }

    int trickA = 0;
    int trickB = 0;
    if (script_a68 && ((Object_0007F570 *)this)->func_0007F570() && timer_ae0 >= min_ae4 &&
        scriptIdx_a6c < script_a68->count) {
        if (script_a68->items[scriptIdx_a6c]) {
            trickB = 1;
        } else {
            trickA = 1;
        }
        scriptIdx_a6c++;
    }

    if ((func_0007F880() & 0x100000) || trickA) {
        if (canTrick_adc) {
            if (timer_ae0 >= min_ae4 && timer_ae0 <= max_ae8) {
                prevMotion_e6c = curMotion_ab0;
                int m = func_000A0520();
                curMotion_ab0 = m;
                motion_11c = m;
                func_0009C0C0(m);
                func_0009C130(2);
                new Object_00097350(this, -1, 0, 0xd, 0xb);
                func_000A1F50();
                timer_ae0 = 0;
                min_ae4 = 0x2d;
                max_ae8 = 0x44;
                curMotion_ab0 = 0x6a;
                countA_10b8++;
                countTotal_10d0++;
            } else {
                func_000A24D0();
                canTrick_adc = 0;
            }
        }
    }

    if ((func_0007F880() & 0x80000) || trickB) {
        if (canTrick_adc) {
            if (timer_ae0 >= min_ae4 && timer_ae0 <= max_ae8) {
                prevMotion_e6c = curMotion_ab0;
                int m = func_000A0550();
                curMotion_ab0 = m;
                motion_11c = m;
                func_0009C0C0(m);
                func_0009C130(3);
                func_000A1F50();
                timer_ae0 = 0;
                min_ae4 = 0x3e;
                max_ae8 = 0x57;
                new Object_00097350(this, -1, 0, 0xd, 0xb);
                curMotion_ab0 = 0x6a;
                countB_10c0++;
                countTotal_10d0++;
            } else {
                func_000A24D0();
                canTrick_adc = 0;
            }
        }
    }

    if (flag_ec4) {
        if (++timer_ae0 > max_ae8) {
            flag_ec4 = 0;
            ended = 1;
        }
    }

    switch (fallStage_aa4) {
    case 0:
        if (flag_9d8 && !flag_ec4) {
            if (!ended) {
                motion_11c = 0x7e;
            }
            fallStage_aa4 = 1;
            fallStartY_aa8 = posY_ca8;
        }
        break;
    case 1:
        if (fallStartY_aa8 - posY_ca8 > 25.0f) {
            motion_11c = 0x7e;
            fallStartY_aa8 = posY_ca8;
            fallStage_aa4 = 2;
        }
        break;
    case 2:
        if (fallStartY_aa8 - posY_ca8 > 200.0f) {
            fallStartY_aa8 = posY_ca8;
            motion_11c = 0x9c;
            fallStage_aa4 = 3;
            func_000A1C70();
        }
        break;
    case 3:
        if (fallStartY_aa8 - posY_ca8 > 125.0f) {
            motion_11c = 0x80;
            fallStage_aa4 = 4;
            fallStartY_aa8 = posY_ca8;
        }
        break;
    }

    velY_cdc -= gravity_abc;
    float minVel = -stats_c90->maxFall;
    if (velY_cdc < minVel) {
        velY_cdc = minVel;
    }

    if ((velY_cdc < 0.0f ? -velY_cdc : velY_cdc) < thresh_bc0) {
        yaw_cc0 = baseYaw_1160 + (int)(func_0004A7F0(baseYaw_1160, targetYaw_1164) * blend_bd4);
        blend_bd4 += 1.0f / 60.0f;
        if (blend_bd4 > 1.0f) {
            blend_bd4 = 1.0f;
        }
    }

    if (-stats_c90->maxFall > velY_cdc) {
        velY_cdc = -stats_c90->maxFall;
    }

    if (posY_ca8 > peakY_a98) {
        peakY_a98 = posY_ca8;
    }
}
