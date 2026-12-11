/* sym: ?func_00011C90_1@Object_000947F0@@UAEXXZ = 0x00094AB0 */
// A point or direction.
struct Vector3 {
    float x;
    float y;
    float z;
};

int func_0004EA70();
void __fastcall func_0014C340(Vector3 *vector, const Vector3 *offset);
void __fastcall func_0014C410(Vector3 *out, const Vector3 *in);
float func_0014C7F0(float value);
float func_0014C820(float value);
float func_0014C850(float a, float b);
float func_0014C870(float a, float b);
void func_001BAA00();
void __fastcall func_001BAA50();
void __fastcall func_001BAC00(Vector3 *out, const Vector3 *in);
void __fastcall func_001BB2E0(int angle);
void __fastcall func_001BB330(int angle);
void __fastcall func_001BB380(int angle);

struct Game {
    void *func_000128C0(int id);
};

extern Game *data_0022FCE0;

// Two shared speed scales (10000 and 1 / 216000; 0xC9860 and 0xDBF40 read them too, so they are not literals of
// this unit).
extern const float data_001CD2DC;
extern const float data_001CD2D8;

// The game's tuning table.
struct Object_000694A0 {
    float func_000694A0(unsigned int index);
};

extern Object_000694A0 data_00251F5C;

// Object 0xe8 (the sound and effect keeper).
struct Object_000607B0 {
    void func_000606C0(int key, Vector3 *value);
    void func_00060730(int key, Vector3 *value);
    void func_00060930(int key, int value);
    void func_000609E0(int key, float value);
    int func_000651E0(int kind, void *data, Vector3 *direction);
};

// The scene node base class (0x44 bytes).
struct Node {
    Node(Node *owner, int id, unsigned int flags);
    virtual ~Node();
    virtual void func_00011C90();
    virtual void func_00011C90_1();

    Node *func_00011BD0();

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

// The player fields the sounds follow (the player is the node's owner).
struct Player_00094AB0 {
    char unknown_000[0xcbc];
    int angle_cbc;
    int angle_cc0;
    int angle_cc4;
    char unknown_cc8[0xc];
    float speed_cd4;
    char unknown_cd8[0x8];
    Vector3 points_ce0[22];
    Vector3 delta_de8;
    char unknown_df4[0x60];
    unsigned int flags_e54;
    char unknown_e58[0x8];
    unsigned int timer_e60;
    char unknown_e64[0x2cc];
    int value_1130;
    int mode_1134;
    Vector3 point_1138;
    int value_1144;
    char unknown_1148[0x4];
    int value_114c;
};

// The node class whose table is at 0x1CD290 (0xec bytes): the player's looping sounds and effects. keys[i] is the
// handle of object 0xe8's entry i (-1 until made) and values[i] is set while it plays.
struct Object_000947F0 : Node {
    virtual void func_00011C90_1();

    int keys[21];
    int values[21];
};

// Starts, moves and stops the player's looping sounds and effects for the sound groups that are switched on. The
// rolling sounds ramp their volume between tuning entries 0x25 and 0x26 as the speed goes from entry 0x23 to entry
// 0x24 (the first test inside the ramp repeats the outer one). The copies of the velocity in the 0x800 and 4 groups
// are normalised but not used afterwards.
void Object_000947F0::func_00011C90_1()
{
    Object_000607B0 *effects = (Object_000607B0 *)data_0022FCE0->func_000128C0(0xe8);
    Player_00094AB0 *player = (Player_00094AB0 *)func_00011BD0();
    if (!player || !effects) {
        return;
    }
    Vector3 velocity;
    velocity.x = -player->delta_de8.x;
    velocity.y = -player->delta_de8.y;
    velocity.z = -player->delta_de8.z;
    Vector3 step;
    step.x = player->points_ce0[4].x - player->points_ce0[3].x;
    step.y = player->points_ce0[4].y - player->points_ce0[3].y;
    step.z = player->points_ce0[4].z - player->points_ce0[3].z;
    float volume;

    if (func_0004EA70() & 1) {
        Vector3 direction = velocity;
        if (func_0014C7F0(player->speed_cd4) >= data_00251F5C.func_000694A0(0x23) * data_001CD2D8 * data_001CD2DC) {
            if (func_0014C7F0(player->speed_cd4) < data_00251F5C.func_000694A0(0x23) * data_001CD2D8 * data_001CD2DC) {
                volume = data_00251F5C.func_000694A0(0x25);
            } else if (func_0014C7F0(player->speed_cd4) > data_00251F5C.func_000694A0(0x24) * data_001CD2D8 * data_001CD2DC) {
                volume = data_00251F5C.func_000694A0(0x26);
            } else {
                volume = func_0014C7F0(player->speed_cd4) - data_00251F5C.func_000694A0(0x23) * data_001CD2D8 * data_001CD2DC;
                volume /= data_00251F5C.func_000694A0(0x24) * data_001CD2D8 * data_001CD2DC - data_00251F5C.func_000694A0(0x23) * data_001CD2D8 * data_001CD2DC;
                volume = (data_00251F5C.func_000694A0(0x26) - data_00251F5C.func_000694A0(0x25)) * volume +
                         data_00251F5C.func_000694A0(0x25);
            }
            volume = func_0014C870(volume, 1.0f);
            volume = func_0014C850(volume, 0.0f);
            func_0014C410(&direction, &direction);
            if ((player->flags_e54 & 1) && !player->value_1144) {
                if (keys[0] < 0) {
                    keys[0] = effects->func_000651E0(0, &player->points_ce0[0], 0);
                    values[0] = 1;
                } else {
                    if (!values[0]) {
                        effects->func_00060930(keys[0], 0);
                        values[0] = 1;
                    }
                    effects->func_000606C0(keys[0], &player->points_ce0[0]);
                    effects->func_00060730(keys[0], &direction);
                    effects->func_000609E0(keys[0], volume);
                }
            } else if (values[0]) {
                effects->func_00060930(keys[0], 1);
                values[0] = 0;
            }
            if ((player->flags_e54 & 2) && !player->value_1144) {
                if (keys[1] < 0) {
                    keys[1] = effects->func_000651E0(0, &player->points_ce0[1], 0);
                    values[1] = 1;
                } else {
                    if (!values[1]) {
                        effects->func_00060930(keys[1], 0);
                        values[1] = 1;
                    }
                    effects->func_000606C0(keys[1], &player->points_ce0[1]);
                    effects->func_00060730(keys[1], &direction);
                    effects->func_000609E0(keys[1], volume);
                }
            } else if (values[1]) {
                effects->func_00060930(keys[1], 1);
                values[1] = 0;
            }
            if ((player->flags_e54 & 1) && player->value_1144) {
                if (keys[2] < 0) {
                    keys[2] = effects->func_000651E0(3, &player->points_ce0[0], 0);
                    values[2] = 1;
                } else {
                    if (!values[2]) {
                        effects->func_00060930(keys[2], 0);
                        values[2] = 1;
                    }
                    effects->func_000606C0(keys[2], &player->points_ce0[0]);
                    effects->func_00060730(keys[2], &direction);
                    effects->func_000609E0(keys[2], volume);
                }
            } else if (values[2]) {
                effects->func_00060930(keys[2], 1);
                values[2] = 0;
            }
            if ((player->flags_e54 & 2) && player->value_1144) {
                if (keys[3] < 0) {
                    keys[3] = effects->func_000651E0(3, &player->points_ce0[1], 0);
                    values[3] = 1;
                } else {
                    if (!values[3]) {
                        effects->func_00060930(keys[3], 0);
                        values[3] = 1;
                    }
                    effects->func_000606C0(keys[3], &player->points_ce0[1]);
                    effects->func_00060730(keys[3], &direction);
                    effects->func_000609E0(keys[3], volume);
                }
            } else if (values[3]) {
                effects->func_00060930(keys[3], 1);
                values[3] = 0;
            }
        } else {
            if (values[0]) {
                effects->func_00060930(keys[0], 1);
                values[0] = 0;
            }
            if (values[1]) {
                effects->func_00060930(keys[1], 1);
                values[1] = 0;
            }
            if (values[2]) {
                effects->func_00060930(keys[2], 1);
                values[2] = 0;
            }
            if (values[3]) {
                effects->func_00060930(keys[3], 1);
                values[3] = 0;
            }
        }
    }

    if (func_0004EA70() & 0x800) {
        Vector3 direction = velocity;
        if (func_0014C7F0(player->speed_cd4) >= data_00251F5C.func_000694A0(0x23) * data_001CD2D8 * data_001CD2DC) {
            if (func_0014C7F0(player->speed_cd4) < data_00251F5C.func_000694A0(0x23) * data_001CD2D8 * data_001CD2DC) {
                volume = data_00251F5C.func_000694A0(0x25);
            } else if (func_0014C7F0(player->speed_cd4) > data_00251F5C.func_000694A0(0x24) * data_001CD2D8 * data_001CD2DC) {
                volume = data_00251F5C.func_000694A0(0x26);
            } else {
                volume = func_0014C7F0(player->speed_cd4) - data_00251F5C.func_000694A0(0x23) * data_001CD2D8 * data_001CD2DC;
                volume /= data_00251F5C.func_000694A0(0x24) * data_001CD2D8 * data_001CD2DC - data_00251F5C.func_000694A0(0x23) * data_001CD2D8 * data_001CD2DC;
                volume = (data_00251F5C.func_000694A0(0x26) - data_00251F5C.func_000694A0(0x25)) * volume +
                         data_00251F5C.func_000694A0(0x25);
            }
            volume = func_0014C870(volume, 1.0f);
            volume = func_0014C850(volume, 0.0f);
            func_0014C410(&direction, &direction);
            if (player->flags_e54 & 0x800) {
                if (keys[16] < 0) {
                    keys[16] = effects->func_000651E0(3, &player->points_ce0[0], 0);
                    values[16] = 1;
                } else {
                    if (!values[16]) {
                        effects->func_00060930(keys[16], 0);
                        values[16] = 1;
                    }
                    effects->func_000606C0(keys[16], &player->points_ce0[0]);
                    effects->func_00060730(keys[16], &direction);
                    effects->func_000609E0(keys[16], volume);
                }
            } else if (values[16]) {
                effects->func_00060930(keys[16], 1);
                values[16] = 0;
            }
            if (player->flags_e54 & 0x1000) {
                if (keys[17] < 0) {
                    keys[17] = effects->func_000651E0(3, &player->points_ce0[0], 0);
                    values[17] = 1;
                } else {
                    if (!values[17]) {
                        effects->func_00060930(keys[17], 0);
                        values[17] = 1;
                    }
                    effects->func_000606C0(keys[17], &player->points_ce0[0]);
                    effects->func_00060730(keys[17], &direction);
                    effects->func_000609E0(keys[17], volume);
                }
            } else if (values[17]) {
                effects->func_00060930(keys[17], 1);
                values[17] = 0;
            }
        } else {
            if (values[16]) {
                effects->func_00060930(keys[16], 1);
                values[16] = 0;
            }
            if (values[17]) {
                effects->func_00060930(keys[17], 1);
                values[17] = 0;
            }
        }
        Vector3 heading = velocity;
        if (func_0014C820(velocity.z * velocity.z + velocity.y * velocity.y + velocity.x * velocity.x) > 1.0f) {
            func_0014C410(&heading, &heading);
            float loudness = player->speed_cd4 * 0.432f;
            loudness = func_0014C870(loudness, 1.0f);
            loudness = func_0014C850(loudness, 0.2f);
            if (player->flags_e54 & 0x200) {
                if (keys[14] < 0) {
                    keys[14] = effects->func_000651E0(2, &player->points_ce0[0], 0);
                    values[14] = 1;
                } else {
                    if (!values[14]) {
                        effects->func_00060930(keys[14], 0);
                        values[14] = 1;
                    }
                    effects->func_000606C0(keys[14], &player->points_ce0[0]);
                    effects->func_000609E0(keys[14], loudness);
                }
            } else if (values[14]) {
                effects->func_00060930(keys[14], 1);
                values[14] = 0;
            }
            if (player->flags_e54 & 0x400) {
                if (keys[15] < 0) {
                    keys[15] = effects->func_000651E0(2, &player->points_ce0[1], 0);
                    values[15] = 1;
                } else {
                    if (!values[15]) {
                        effects->func_00060930(keys[15], 0);
                        values[15] = 1;
                    }
                    effects->func_000606C0(keys[15], &player->points_ce0[1]);
                    effects->func_000609E0(keys[15], loudness);
                }
            } else if (values[15]) {
                effects->func_00060930(keys[15], 1);
                values[15] = 0;
            }
        }
    }

    if (func_0004EA70() & 4) {
        Vector3 heading = velocity;
        if (func_0014C820(velocity.z * velocity.z + velocity.y * velocity.y + velocity.x * velocity.x) > 1.0f) {
            float loudness = player->speed_cd4 * 0.432f;
            loudness = func_0014C870(loudness, 1.0f);
            loudness = func_0014C850(loudness, 0.2f);
            func_0014C410(&heading, &heading);
            if (player->flags_e54 & 8) {
                if (keys[4] < 0) {
                    keys[4] = effects->func_000651E0(2, &player->points_ce0[0], 0);
                    values[4] = 1;
                } else {
                    if (!values[4]) {
                        effects->func_00060930(keys[4], 0);
                        values[4] = 1;
                    }
                    effects->func_000606C0(keys[4], &player->points_ce0[0]);
                    effects->func_000609E0(keys[4], loudness);
                }
            } else if (values[4]) {
                effects->func_00060930(keys[4], 1);
                values[4] = 0;
            }
            if (player->flags_e54 & 0x10) {
                if (keys[5] < 0) {
                    keys[5] = effects->func_000651E0(2, &player->points_ce0[1], 0);
                    values[5] = 1;
                } else {
                    if (!values[5]) {
                        effects->func_00060930(keys[5], 0);
                        values[5] = 1;
                    }
                    effects->func_000606C0(keys[5], &player->points_ce0[1]);
                    effects->func_000609E0(keys[5], loudness);
                }
            } else if (values[5]) {
                effects->func_00060930(keys[5], 1);
                values[5] = 0;
            }
        }
    }

    if (player->flags_e54 & 0x40) {
        if (keys[6] < 0) {
            keys[6] = effects->func_000651E0(0xa, &player->points_ce0[3], &step);
            values[6] = 1;
        } else {
            if (!values[6]) {
                effects->func_00060930(keys[6], 0);
                values[6] = 1;
            }
            effects->func_000606C0(keys[6], &player->points_ce0[3]);
            effects->func_00060730(keys[6], &step);
        }
    } else if (values[6]) {
        effects->func_00060930(keys[6], 1);
        values[6] = 0;
    }
    if (player->flags_e54 & 0x20) {
        if (keys[7] < 0) {
            keys[7] = effects->func_000651E0(0xb, &player->points_ce0[3], &step);
            values[7] = 1;
        } else {
            if (!values[7]) {
                effects->func_00060930(keys[7], 0);
                values[7] = 1;
            }
            effects->func_000606C0(keys[7], &player->points_ce0[3]);
            effects->func_00060730(keys[7], &step);
        }
    } else if (values[7]) {
        effects->func_00060930(keys[7], 1);
        values[7] = 0;
    }

    if (func_0004EA70() & 0x40) {
        Vector3 direction = velocity;
        func_0014C410(&direction, &direction);
        if (player->timer_e60) {
            if (keys[8] < 0) {
                keys[8] = effects->func_000651E0(6, &player->points_ce0[5], 0);
                values[8] = 1;
            } else {
                if (!values[8]) {
                    effects->func_00060930(keys[8], 0);
                    values[8] = 1;
                }
                effects->func_000606C0(keys[8], &player->points_ce0[5]);
                effects->func_00060730(keys[8], &direction);
                effects->func_000609E0(keys[8], 1.0f);
            }
        } else if (values[8]) {
            effects->func_00060930(keys[8], 1);
            values[8] = 0;
        }
        if (player->timer_e60) {
            if (keys[9] < 0) {
                keys[9] = effects->func_000651E0(6, &player->points_ce0[6], 0);
                values[9] = 1;
            } else {
                if (!values[9]) {
                    effects->func_00060930(keys[9], 0);
                    values[9] = 1;
                }
                effects->func_000606C0(keys[9], &player->points_ce0[6]);
                effects->func_00060730(keys[9], &direction);
                effects->func_000609E0(keys[9], 1.0f);
            }
        } else if (values[9]) {
            effects->func_00060930(keys[9], 1);
            values[9] = 0;
        }
    }

    if (func_0004EA70() & 0x10) {
        Vector3 direction = velocity;
        func_0014C410(&direction, &direction);
        if (!player->timer_e60 && (player->flags_e54 & 4) && player->value_114c != 2) {
            if (keys[10] < 0) {
                keys[10] = effects->func_000651E0(8, &player->points_ce0[0], 0);
                values[10] = 1;
            } else {
                if (!values[10]) {
                    effects->func_00060930(keys[10], 0);
                    values[10] = 1;
                }
                effects->func_000606C0(keys[10], &player->points_ce0[0]);
                effects->func_00060730(keys[10], &direction);
                effects->func_000609E0(keys[10], 1.0f);
            }
            if (keys[11] < 0) {
                keys[11] = effects->func_000651E0(8, &player->points_ce0[1], 0);
                values[11] = 1;
            } else {
                if (!values[11]) {
                    effects->func_00060930(keys[11], 0);
                    values[11] = 1;
                }
                effects->func_000606C0(keys[11], &player->points_ce0[1]);
                effects->func_00060730(keys[11], &direction);
                effects->func_000609E0(keys[11], 1.0f);
            }
        } else {
            if (values[10]) {
                effects->func_00060930(keys[10], 1);
                values[10] = 0;
            }
            if (values[11]) {
                effects->func_00060930(keys[11], 1);
                values[11] = 0;
            }
        }
        if (!player->timer_e60 && (player->flags_e54 & 4) && player->value_114c == 2) {
            if (keys[12] < 0) {
                keys[12] = effects->func_000651E0(0x1b, &player->points_ce0[0], 0);
                values[12] = 1;
            } else {
                if (!values[12]) {
                    effects->func_00060930(keys[12], 0);
                    values[12] = 1;
                }
                effects->func_000606C0(keys[12], &player->points_ce0[0]);
                effects->func_00060730(keys[12], &direction);
                effects->func_000609E0(keys[12], 1.0f);
            }
            if (keys[13] < 0) {
                keys[13] = effects->func_000651E0(0x1b, &player->points_ce0[1], 0);
                values[13] = 1;
            } else {
                if (!values[13]) {
                    effects->func_00060930(keys[13], 0);
                    values[13] = 1;
                }
                effects->func_000606C0(keys[13], &player->points_ce0[1]);
                effects->func_00060730(keys[13], &direction);
                effects->func_000609E0(keys[13], 1.0f);
            }
        } else {
            if (values[12]) {
                effects->func_00060930(keys[12], 1);
                values[12] = 0;
            }
            if (values[13]) {
                effects->func_00060930(keys[13], 1);
                values[13] = 0;
            }
        }
    }

    if (func_0004EA70() & 0x1000) {
        if (func_0014C820(velocity.z * velocity.z + velocity.y * velocity.y + velocity.x * velocity.x) > 0.1f) {
            volume = player->speed_cd4 * 0.61714286f;
            volume = func_0014C870(volume, 1.0f);
            volume = func_0014C850(volume, 0.1f);
            if (player->value_1130 && player->mode_1134 == 1) {
                if (keys[18] < 0) {
                    keys[18] = effects->func_000651E0(0x1a, &player->point_1138, 0);
                    values[18] = 1;
                } else {
                    if (!values[18]) {
                        effects->func_00060930(keys[18], 0);
                        values[18] = 1;
                    }
                    effects->func_000606C0(keys[18], &player->point_1138);
                    effects->func_000609E0(keys[18], volume);
                }
            } else if (values[18]) {
                effects->func_00060930(keys[18], 1);
                values[18] = 0;
            }
            if (player->value_1130 && player->mode_1134 == 0) {
                if (keys[19] < 0) {
                    keys[19] = effects->func_000651E0(0x19, &player->point_1138, 0);
                    values[19] = 1;
                } else {
                    if (!values[19]) {
                        effects->func_00060930(keys[19], 0);
                        values[19] = 1;
                    }
                    effects->func_000606C0(keys[19], &player->point_1138);
                    effects->func_000609E0(keys[19], volume);
                }
            } else if (values[19]) {
                effects->func_00060930(keys[19], 1);
                values[19] = 0;
            }
        } else {
            if (values[18]) {
                effects->func_00060930(keys[18], 1);
                values[18] = 0;
            }
            if (values[19]) {
                effects->func_00060930(keys[19], 1);
                values[19] = 0;
            }
        }
    }

    if (func_0004EA70() & 0x2000) {
        func_001BAA00();
        func_001BB2E0(player->angle_cbc);
        func_001BB380(player->angle_cc4);
        func_001BB330(player->angle_cc0);
        Vector3 offset;
        Vector3 reach;
        reach.x = 0.0f;
        reach.y = 0.0f;
        reach.z = 14.0f;
        func_001BAC00(&offset, &reach);
        // The velocity is no longer needed here: it holds the backward axis.
        Vector3 back;
        velocity.x = 0.0f;
        velocity.y = 0.0f;
        velocity.z = -1.0f;
        func_001BAC00(&back, &velocity);
        func_001BAA50();
        Vector3 position;
        position.x = player->points_ce0[11].x;
        position.y = player->points_ce0[11].y;
        position.z = player->points_ce0[11].z;
        func_0014C340(&position, &offset);
        if ((player->flags_e54 & 0x4000) && !player->timer_e60) {
            if (keys[20] < 0) {
                keys[20] = effects->func_000651E0(0x17, &position, &back);
                values[20] = 1;
            } else {
                if (!values[20]) {
                    effects->func_00060930(keys[20], 0);
                    values[20] = 1;
                }
                effects->func_000606C0(keys[20], &position);
                effects->func_00060730(keys[20], &back);
            }
        } else if (values[20]) {
            effects->func_00060930(keys[20], 1);
            values[20] = 0;
        }
    }
}
