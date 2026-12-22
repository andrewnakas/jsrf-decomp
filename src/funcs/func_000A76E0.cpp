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

struct Table_00065F10;

struct Object_00039A10 {
    int func_00065F10(Table_00065F10 *table, int *indices, unsigned int count);
};
extern Object_00039A10 data_001FB820;

struct Condition_000A6400 {
    int kind;
    int value;
};

inline int shapesClear(Table_00065F10 *table, int *indices, unsigned int count)
{
    if (table) {
        return !data_001FB820.func_00065F10(table, indices, count);
    }
    return 1;
}

struct Cell_000A6DC0;
int func_0004A6F0(Vector3 *point, Cell_000A6DC0 *cell);

struct Cell_000A6DC0 {
    char unknown_00[0x90];
    Vector3 center;
    int kind;
    char unknown_a0[0xc];
    float speed;
    int value_b0;
    int *shapeIndices;
    unsigned int shapeCount;
    char unknown_bc[0x14];
    inline int checkShapes(Table_00065F10 *table) {
        return shapesClear(table, shapeIndices, shapeCount);
    }
    inline int contains(Vector3 *pos) {
        int inside;
        // FAKEMATCH: the one-pass loop emits no code; it only makes the compiler keep `this` in edi and the cell in esi
        // for the whole function, as retail does (0xA71A8 push edi / 0xA71AB mov edi, ecx, cell in esi at 0xA7310).
        // Without it the code is the same with esi and edi swapped.
        for (int pass = 0; pass < 1; pass++) {
            inside = func_0004A6F0(pos, this);
        }
        return inside;
    }
};

struct Section_000A6DC0 {
    Condition_000A6400 condition;
    char unknown_08[8];
    Cell_000A6DC0 *cells;
    unsigned int cell_count;
    int *indices;
    unsigned int index_count;
};

struct Map_000A6DC0 {
    int kind;
    Section_000A6DC0 *sections;
    unsigned int section_count;
};

struct Route_000A71A0 {
    int kind;
    void *data;
};

struct RouteList_000A71A0 {
    Route_000A71A0 *items;
    unsigned int count;
};

struct Target_000A68D0 {
    char unknown_000[0xc94];
    unsigned int flags_c94;
    char unknown_c98[0xc];
    Vector3 position;
    char unknown_cb0[0x1a0];
    int state_e50;
};

struct Object_000A63C0 : Node {
    int func_000A68D0(Section_000A6DC0 *section);
    int func_000A6950(int *indices, unsigned int count);
    int func_000A6B70(Map_000A6DC0 *map);
    int func_000A6F20(Map_000A6DC0 *map);
};

// A child of Node (table 0x1CD570, constructor func_000A6980) that drives a player from a controller, from a
// recording or by script.
struct Object_000A6980 : Object_000A63C0 {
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
    RouteList_000A71A0 *routes;
    Route_000A71A0 *activeRoute;
    Table_00065F10 *table;
    int value_07c;
    int section_index;
    int cell_index;
    int player;
    Vector3 position_08c;
    int bestPath[512];
    unsigned int bestCount;
    char unknown_89c[8];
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

    int func_000A6400(Condition_000A6400 *condition);
    void func_000A71A0(Pad_000A71A0 *pad);
};

#define ANGLE_DIFF(a, b) (func_0004A7F0(a, b) < 0 ? -func_0004A7F0(a, b) : func_0004A7F0(a, b))

// func_000A71A0 rides along: it lies right before this function, and retail's code shows it was in view. `pad` is
// passed to it by address, yet the copies from the record load both halves before they store the first (0xA8037,
// 0xA80A1), so the compiler knew that no pointer to pad was kept. It is matched in src/funcs/func_000A71A0.cpp.
//
// Evaluates AI navigation routes (+0x70/+0x74) for the target at target_id (+0x8d4), validating or selecting an active
// section/map route, computing steering angle, stick magnitude, and action buttons into `pad`, and setting value_8dc.
void Object_000A6980::func_000A71A0(Pad_000A71A0 *pad)
{
    pad->angle = 0;
    pad->length = 0;
    pad->buttons = 0;
    pad->count = 1;

    Target_000A68D0 *target = (Target_000A68D0 *)data_0022FCE0->func_000128C0(target_id);
    if (!target) {
        return;
    }

    if (activeRoute) {
        switch (activeRoute->kind) {
        case 0:
            if (!func_000A6400((Condition_000A6400 *)activeRoute->data)) {
                activeRoute = 0;
            }
            break;
        case 1:
            if (!func_000A6B70((Map_000A6DC0 *)activeRoute->data)) {
                activeRoute = 0;
            }
            break;
        }
    }

    if (!activeRoute && routes) {
        for (unsigned int i = 0; i < routes->count && !activeRoute; i++) {
            switch (routes->items[i].kind) {
            case 0:
                if (func_000A6400((Condition_000A6400 *)routes->items[i].data)) {
                    Section_000A6DC0 *section = (Section_000A6DC0 *)routes->items[i].data;
                    if (func_000A68D0(section) && func_000A6950(section->indices, section->index_count)) {
                        activeRoute = &routes->items[i];
                    }
                }
                break;
            case 1:
                if (func_000A6F20((Map_000A6DC0 *)routes->items[i].data)) {
                    activeRoute = &routes->items[i];
                }
                break;
            }
        }
    }

    if (activeRoute) {
        switch (activeRoute->kind) {
        case 1: {
            Map_000A6DC0 *map = (Map_000A6DC0 *)activeRoute->data;
            Section_000A6DC0 *section = &map->sections[section_index];
            for (unsigned int i = 0; i < bestCount; i++) {
                Cell_000A6DC0 *cell = &section->cells[bestPath[i]];
                if (cell->contains(&target->position)) {
                    if (cell_index == bestPath[i] && cell->kind == 0) {
                        pad->angle = func_0004A7A0(position_08c.x - target->position.x,
                                                        position_08c.z - target->position.z);
                        pad->length = (short)(cell->speed * 65535.0f);
                        value_8dc = cell->value_b0;
                    } else {
                        switch (cell->kind) {
                        case 0:
                            pad->angle = func_0004A7A0(cell->center.x - target->position.x,
                                                            cell->center.z - target->position.z);
                            pad->length = (short)(cell->speed * 65535.0f);
                            value_8dc = cell->value_b0;
                            break;
                        case 1:
                            pad->angle = func_0004A7A0(cell->center.x - target->position.x,
                                                            cell->center.z - target->position.z);
                            pad->length = (short)(cell->speed * 65535.0f);
                            switch (target->state_e50) {
                            case 1:
                                if (target->flags_c94 & 1) {
                                    pad->buttons |= 1;
                                }
                                break;
                            default:
                                pad->buttons |= 1;
                                break;
                            }
                            value_8dc = cell->value_b0;
                            break;
                        case 2:
                            activeRoute = 0;
                            break;
                        }
                    }
                    break;
                }
            }
            for (unsigned int i = 0; i < section->cell_count; i++) {
                if (func_0004A6F0(&target->position, &section->cells[i])) {
                    Cell_000A6DC0 *cell = &section->cells[i];
                    if (cell->checkShapes(table) && cell->kind == 3) {
                        pad->buttons |= 2;
                        return;
                    }
                }
            }
            break;
        }
        case 0: {
            Section_000A6DC0 *section = (Section_000A6DC0 *)activeRoute->data;
            for (unsigned int i = 0; i < section->cell_count; i++) {
                Cell_000A6DC0 *cell = &section->cells[i];
                if (cell->contains(&target->position)) {
                    switch (cell->kind) {
                    case 0:
                        pad->angle = func_0004A7A0(cell->center.x - target->position.x,
                                                        cell->center.z - target->position.z);
                        pad->length = (short)(cell->speed * 65535.0f);
                        value_8dc = cell->value_b0;
                        goto check_action;
                    case 1:
                        pad->angle = func_0004A7A0(cell->center.x - target->position.x,
                                                        cell->center.z - target->position.z);
                        pad->length = (short)(cell->speed * 65535.0f);
                        switch (target->state_e50) {
                        case 1:
                            if (target->flags_c94 & 1) {
                                pad->buttons |= 1;
                            }
                            break;
                        default:
                            pad->buttons |= 1;
                            break;
                        }
                        value_8dc = cell->value_b0;
                        goto check_action;
                    case 2:
                        activeRoute = 0;
                        return;
                    }
                }
            }
            activeRoute = 0;
            return;
        check_action:
            for (unsigned int i = 0; i < section->cell_count; i++) {
                Cell_000A6DC0 *cell = &section->cells[i];
                if (cell->kind == 3 && cell->contains(&target->position)) {
                    if (shapesClear(table, cell->shapeIndices, cell->shapeCount)) {
                        pad->buttons |= 2;
                        return;
                    }
                }
            }
            break;
        }
        }
    }
}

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
            Pad_000A71A0 *record = record_058;
            count_054 = record->count & ~0x8000;
            pad = *record;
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
                pad = *record;
                }
        } else {
            pad = *record_058;
        }
        Object_0007FCF0 *player = (Object_0007FCF0 *)data_0022FCE0->func_000128C0(target_id);
        if (player) {
            player->func_0007FCF0(1);
        }
        break;
    }
    case 2: {
        if (starting_050) {
            *record_058 = pad;
            count_054 = 1;
            record_058->count = count_054;
            starting_050 = 0;
        } else if (record_058->angle != pad.angle || record_058->length != pad.length ||
                   record_058->buttons != pad.buttons || record_058->count >= 0x7fff) {
            count_054++;
            record_058++;
            entry_8d0->size_28 += 8;
            *record_058 = pad;
        } else {
            record_058->count = (record_058->count & 0x7fff) + 1;
        }
        Object_0007FCF0 *player = (Object_0007FCF0 *)data_0022FCE0->func_000128C0(target_id);
        if (player) {
            player->func_0007FCF0(1);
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
