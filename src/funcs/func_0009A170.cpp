/* sym: ??0Object_00097350@@QAE@PAUNode@@HIHH@Z = 0x00097190 */
/* const: 0x100000 */
/* const: 0x80000 */
// A point or direction.
struct Vector3 {
    float x;
    float y;
    float z;
};

int func_0004A7F0(int from, int to);

// Turns the 16-bit angle `current` towards `target` by at most `step` the short way round; returns `target` (masked)
// when it is within `step`.
int func_0004A820(int current, int target, int step)
{
    current &= 0xffff;
    target &= 0xffff;
    if (target > current) {
        if (target - current < 0x8000) {
            if (target - current < step)
                return target;
            return current + step;
        }
        if (current - target + 0x10000 < step)
            return target;
        return current - step;
    }
    if (current - target < 0x8000) {
        if (current - target < step)
            return target;
        return current - step;
    }
    if (target - current + 0x10000 < step)
        return target;
    return current + step;
}

int func_0014C7D0(float x, float z);
void func_001BAA00();
void __fastcall func_001BAA50();
void __fastcall func_001BAC00(Vector3 *out, const Vector3 *in);
void __fastcall func_001BB2E0(int angle);
void __fastcall func_001BB380(int angle);
void func_001BB5E0();

// The scene node base class (0x44 bytes).
struct Node {
    Node(Node *owner, int id, unsigned int flags);
    virtual ~Node();
    virtual void func_00011C90();
    virtual void func_00011C90_1();

    unsigned int flags;
    int id;
    unsigned int mask;
    float depth;
    int sortKey;
    char unknown_18[0xc];
    Node *parent;
    Node *child;
    Node *previous;
    Node *next;
    char unknown_34[0x10];
};

// The class whose table is at 0x1C4418: two words at +0x44.
struct Object_000121E0 : Node {
    int unknown_44[2];
};

// The child of Node whose table is at 0x1CD420 (constructor func_00097190, 0x50 bytes): a mark that follows a
// point of the player it hangs under.
struct Object_00097350 : Node {
    Object_00097350(Node *owner, int id, unsigned int flags, int kind, int point);
    virtual ~Object_00097350();
    virtual void func_00011C90();
    virtual void func_00011C90_2();

    int key;
    int point;
    int kind;
};

// A point found by key in data_00251F78.
struct Entry_0006DB80 {
    Vector3 position;
};

struct Object_0006DB80 {
    Entry_0006DB80 *func_0006DB80(int key);
};

extern Object_0006DB80 data_00251F78;

// The list of trick inputs at +0xa68.
struct List_0009A170 {
    int *items;
    unsigned int count;
};

// One turning entry (0x98 bytes) of the character table, picked by +0x1168.
struct Turn_0009A170 {
    int range;
    int step;
    int limit;
    char unknown_0c[0x8c];
};

// The player's character table at +0xc90.
struct Table_0009A170 {
    char unknown_000[0x7c];
    int value_7c;
    float value_80;
    float value_84;
    float value_88;
    int value_8c;
    char unknown_090[0x94];
    Turn_0009A170 turns[1];
};

// The class func_0007F570's unit names (this object).
struct Object_0007F570 {
    int func_0007F570();
};

// The player (table 0x1CCFF8).
struct Object_000A1C50 : Object_000121E0 {
    char unknown_04c[0xd0];
    int motion_11c;
    char unknown_120[0x344];
    int value_464;
    char unknown_468[0x570];
    int value_9d8;
    char unknown_9dc[0x7c];
    int value_a58;
    char unknown_a5c[0xc];
    List_0009A170 *list_a68;
    unsigned int index_a6c;
    char unknown_a70[0x28];
    float value_a98;
    int value_a9c;
    int state_aa0;
    int phase_aa4;
    float value_aa8;
    int count_aac;
    int trick_ab0;
    char unknown_ab4[0x8];
    float value_abc;
    int value_ac0;
    char unknown_ac4[0xc];
    int value_ad0;
    unsigned int limit_ad4;
    unsigned int frames_ad8;
    int value_adc;
    unsigned int counter_ae0;
    unsigned int start_ae4;
    unsigned int end_ae8;
    char unknown_aec[0x178];
    float value_c64;
    char unknown_c68[0x28];
    Table_0009A170 *table_c90;
    char unknown_c94[0x10];
    Vector3 position_ca4;
    char unknown_cb0[0xc];
    int angle_cbc;
    int angle_cc0;
    int angle_cc4;
    char unknown_cc8[0xc];
    float speed_cd4;
    char unknown_cd8[0x4];
    float value_cdc;
    char unknown_ce0[0x180];
    unsigned int timer_e60;
    int key_e64;
    char unknown_e68[0x4];
    int motion_e6c;
    char unknown_e70[0x54];
    int value_ec4;
    char unknown_ec8[0x1f0];
    int count_10b8;
    char unknown_10bc[0x4];
    int count_10c0;
    char unknown_10c4[0xc];
    int count_10d0;
    char unknown_10d4[0x94];
    int index_1168;
    char unknown_116c[0x4];
    int value_1170;

    float func_0007F820();
    int func_0007F850();
    int func_0007F880();
    unsigned int func_0007FCC0();
    int func_0008A1D0(int heading);
    void func_00099E70();
    void func_0009C0C0(int index);
    void func_0009C130(int kind);
    int func_000A0520();
    int func_000A0550();
    void func_000A1C70();
    void func_000A1F50();
    void func_000A24D0();
    void func_0009A170();
};

// The player's trick and air update: takes the next input of the list at +0xa68, starts a trick (0x100000 or a
// list hit: func_000A0520; 0x80000 or a miss: func_000A0550) inside the window +0xae4..+0xae8 (a mark of kind 0xd
// at point 0xb) or cancels it, counts the window down, runs the hold state +0xaa0 and the jump phases +0xaa4 (the
// trick motion by the last one), clamps the fall speed, then turns towards the target point (+0xe64) or the stick.
void Object_000A1C50::func_0009A170()
{
    int changed = 0;
    if (value_ec4 && value_9d8) {
        motion_11c = 0x7e;
    }
    int miss = 0;
    int hit = 0;
    if (list_a68 && ((Object_0007F570 *)this)->func_0007F570() && counter_ae0 >= start_ae4 && index_a6c < list_a68->count) {
        if (list_a68->items[index_a6c]) {
            hit = 1;
        } else {
            miss = 1;
        }
        index_a6c++;
    }
    if (((func_0007F880() & 0x100000) || miss) && value_adc) {
        if (counter_ae0 >= start_ae4 && counter_ae0 <= end_ae8) {
            motion_e6c = trick_ab0;
            motion_11c = trick_ab0 = func_000A0520();
            func_0009C0C0(trick_ab0);
            func_0009C130(2);
            new Object_00097350(this, -1, 0, 0xd, 0xb);
            func_000A1F50();
            counter_ae0 = 0;
            start_ae4 = 0x2d;
            end_ae8 = 0x44;
            trick_ab0 = 0x6a;
            count_10b8++;
            count_10d0++;
        } else {
            func_000A24D0();
            value_adc = 0;
        }
    }
    if (((func_0007F880() & 0x80000) || hit) && value_adc) {
        if (counter_ae0 >= start_ae4 && counter_ae0 <= end_ae8) {
            motion_e6c = trick_ab0;
            motion_11c = trick_ab0 = func_000A0550();
            func_0009C0C0(trick_ab0);
            func_0009C130(3);
            func_000A1F50();
            counter_ae0 = 0;
            start_ae4 = 0x3e;
            end_ae8 = 0x57;
            new Object_00097350(this, -1, 0, 0xd, 0xb);
            trick_ab0 = 0x6a;
            count_10c0++;
            count_10d0++;
        } else {
            func_000A24D0();
            value_adc = 0;
        }
    }
    if (value_ec4 && ++counter_ae0 > end_ae8) {
        value_ec4 = 0;
        changed = 1;
    }
    if (value_ad0 && value_9d8) {
        value_ad0 = 0;
        motion_11c = 0x7e;
        changed = 1;
    }
    switch (state_aa0) {
    case 0:
        count_aac++;
        frames_ad8++;
        if (!value_a9c && !value_ec4 && count_aac >= table_c90->value_7c) {
            if (value_cdc > 0.0f) {
                value_cdc = 0.0f;
            }
            frames_ad8 = limit_ad4;
        } else {
            func_00099E70();
        }
        if (func_0007FCC0() && count_aac > table_c90->value_8c) {
            if (value_cdc > 0.0f) {
                value_cdc = 0.0f;
            }
            frames_ad8 = limit_ad4;
        }
        if (value_cdc < 0.0f) {
            value_ac0 = 0;
        }
        if (frames_ad8 >= limit_ad4) {
            state_aa0 = 2;
            value_ac0 = 0;
        }
        break;
    case 1:
        state_aa0 = 2;
        value_ac0 = 0;
        break;
    case 2:
        value_cdc -= value_abc;
        value_ac0 = 0;
        break;
    }
    switch (phase_aa4) {
    case 0:
        if (!value_ec4 && !value_ad0 && (value_9d8 || state_aa0 == 2)) {
            switch (trick_ab0) {
            case 0x6d:
                trick_ab0 = 0x6e;
                break;
            case 0x70:
                trick_ab0 = 0x71;
                break;
            case 0x73:
                trick_ab0 = 0x74;
                break;
            case 0x13:
                trick_ab0 = 0x14;
                break;
            case 0x1e:
                trick_ab0 = 0x1f;
                break;
            case 0x26:
                trick_ab0 = 0x27;
                break;
            case 0x2e:
                trick_ab0 = 0x2f;
                break;
            case 0x36:
                trick_ab0 = 0x37;
                break;
            case 0x3e:
                trick_ab0 = 0x3f;
                break;
            case 0x46:
                trick_ab0 = 0x47;
                break;
            case 0x4a:
                trick_ab0 = 0x4b;
                break;
            case 0x4e:
                trick_ab0 = 0x4f;
                break;
            case 0x6a:
                trick_ab0 = 0x6b;
                break;
            default:
                trick_ab0 = 0x6b;
                break;
            }
            if (!changed) {
                motion_11c = trick_ab0;
            }
            phase_aa4 = 1;
            value_aa8 = position_ca4.y;
        }
        break;
    case 1:
        if (value_aa8 - position_ca4.y > 25.0f) {
            motion_11c = 0x7e;
            value_aa8 = position_ca4.y;
            phase_aa4 = 2;
        }
        break;
    case 2:
        if (value_aa8 - position_ca4.y > 200.0f) {
            motion_11c = 0x9c;
            value_aa8 = position_ca4.y;
            phase_aa4 = 3;
            func_000A1C70();
        }
        break;
    case 3:
        if (value_aa8 - position_ca4.y > 125.0f) {
            motion_11c = 0x80;
            phase_aa4 = 4;
            value_aa8 = position_ca4.y;
        }
        break;
    }
    if (-table_c90->value_80 > value_cdc) {
        value_cdc = -table_c90->value_80;
    }
    if (position_ca4.y > value_a98) {
        value_a98 = position_ca4.y;
    }
    if (value_1170 > 0) {
        if (value_1170 > 0x12) {
            speed_cd4 += 0.011022927f;
        } else {
            speed_cd4 -= 0.025720164f;
        }
        if (speed_cd4 < value_c64) {
            value_1170 = 0;
        }
        return;
    }
    {
        Entry_0006DB80 *point = data_00251F78.func_0006DB80(key_e64);
        if (timer_e60 > 0 && point) {
            Vector3 offset;
            offset.x = point->position.x - position_ca4.x;
            offset.y = point->position.y - position_ca4.y;
            offset.z = point->position.z - position_ca4.z;
            func_001BAA00();
            func_001BB2E0(angle_cbc);
            func_001BB380(angle_cc4);
            func_001BB5E0();
            Vector3 local;
            func_001BAC00(&local, &offset);
            func_001BAA50();
            int heading = func_0014C7D0(local.x, local.z);
            angle_cc0 = func_0004A820(angle_cc0, heading, table_c90->turns[index_1168].step);
        } else if (func_0007F820() > 0.5f) {
            int wanted = func_0007F850();
            if (value_464) {
                wanted = func_0008A1D0(angle_cc0);
            }
            int turn = func_0004A7F0(wanted, angle_cc0);
            if ((turn < 0 ? -turn : turn) < table_c90->turns[index_1168].limit) {
                if (speed_cd4 < table_c90->value_84) {
                    speed_cd4 = table_c90->value_84 + speed_cd4;
                    if (speed_cd4 > table_c90->value_84) {
                        speed_cd4 = table_c90->value_84;
                    }
                }
                if (turn < -table_c90->turns[index_1168].range) {
                    angle_cc0 += table_c90->turns[index_1168].step;
                }
                if (turn > table_c90->turns[index_1168].range) {
                    angle_cc0 -= table_c90->turns[index_1168].step;
                }
            } else {
                speed_cd4 -= table_c90->value_88;
                if (speed_cd4 < 0.0f) {
                    speed_cd4 = 0.0f;
                }
            }
        }
    }
    if (value_a58 && speed_cd4 > 1.3888888f) {
        speed_cd4 = 1.3888888f;
    }
}
