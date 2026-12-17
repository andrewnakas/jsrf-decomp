/* fuzzy: 95.9 */
struct Vector3 {
    float x;
    float y;
    float z;
};

int func_0004A7F0(int first, int second);
int func_0004A820(int value, int first, int second);
void func_001BAA00();
void __fastcall func_001BAA50();
void __fastcall func_001BAC00(Vector3 *out, const Vector3 *in);
void __fastcall func_001BB2E0(int angle);
void __fastcall func_001BB380(int angle);
void func_001BB5E0();
int func_0014C7D0(float x, float z);
float __fastcall func_0014C6B0(const Vector3 *vector);

// What data_00251F78 knows by key: a point first.
struct Entry_0006DB80 {
    Vector3 point;
};

struct Object_0006DB80 {
    Entry_0006DB80 *func_0006DB80(int key);
};

extern Object_0006DB80 data_00251F78;

// One 0x98-byte entry of the player's table at 0xc90.
struct Entry_000932E0 {
    char unknown_00[0xc];
    float heldLimit;
    char unknown_10[8];
    float limit;
    char unknown_1c[0x44];
    int range;
    float base;
    float scale;
    float heldBase;
    float heldScale;
    char unknown_74[0x24];
};

// The player's table at 0xc90: its entries from 0xa0.
struct Table_000932E0 {
    char unknown_00[0xa0];
    Entry_000932E0 entries[1];
};

// The player's settings at 0x2a0.
struct Settings_000A0F10 {
    char unknown_00[0x14];
    float jumpSpeed;
    float jumpRate;
    float jumpCost;
    char unknown_20[0x2c];
    unsigned int idleFirst;
    unsigned int idleSecond;
    char unknown_54[0x24];
    float maxSpeed;
    float maxBackSpeed;
};

struct Object_0007F570 {
    int func_0007F570();
};

struct Object_0007FAF0 {
    void func_0007FAF0();
};

// The player (object 0x2c).
struct Object_000A1C50 {
    char unknown_000[0x118];
    int value_118;
    int kind_11c;
    int value_120;
    int value_124;
    int value_128;
    float value_12c;
    float lean_130;
    int value_134;
    int value_138;
    char unknown_13c[0x54];
    Vector3 vector_190;
    char unknown_19c[0x10];
    Vector3 vector_1ac;
    char unknown_1b8[0xe8];
    Settings_000A0F10 *settings;
    char unknown_2a4[0x1c0];
    int value_464;
    char unknown_468[0x570];
    int value_9d8;
    char unknown_9dc[0x78];
    int value_a54;
    int value_a58;
    int value_a5c;
    char unknown_a60[0x18];
    unsigned int flags_a78;
    int value_a7c;
    unsigned int idle_a80;
    char unknown_a84[0x1e0];
    float value_c64;
    char unknown_c68[0x28];
    Table_000932E0 *table;
    char unknown_c94[0x10];
    Vector3 position_ca4;
    char unknown_cb0[0xc];
    int angle_cbc;
    int value_cc0;
    int angle_cc4;
    char unknown_cc8[0xc];
    float speed;
    char unknown_cd8[0x168];
    Vector3 point_e40;
    char unknown_e4c[0x14];
    unsigned int value_e60;
    int key_e64;
    char unknown_e68[4];
    int value_e6c;
    int value_e70;
    int value_e74;
    char unknown_e78[0xa4];
    int value_f1c;
    char unknown_f20[0x94];
    int value_fb4;
    char unknown_fb8[0xb8];
    int count_1070;
    char unknown_1074[0x64];
    int value_10d8;
    char unknown_10dc[0x4c];
    int value_1128;
    char unknown_112c[0x3c];
    int entry;
    char unknown_116c[4];
    int value_1170;

    float func_0007F820();
    int func_0007F850();
    int func_0007F880();
    void func_0007F8B0(int turn, float share);
    int func_0007F9E0();
    int func_0007FAA0();
    int func_0007FB10();
    int func_0007FB80();
    unsigned int func_0007FCC0();
    int func_0008A1D0(int heading);
    void func_0009BD30();
    void func_000A0B30();
    void func_000A0DA0();
    void func_000A0E20();
    void func_000A0F10();
    void func_000A22F0();
};

// Not matching yet: the branch layout. Retail and this source merge different identical tails: at +0x512 retail
// jumps into the `idle_a80 = 0` tail at +0x227 (this source stores it before the branch), at +0x7e5 retail keeps its
// own func_000A0E20 exit (this source jumps into the first one at +0xca), and at +0x47b retail shares the `je` after
// the trick test. The two turn steps with stick or target set the kind and fall through to the common `idle_a80 = 0`
// (no early `goto end`), which puts the kind 0xb / 0xc tail where retail has it (+0x896). The
// register part is solved: retail keeps `this` in ecx across func_000A0DA0 (calls func_0007FB10 and func_0007FAF0
// with it), and with func_000A0DA0's body riding along below the compiler does the same.
//
// The player's ground-steering step. A landing countdown (+0x1170) slows to +0xc64 first. With a target from
// data_00251F78 (key +0xe64) while +0xe60 is set, or towards the point at +0xe40 with +0xa54, it turns toward the point
// (func_0007F8B0 with the turn's share of the entry's range, +0xcc0 moved by 0x71c). Otherwise, with stick input
// (func_0007F820), it handles the start of a trick (kind 0x11), the +0x120 / +0xe74 states (jump kinds 0x83 / 0x84,
// lean +0x130), and else turns toward func_0007F850 at the entry's rate; without input it brakes, idles (+0xa80 against
// the settings' idle times: kinds 0, 2, 3 or 0xb9 / 0xba) or picks kind 4 / 0xb / 0xc. With flag 0x10 at +0xa78 the
// speed is then clamped to the settings' forward / back maxima.
void Object_000A1C50::func_000A0F10()
{
    if (value_10d8 && !value_138) {
        kind_11c = 0xb8;
        value_118 = 1;
        value_138 = 1;
    }
    if (value_1170 > 0) {
        if (value_1170 > 0x12) {
            speed += 0.011022927239537239f;
        } else {
            speed -= 0.02572016417980194f;
        }
        if (speed < value_c64) {
            value_1170 = 0;
        }
        return;
    }
    Entry_0006DB80 *target = data_00251F78.func_0006DB80(key_e64);
    if (value_e60 > 0 && target) {
        if (func_0007F9E0() && !value_128 && !((Object_0007F570 *)this)->func_0007F570()) {
            func_000A0E20();
            value_e60 = 0;
            idle_a80 = 0;
            goto end;
        }
        Vector3 d;
        d.x = target->point.x - position_ca4.x;
        d.y = target->point.y - position_ca4.y;
        d.z = target->point.z - position_ca4.z;
        func_001BAA00();
        func_001BB2E0(angle_cbc);
        func_001BB380(angle_cc4);
        func_001BB5E0();
        Vector3 local;
        func_001BAC00(&local, &d);
        func_001BAA50();
        int heading = func_0014C7D0(local.x, local.z);
        int turn = func_0004A7F0(heading, value_cc0);
        int size = turn < 0 ? -turn : turn;
        func_0007F8B0(turn, size / (float)table->entries[entry].range);
        value_cc0 = func_0004A820(value_cc0, heading, 0x71c);
        if (!func_0007F9E0()) {
            value_128 = 0;
        }
        func_000A0B30();
        if (!value_118) {
            if (flags_a78 & 0x10) {
                int off = func_0004A7F0(value_cc0, value_1128) < 0 ? -func_0004A7F0(value_cc0, value_1128)
                                                                    : func_0004A7F0(value_cc0, value_1128);
                kind_11c = (off < 0x4000) + 0xb;
            } else if (!value_e60) {
                kind_11c = 7;
            }
        }
        idle_a80 = 0;
    } else if (value_a54) {
        Vector3 d;
        d.x = point_e40.x - position_ca4.x;
        d.y = point_e40.y - position_ca4.y;
        d.z = point_e40.z - position_ca4.z;
        func_001BAA00();
        func_001BB2E0(angle_cbc);
        func_001BB380(angle_cc4);
        func_001BB5E0();
        Vector3 local;
        func_001BAC00(&local, &d);
        func_001BAA50();
        int heading = func_0014C7D0(local.x, local.z);
        int turn = func_0004A7F0(heading, value_cc0);
        int size = turn < 0 ? -turn : turn;
        func_0007F8B0(turn, size / (float)table->entries[entry].range);
        value_cc0 = func_0004A820(value_cc0, heading, 0x71c);
        func_000A0B30();
        if (!value_118) {
            if (flags_a78 & 0x10) {
                int off = func_0004A7F0(value_cc0, value_1128) < 0 ? -func_0004A7F0(value_cc0, value_1128)
                                                                    : func_0004A7F0(value_cc0, value_1128);
                kind_11c = (off < 0x4000) + 0xb;
            } else if (!value_e60) {
                kind_11c = 7;
            }
        }
    } else if (func_0007F820() > 0.0f) {
        float rate;
        if (value_e60 > 0) {
            rate = (1.0f - (speed < 0.0f ? -speed : speed) / table->entries[entry].heldLimit) * table->entries[entry].heldScale + table->entries[entry].heldBase;
        } else {
            rate = (1.0f - (speed < 0.0f ? -speed : speed) / table->entries[entry].limit) * table->entries[entry].scale + table->entries[entry].base;
        }
        if (((Object_0007F570 *)this)->func_0007F570() ? value_e70 && !value_118 && value_e6c != 0x11
                            : !value_e60 && (func_0007F880() & 0x80000)) {
            value_120 = 0;
            value_124 = 0;
            value_128 = 1;
            if (value_e6c != 0x11) {
                count_1070++;
            }
            kind_11c = 0x11;
            value_118 = 1;
        }
        if (value_120) {
            if (!func_0007F9E0() && (!value_124 || value_9d8)) {
                value_120 = 0;
                value_124 = 0;
                value_128 = 1;
                value_118 = 0;
                idle_a80 = 0;
                goto end;
            }
            func_000A0DA0();
            if (value_9d8) {
                value_120 = 0;
                idle_a80 = 0;
                kind_11c = value_fb4 == 10 ? 0xb9 : 0;
                goto end;
            }
            idle_a80 = 0;
        } else if (value_e74) {
            if (!value_118) {
                kind_11c = 0x83;
            }
            ((Object_0007FAF0 *)this)->func_0007FAF0();
            func_000A0DA0();
            if (func_0007FB10() || func_0007FAA0() || value_a5c) {
                value_e74 = 0;
                kind_11c = 0x84;
                value_118 = 1;
                idle_a80 = 0;
                goto end;
            }
            if (func_0007F9E0() && !value_128) {
                func_000A0E20();
                value_e60 = 0;
                value_e74 = 0;
                idle_a80 = 0;
                goto end;
            }
            if (value_464) {
                int wanted = func_0008A1D0(value_cc0);
                int turn = func_0004A7F0(wanted, value_cc0);
                if (turn > 0) {
                    lean_130 += 0.1f;
                    if (lean_130 > 1.0f) {
                        lean_130 = 1.0f;
                    }
                } else if (turn < 0) {
                    lean_130 -= 0.1f;
                    if (lean_130 < -1.0f) {
                        lean_130 = -1.0f;
                    }
                }
                value_cc0 = func_0004A820(value_cc0, wanted, 0x111);
                value_134 = 0;
            } else {
                if (func_0007FB80()) {
                    value_134 = 0;
                } else {
                    if (lean_130 > 0.0f) {
                        lean_130 -= 0.1f;
                        if (lean_130 < 0.0f) {
                            lean_130 = 0.0f;
                        }
                    }
                    if (lean_130 < 0.0f) {
                        lean_130 += 0.1f;
                        if (lean_130 > 0.0f) {
                            lean_130 = 0.0f;
                        }
                    }
                }
                value_cc0 += (int)(lean_130 * -182.0f);
            }
            if (speed <= 0.23148148f) {
                value_e74 = 0;
            }
            idle_a80 = 0;
        } else {
            if ((func_0007FAA0() || value_a58) && speed > settings->jumpSpeed) {
                value_e60 = 0;
                value_e74 = 1;
                value_134 = 0;
                lean_130 = 0.0f;
                speed -= settings->jumpCost;
                value_12c = -(speed / settings->jumpRate);
                kind_11c = 0x83;
                value_118 = 0;
                func_000A22F0();
                idle_a80 = 0;
                goto end;
            }
            if (func_0007F9E0() && !value_128) {
                func_000A0E20();
                value_e60 = 0;
                idle_a80 = 0;
                goto end;
            }
            int wanted = func_0007F850();
            if (value_464) {
                wanted = func_0008A1D0(value_cc0);
            }
            int turn = func_0004A7F0(wanted, value_cc0);
            int size = turn < 0 ? -turn : turn;
            func_0007F8B0(turn, size / (float)table->entries[entry].range);
            value_cc0 = func_0004A820(value_cc0, wanted, (int)(rate * 1820.0f));
            if (!func_0007F9E0()) {
                value_128 = 0;
            }
            func_000A0B30();
            if (!value_118) {
                if (flags_a78 & 0x10) {
                    int off = func_0004A7F0(value_cc0, value_1128) < 0 ? -func_0004A7F0(value_cc0, value_1128)
                                                                        : func_0004A7F0(value_cc0, value_1128);
                    kind_11c = (off < 0x4000) + 0xb;
                } else if (!value_e60) {
                    kind_11c = 7;
                }
            }
            idle_a80 = 0;
        }
    } else if (value_120) {
        func_000A0DA0();
        if (value_9d8) {
            value_120 = 0;
            kind_11c = 0;
        }
    } else if (value_e74) {
        if (!value_118) {
            kind_11c = 0x83;
        }
        func_000A0DA0();
        ((Object_0007FAF0 *)this)->func_0007FAF0();
        if (value_464) {
            int wanted = func_0008A1D0(value_cc0);
            int turn = func_0004A7F0(wanted, value_cc0);
            if (turn > 0) {
                lean_130 += 0.1f;
                if (lean_130 > 1.0f) {
                    lean_130 = 1.0f;
                }
            } else if (turn < 0) {
                lean_130 -= 0.1f;
                if (lean_130 < -1.0f) {
                    lean_130 = -1.0f;
                }
            }
            value_cc0 = func_0004A820(value_cc0, wanted, 0x111);
        } else {
            if (lean_130 > 0.0f) {
                lean_130 -= 0.1f;
                if (lean_130 < 0.0f) {
                    lean_130 = 0.0f;
                }
            }
            if (lean_130 < 0.0f) {
                lean_130 += 0.1f;
                if (lean_130 > 0.0f) {
                    lean_130 = 0.0f;
                }
            }
            value_cc0 += (int)(lean_130 * -182.0f);
        }
        if (speed <= 0.23148148f || func_0007FAA0() || value_a5c) {
            value_e74 = 0;
        }
    } else if ((func_0007FAA0() || value_a58) && speed > settings->jumpSpeed) {
        value_e60 = 0;
        value_e74 = 1;
        value_134 = 0;
        lean_130 = 0.0f;
        speed -= settings->jumpCost;
        value_12c = -(speed / settings->jumpRate);
        kind_11c = 0x83;
        value_118 = 0;
        func_000A22F0();
    } else {
        if (value_e60 > 0) {
            func_0007F8B0(0, 0.0f);
        }
        func_000A0B30();
        if (speed != 0.0f) {
            if (!value_118) {
                if (flags_a78 & 0x10) {
                    int off = func_0004A7F0(value_cc0, value_1128) < 0 ? -func_0004A7F0(value_cc0, value_1128)
                                                                        : func_0004A7F0(value_cc0, value_1128);
                    kind_11c = (off < 0x4000) + 0xb;
                } else {
                    kind_11c = 4;
                }
            }
        } else {
            if (func_0007FCC0()) {
                idle_a80 = 0;
            } else {
                idle_a80++;
                if (!(func_0007F880() & 0x540004) && func_0014C6B0(&vector_190) == 0.0f &&
                    func_0014C6B0(&vector_1ac) == 0.0f) {
                    value_f1c = 1;
                }
            }
            if (!value_118) {
                if (value_fb4 == 10) {
                    kind_11c = idle_a80 < settings->idleFirst ? 0xb9 : 0xba;
                } else if (idle_a80 < settings->idleFirst) {
                    kind_11c = 0;
                } else {
                    kind_11c = idle_a80 < settings->idleSecond ? 2 : 3;
                }
                func_0009BD30();
            }
        }
    }
end:
    if (flags_a78 & 0x10) {
        if (value_a7c >= 0) {
            if (speed > settings->maxSpeed) {
                speed = settings->maxSpeed;
            }
            if (-settings->maxSpeed > speed) {
                speed = -settings->maxSpeed;
            }
        } else {
            if (speed > settings->maxBackSpeed) {
                speed = settings->maxBackSpeed;
            }
            if (-settings->maxBackSpeed > speed) {
                speed = -settings->maxBackSpeed;
            }
        }
    }
}

// Rides along: the body of src/funcs/func_000A0DA0.cpp (0xcd4 named `speed` here, its local `next`).
void Object_000A1C50::func_000A0DA0()
{
    float old = speed;
    float next = value_12c + speed;
    speed = next;
    if (next <= 0.0f && old > 0.0f || next >= 0.0f && old < 0.0f) {
        speed = 0.0f;
        value_12c = 0.0f;
    }
}
