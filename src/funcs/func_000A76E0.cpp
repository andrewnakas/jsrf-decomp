/* sym: ?func_00011C90@Object_000A6980@@UAEXXZ = 0x000A76E0 */
/* const: 0x10000 */
/* const: 0x20000 */
/* const: 0x40000 */
/* const: 0x80000 */
/* const: 0x100000 */
/* const: 0x200000 */
extern "C" void *memset(void *destination, int value, unsigned int size);

struct Vector3 {
    float x;
    float y;
    float z;
};

struct Node {
    virtual ~Node();
    virtual void func_00011C90();
    virtual void func_00011C90_1();
    virtual void func_00011C80(int argument);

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
    Node *drawNext;
    Node **drawLink;
    Node ***drawTail;

    void func_00011BE0(Node *node);
    void func_00011C20(Node *node);
};

struct Game {
    void func_000127C0(int id, unsigned int value);
    int func_000127E0(int id);
    void *func_000128C0(int id);
};

extern Game *data_0022FCE0;

// One controller's state (0x40 bytes): the buttons held and newly pressed, the right stick at 0x1c and the left
// stick's angle and length at 0x30.
struct Entry_00251DE4 {
    unsigned int held;
    unsigned int pressed;
    char unknown_08[8];
    float stickX;
    float stickY;
    char unknown_18[4];
    float rightX;
    float rightY;
    char unknown_24[0xc];
    int angle;
    float length;
    char unknown_38[8];
};

extern Entry_00251DE4 data_00251DE4[];
extern int data_00215770[];

// One frame of pad input as the object records and plays it back (8 bytes): a repeat count (bit 15 marks the last
// record), the stick length (0 to 0xffff), the buttons and the stick angle.
struct Pad_000A71A0 {
    unsigned short count;
    unsigned short length;
    unsigned short buttons;
    unsigned short angle;
};

// The entry the object writes the player's state to (0x8d0).
struct Entry_000A61C0 {
    int value_00;
    int value_04;
    float speed_08;
    Vector3 position_0c;
    int angle_18;
    int angle_1c;
    int angle_20;
    int value_24;
    int size_28;
    int value_2c;
    int value_30;
};

// The path the player follows (player +0xf00).
struct Path_000A76E0 {
    char unknown_00[0x38];
    int active;
    Vector3 start;
    Vector3 position;
    Vector3 end;
};

// The object whose id is at 0x8d8.
struct Partner_000A76E0 {
    char unknown_000[0x204];
    int sound_204;
    char unknown_208[0x20];
    int angle_228;
    char unknown_22c[8];
    int angle_234;
    int turning_238;
};

struct Object_000A1C50 {
    char unknown_000[0xca4];
    Vector3 position_ca4;
    char unknown_cb0[0xc];
    int angle_cbc;
    int angle_cc0;
    int angle_cc4;
    char unknown_cc8[0xc];
    float speed_cd4;
    char unknown_cd8[0x178];
    int state_e50;
    char unknown_e54[4];
    int value_e58;
    char unknown_e5c[0xa4];
    Path_000A76E0 *path_f00;
    int value_f04;
    Vector3 position_f08;
    char unknown_f14[0x1c8];
    Vector3 position_10dc;
    int angle_10e8;
    int angle_10ec;
    int angle_10f0;

    void func_0007FF90();
    void func_000836F0(Entry_000A61C0 *entry, int value);
    void func_0009B2D0();
    void func_0009B350(int value);
    void func_0009B3E0();
    void func_0009C4D0();
    void func_0009C550(int value);
    void func_0009C600();
    void func_000A0610(int value);
};

struct Object_0009B4B0 {
    void func_0009B4B0();
};

struct Object_0007FCF0 {
    void func_0007FCF0(int shared);
};

int func_0004A7A0(float x, float z);
int func_0004A7F0(int from, int to);
float __fastcall func_0014C530(const Vector3 *a, const Vector3 *b);

// A direct child of Node (table 0x1CD570, constructor func_000A6980) that drives a player from a controller, from a
// recording or by script.
struct Object_000A6980 : Node {
    virtual ~Object_000A6980();
    virtual void func_00011C90();

    char unknown_040[4];
    Pad_000A71A0 last_044;
    int value_04c;
    int starting_050;
    int count_054;
    Pad_000A71A0 *record_058;
    Vector3 position_05c;
    int angle_068;
    unsigned int timer_06c;
    char unknown_070[0xc];
    int value_07c;
    char unknown_080[0x824];
    int value_8a4;
    char unknown_8a8[4];
    int pad_8ac;
    int started_8b0;
    int state_8b4;
    char unknown_8b8[4];
    int angle_8bc;
    float length_8c0;
    unsigned int flags_8c4;
    float rightY_8c8;
    float rightX_8cc;
    Entry_000A61C0 *entry_8d0;
    int target_id;
    int partner_id;
    int value_8dc;
    int angle_8e0;
    int angle_8e4;

    void func_000A71A0(Pad_000A71A0 *pad);
};

#define ANGLE_DIFF(a, b) (func_0004A7F0(a, b) < 0 ? -func_0004A7F0(a, b) : func_0004A7F0(a, b))

// Slot 1 (func_000A76E0). Clears the outputs, then: while the intro (sound 0xed + 0x8a4) runs, waits for it and starts the player; when
// the player reaches the start of its path (+0xf00) it is sent along it (state 5). State 0 / 2 read controller
// data_00215770[0x8ac] into a pad frame (turning the partner at 0x8d8 towards the stick, dead zones on the right
// stick), 3 / 5 steer towards the point at 0x5c, 4 asks func_000A71A0, 7-13 put the player into a scripted state.
// State 2 records the frames at 0x58 (runs of equal frames share one record), state 1 plays them back (bit 15 of the
// count marks the last record; then the object takes itself out in modes 2-3 of setting 0xb, else goes to state 6).
// The frame becomes the stick angle / length, the held buttons and the newly pressed ones (bits 16-21) at 0x8bc-0x8c4,
// and the player's position and angles are written to the entry at 0x8d0.
void Object_000A6980::func_00011C90()
{
    Pad_000A71A0 pad;
    memset(&pad, 0, sizeof(pad));

    value_8dc = 0;
    flags_8c4 = 0;
    rightY_8c8 = 0;
    rightX_8cc = 0;
    pad.buttons = 0;
    if (started_8b0) {
        Object_000A1C50 *player = (Object_000A1C50 *)data_0022FCE0->func_000128C0(target_id);
        if (player && player->value_e58 && !data_0022FCE0->func_000127E0(0x1b4)) {
            started_8b0 = 0;
            player->func_000A0610(0);
        }
    } else {
        int sound = data_0022FCE0->func_000127E0(value_8a4 + 0xed);
        if (sound >= 0) {
            started_8b0 = 1;
            Object_0009B4B0 *target = (Object_0009B4B0 *)data_0022FCE0->func_000128C0(target_id);
            if (target) {
                target->func_0009B4B0();
            }
            Partner_000A76E0 *partner = (Partner_000A76E0 *)data_0022FCE0->func_000128C0(partner_id);
            if (partner) {
                partner->sound_204 = sound;
            }
            data_0022FCE0->func_000127C0(value_8a4 + 0xed, -1);
        } else if (data_0022FCE0->func_000127E0(0x1b4)) {
            started_8b0 = 1;
        }
        if (!started_8b0 && !value_04c) {
            Object_000A1C50 *player = (Object_000A1C50 *)data_0022FCE0->func_000128C0(target_id);
            if (player && player->path_f00 && player->path_f00->active && !player->value_f04) {
                position_05c = player->path_f00->position;
                entry_8d0->position_0c.x = player->path_f00->start.x;
                entry_8d0->position_0c.y = player->path_f00->start.y;
                entry_8d0->position_0c.z = player->path_f00->start.z;
                entry_8d0->angle_18 = 0;
                entry_8d0->angle_1c = func_0004A7A0(position_05c.x - entry_8d0->position_0c.x,
                                                    position_05c.z - entry_8d0->position_0c.z);
                entry_8d0->angle_20 = 0;
                player->func_000836F0(entry_8d0, value_07c);
                player->value_f04 = 1;
                player->position_f08 = player->path_f00->end;
                state_8b4 = 5;
            }
            switch (state_8b4) {
            case 0:
            case 2:
                if (pad_8ac != -1) {
                    Partner_000A76E0 *partner = (Partner_000A76E0 *)data_0022FCE0->func_000128C0(partner_id);
                    void *target = data_0022FCE0->func_000128C0(target_id);
                    int index = data_00215770[pad_8ac];
                    if (target && partner) {
                        if (partner->turning_238) {
                            if (timer_06c > 0) {
                                if (--timer_06c == 0) {
                                    partner->turning_238 = 0;
                                }
                            } else {
                                int angle = data_00251DE4[index].angle + partner->angle_234;
                                if (ANGLE_DIFF(angle, angle_068) > 0xe38) {
                                    timer_06c = 6;
                                }
                            }
                            if (ANGLE_DIFF(partner->angle_234, partner->angle_228) < 0xe38) {
                                partner->turning_238 = 0;
                            }
                            if (data_00251DE4[index].length == 0.0f) {
                                partner->turning_238 = 0;
                            }
                            pad.angle = angle_8e4;
                        } else {
                            int angle = data_00251DE4[index].angle + partner->angle_228;
                            int diff = func_0004A7F0(partner->angle_228, angle);
                            if ((diff < 0 ? -diff : diff) < 0x2aaa) {
                                float turn = diff * 9.155832e-05f;
                                pad.angle = partner->angle_228 - (int)((turn < 0.0f ? -(turn * turn) : turn * turn) * -10922.0f);
                            } else {
                                pad.angle = angle;
                            }
                            angle_068 = angle;
                            angle_8e4 = angle_8e0;
                            angle_8e0 = angle;
                            timer_06c = 0;
                        }
                    }
                    if (data_00251DE4[index].length == 0.0f) {
                        pad.angle = 0;
                    }
                    pad.length = (int)(data_00251DE4[index].length * 65535.0f);
                    unsigned int held = data_00251DE4[index].held;
                    pad.buttons = 0;
                    pad.count = 1;
                    if (held & 4) {
                        pad.buttons = 1;
                    }
                    if (held & 8) {
                        pad.buttons |= 2;
                    }
                    if (held & 0x20) {
                        pad.buttons |= 0x10;
                    }
                    if (held & 0x40) {
                        pad.buttons |= 8;
                    }
                    if (held & 0x200) {
                        pad.buttons |= 4;
                    }
                    if (held & 0x400) {
                        pad.buttons |= 0x20;
                    }
                    if (data_00251DE4[index].pressed & 0x100) {
                        flags_8c4 |= 0x400000;
                    }
                    float x = data_00251DE4[index].rightX;
                    if (x > 0.0f) {
                        if (x < 0.25f) {
                            x = 0.0f;
                        } else if (x > 0.7f) {
                            x = 1.0f;
                        } else {
                            x = (x - 0.25f) * 2.2222223f;
                        }
                    } else if (x < 0.0f) {
                        if (x > -0.25f) {
                            x = 0.0f;
                        } else if (x < -0.7f) {
                            x = -1.0f;
                        } else {
                            x = (x + 0.25f) * 2.2222223f;
                        }
                    }
                    rightX_8cc = x;
                    float y = data_00251DE4[index].rightY;
                    if (y > 0.0f) {
                        if (y < 0.25f) {
                            y = 0.0f;
                        } else if (y > 0.7f) {
                            y = 1.0f;
                        } else {
                            y = (y - 0.25f) * 2.2222223f;
                        }
                    } else if (y < 0.0f) {
                        if (y > -0.25f) {
                            y = 0.0f;
                        } else if (y < -0.7f) {
                            y = -1.0f;
                        } else {
                            y = (y + 0.25f) * 2.2222223f;
                        }
                    }
                    rightY_8c8 = y;
                }
                break;
            case 3: {
                Object_000A1C50 *player = (Object_000A1C50 *)data_0022FCE0->func_000128C0(target_id);
                if (!player) {
                    break;
                }
                if (func_0014C530(&position_05c, &player->position_ca4) < 5.0f) {
                    state_8b4 = 0;
                }
                pad.angle = func_0004A7A0(position_05c.x - player->position_ca4.x,
                                          position_05c.z - player->position_ca4.z);
                pad.length = 0xffff;
                pad.buttons = 0;
                pad.count = 1;
                break;
            }
            case 5: {
                Object_000A1C50 *player = (Object_000A1C50 *)data_0022FCE0->func_000128C0(target_id);
                if (!player) {
                    break;
                }
                if (func_0014C530(&position_05c, &player->position_ca4) < 5.0f) {
                    state_8b4 = 0;
                    player->value_f04 = 0;
                }
                pad.angle = func_0004A7A0(position_05c.x - player->position_ca4.x,
                                          position_05c.z - player->position_ca4.z);
                pad.length = 0xffff;
                pad.buttons = 0;
                pad.count = 1;
                break;
            }
            case 4:
                func_000A71A0(&pad);
                break;
            case 10: {
                Object_000A1C50 *player = (Object_000A1C50 *)data_0022FCE0->func_000128C0(target_id);
                if (player && player->state_e50 != 0x14) {
                    player->func_0009C4D0();
                }
                break;
            }
            case 11: {
                Object_000A1C50 *player = (Object_000A1C50 *)data_0022FCE0->func_000128C0(target_id);
                if (player && player->state_e50 != 0x15) {
                    player->func_0009C550(0x16);
                }
                break;
            }
            case 12: {
                Object_000A1C50 *player = (Object_000A1C50 *)data_0022FCE0->func_000128C0(target_id);
                if (player && player->state_e50 != 0x16) {
                    player->func_0009C600();
                }
                break;
            }
            case 7: {
                Object_000A1C50 *player = (Object_000A1C50 *)data_0022FCE0->func_000128C0(target_id);
                if (player && player->state_e50 != 0x17) {
                    player->func_0009B2D0();
                }
                break;
            }
            case 8: {
                Object_000A1C50 *player = (Object_000A1C50 *)data_0022FCE0->func_000128C0(target_id);
                if (player && player->state_e50 != 0x18) {
                    player->func_0009B350(0);
                }
                break;
            }
            case 9: {
                Object_000A1C50 *player = (Object_000A1C50 *)data_0022FCE0->func_000128C0(target_id);
                if (player && player->state_e50 != 0x19) {
                    player->func_0009B3E0();
                }
                break;
            }
            case 13: {
                Object_000A1C50 *player = (Object_000A1C50 *)data_0022FCE0->func_000128C0(target_id);
                if (player && player->state_e50 != 0x1b) {
                    player->func_0007FF90();
                }
                break;
            }
            }
        }
    }

    switch (state_8b4) {
    case 1: {
        if (starting_050) {
            // FAKEMATCH: the three copies into pad below go through a double, which gives retail's order of
            // both loads, then both stores (0xA8037, 0xA80A1).
            Pad_000A71A0 *record = record_058;
            count_054 = record->count & ~0x8000;
            double whole = *(double *)record;
            *(double *)&pad = whole;
            starting_050 = 0;
        } else if (--count_054 == 0) {
            Pad_000A71A0 *record = record_058;
            if (record->count & 0x8000) {
                unsigned int mode = data_0022FCE0->func_000127E0(0xb);
                if (mode >= 2 && mode <= 3) {
                    func_00011BE0(this);
                    func_00011C20(child);
                } else {
                    state_8b4 = 6;
                }
            } else {
                record++;
                record_058 = record;
                count_054 = record->count & ~0x8000;
                double whole = *(double *)record;
                *(double *)&pad = whole;
            }
        } else {
            double whole = *(double *)record_058;
            *(double *)&pad = whole;
        }
        Object_0007FCF0 *player = (Object_0007FCF0 *)data_0022FCE0->func_000128C0(target_id);
        if (player) {
            player->func_0007FCF0(1);
        }
        break;
    }
    case 2: {
        // FAKEMATCH: the flag and the second half of pad are read into locals, and the two copies of pad below are
        // written half by half: retail loads the flag into eax and the half into edx before the test (0xA7F7A,
        // 0xA7F7D) and stores that edx in both copies (0xA7F8E, 0xA8014).
        int starting = starting_050;
        unsigned int tail = ((unsigned int *)&pad)[1];
        if (starting) {
            Pad_000A71A0 *record = record_058;
            ((unsigned int *)record)[0] = ((unsigned int *)&pad)[0];
            ((unsigned int *)record)[1] = tail;
            count_054 = 1;
            record_058->count = count_054;
            starting_050 = 0;
            // FAKEMATCH: the local keeps ecx busy, so target_id goes to edx (0xA7FA2).
            Game *game = data_0022FCE0;
            Object_0007FCF0 *player = (Object_0007FCF0 *)game->func_000128C0(target_id);
            if (player) {
                player->func_0007FCF0(1);
            }
        } else {
            Pad_000A71A0 *record = record_058;
            // FAKEMATCH: both arms of the first two selects read the same field, and the third compare reads
            // volatile: retail loads each field of the record and compares it with pad (0xA7FB1, 0xA7FBC,
            // 0xA7FC7), and the plain compares load pad's field instead.
            if ((record ? record->angle : record_058->angle) != pad.angle ||
                (record ? record->length : record_058->length) != pad.length ||
                *(volatile unsigned short *)&record->buttons != *(volatile unsigned short *)&pad.buttons ||
                record_058->count >= 0x7fff) {
                count_054++;
                // FAKEMATCH: both arms are the same pointer; it puts count_054 in edi (0xA7FF4, 0xA8003).
                record_058 = (record ? record : record_058) + 1;
                entry_8d0->size_28 += 8;
                Pad_000A71A0 *next = record_058;
                ((unsigned int *)next)[0] = ((unsigned int *)&pad)[0];
                ((unsigned int *)next)[1] = tail;
                Object_0007FCF0 *player = (Object_0007FCF0 *)data_0022FCE0->func_000128C0(target_id);
                if (player) {
                    player->func_0007FCF0(1);
                }
            } else {
                record_058->count = (record_058->count & 0x7fff) + 1;
                Object_0007FCF0 *player = (Object_0007FCF0 *)data_0022FCE0->func_000128C0(target_id);
                if (player) {
                    player->func_0007FCF0(1);
                }
            }
        }
        break;
    }
    default: {
        Object_0007FCF0 *player = (Object_0007FCF0 *)data_0022FCE0->func_000128C0(target_id);
        if (player) {
            player->func_0007FCF0(0);
        }
        break;
    }
    }

    angle_8bc = pad.angle;
    length_8c0 = (int)pad.length * 1.5259022e-05f;
    flags_8c4 |= pad.buttons;
    unsigned int pressed = ~last_044.buttons & pad.buttons;
    if (pressed & 1) {
        flags_8c4 |= 0x10000;
    }
    if (pressed & 2) {
        flags_8c4 |= 0x20000;
    }
    if (pressed & 8) {
        flags_8c4 |= 0x80000;
    }
    if (pressed & 0x10) {
        flags_8c4 |= 0x100000;
    }
    if (pressed & 4) {
        flags_8c4 |= 0x40000;
    }
    if (pressed & 0x20) {
        flags_8c4 |= 0x200000;
    }
    Object_000A1C50 *player = (Object_000A1C50 *)data_0022FCE0->func_000128C0(target_id);
    if (player) {
        entry_8d0->value_00 = 0;
        entry_8d0->value_04 = 0;
        entry_8d0->speed_08 = player->speed_cd4;
        switch (player->state_e50) {
        case 0xb:
        case 0xd:
        case 0xf:
            entry_8d0->position_0c.x = player->position_10dc.x;
            entry_8d0->position_0c.y = player->position_10dc.y;
            entry_8d0->position_0c.z = player->position_10dc.z;
            entry_8d0->angle_18 = player->angle_10e8;
            entry_8d0->angle_1c = player->angle_10ec;
            entry_8d0->angle_20 = player->angle_10f0;
            break;
        default:
            entry_8d0->position_0c.x = player->position_ca4.x;
            entry_8d0->position_0c.y = player->position_ca4.y;
            entry_8d0->position_0c.z = player->position_ca4.z;
            entry_8d0->angle_18 = player->angle_cbc;
            entry_8d0->angle_1c = player->angle_cc0;
            entry_8d0->angle_20 = player->angle_cc4;
            break;
        }
        entry_8d0->value_24 = 0;
        entry_8d0->value_2c = 0;
        entry_8d0->value_30 = 0;
    }
    value_04c = 0;
    last_044 = pad;
}
