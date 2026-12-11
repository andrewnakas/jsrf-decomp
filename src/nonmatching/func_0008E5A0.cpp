/* fuzzy: 84.7 */
/* sym: ??0Object_00097350@@QAE@PAUNode@@HIHH@Z = 0x00097190 */
struct Node {
    virtual ~Node();

    char unknown_04[0x3c];
};

struct Object_00097350 : Node {
    Object_00097350(Node *owner, int id, unsigned int flags, int kind, int point);
    char unknown_40[0x10];
};

struct Game {
    void *func_000128C0(int id);
};

extern Game *data_0022FCE0;

// What func_000128C0 returns for the player's id at 0xc98: its id at 0x23c.
struct Object_0008E5A0 {
    char unknown_000[0x23c];
    unsigned int id;
};

struct Item_000436D0 {
    char unknown_00[0xc];
    unsigned int index;
};

struct Object_000436D0 {
    Item_000436D0 *func_000436D0(int key);
};

// The list at 0x1F9138.
struct Object_00043700 : Object_000436D0 {
};

extern Object_00043700 data_001F9138;

struct Object_00014A80 {
    int func_00014AA0(int index, int value);
};

extern Object_00014A80 data_001EB938;

void func_00044840(int value);
void func_00042AA0(Node *owner, unsigned int index);
int func_0003BE90(int first, int second, int index);
void func_00106E50(unsigned int id, unsigned int kind, int first, int second, int third);
void func_00107200(unsigned int id, int mode);
void func_001071C0(unsigned int id, int first, int second, int third);

// An entry of the player's list at +0x258: its kind, value (+0x4) and the next entry (+0x38).
struct Target_0008E380 {
    int kind;
    int value;
    char unknown_08[0x30];
    Target_0008E380 *next;
};

// The player's tuning at 0x2a0: a step at 0x11c.
struct Stats_0008E5A0 {
    char unknown_000[0x11c];
    int step;
};

// The player.
struct Object_000A1C50 : Node {
    char unknown_040[0xd8];
    int value_118;
    int value_11c;
    char unknown_120[0x138];
    Target_0008E380 *targets;
    char unknown_25c[0x44];
    Stats_0008E5A0 *stats;
    char unknown_2a4[0x794];
    int value_a38;
    int value_a3c;
    char unknown_a40[0x20];
    int value_a60;
    char unknown_a64[0x1a0];
    int value_c04;
    char unknown_c08[0x90];
    int id_c98;
    int value_c9c;
    int value_ca0;
    char unknown_ca4[0x1ac];
    int value_e50;
    char unknown_e54[0x144];
    int value_f98;
    int limit_f9c;
    int value_fa0;
    int limit_fa4;
    char unknown_fa8[0xc];
    int value_fb4;
    char unknown_fb8[0x110];
    int value_10c8;

    unsigned int func_0007F9B0(unsigned int range);
    int func_0008ABE0(Target_0008E380 *target);
    int func_0008AE00();
    void func_0009BF10();
    int func_000A0320();
    void func_000A23F0();
    void func_000A2350();
    void func_000A2450();
    void func_000A2470();
    void func_0008E5A0();
};

// Handles the player's touched targets (list at +0x258) once per frame. Pickups (kinds 0xe / 0x10 / 0x12 / 0x14 /
// 0x18) are taken once per value (up to 20 different values): 0x12 an item of the list at 0x1F9138, 0x18
// func_00044840, the others raise a counter by the value's low byte (health, spray cans, ...) or, for 5, start the
// timed state at +0xc04. Kind 0x16 runs func_0003BE90 and kind 0xc a wall the player bumps: it picks the reaction
// motion (+0xa38 0x10a-0x10f) from func_0008ABE0's side and a random roll.
void Object_000A1C50::func_0008E5A0()
{
    int seen[20];
    unsigned int count = 0;
    for (Target_0008E380 *target = targets; target; target = target->next) {
        switch (target->kind) {
        case 0xe:
        case 0x10:
        case 0x12:
        case 0x14:
        case 0x18: {
            unsigned int i;
            for (i = 0; i < count; i++) {
                if (seen[i] == target->value) {
                    break;
                }
            }
            if (i < count) {
                break;
            }
            seen[count++] = target->value;
            switch (target->kind) {
            case 0x12: {
                    Item_000436D0 *item = data_001F9138.func_000436D0(target->value);
                    if (item) {
                        Object_0008E5A0 *object = (Object_0008E5A0 *)data_0022FCE0->func_000128C0(id_c98);
                        if (object) {
                            func_00106E50(object->id, 3, item->index, 0, 0);
                        }
                        func_00042AA0(this, item->index);
                        new Object_00097350(this, -1, 0, 0x16, 0xb);
                        func_0009BF10();
                    }
                break;
            }
            case 0x18:
                    func_00044840(target->value);
                    new Object_00097350(this, -1, 0, 0x16, 0xb);
                break;
            default:
                    switch (target->value & 0xff) {
                    case 0:
                        if (++value_fa0 >= limit_fa4) {
                            value_fa0 = limit_fa4;
                        }
                        func_000A2350();
                        break;
                    case 1:
                        if ((value_fa0 += 5) >= limit_fa4) {
                            value_fa0 = limit_fa4;
                        }
                        func_000A2350();
                        break;
                    case 2:
                    case 3:
                        if (value_f98 < limit_f9c) {
                            value_f98 += stats->step;
                            if (value_f98 > limit_f9c) {
                                value_f98 = limit_f9c;
                            }
                            new Object_00097350(this, -1, 0, 0x13, 0xb);
                            func_000A2450();
                        }
                        break;
                    case 5:
                        if (!value_c04) {
                            value_fb4 = -1;
                            Object_0008E5A0 *object = (Object_0008E5A0 *)data_0022FCE0->func_000128C0(id_c98);
                            if (object) {
                                func_00107200(object->id, 0);
                                value_c04 = 1;
                                func_001071C0(object->id, 0, 4, 0x41f00000);
                            } else {
                                value_c04 = 0;
                            }
                            value_fb4 = func_0008AE00();
                            value_a60 = 0x78;
                            func_000A23F0();
                            new Object_00097350(this, -1, 0, 0x16, 0xb);
                        }
                        break;
                    }
                break;
            }
            break;
        }
        case 0x16:
            if (func_0003BE90(value_c9c, value_ca0, target->value)) {
                func_000A2470();
                new Object_00097350(this, -1, 0, 0x16, 0xb);
            }
            break;
        case 0xc:
            if (data_001EB938.func_00014AA0(value_c9c, value_ca0)) {
                value_fb4 = 10;
                if (value_c04) {
                    Object_0008E5A0 *object = (Object_0008E5A0 *)data_0022FCE0->func_000128C0(id_c98);
                    if (object) {
                        func_00107200(object->id, 1);
                    }
                    value_c04 = 0;
                }
                if (target->value == 0 && value_e50 == 1) {
                    value_11c = 0xc6;
                    value_118 = 1;
                    value_a38 = 0x10f;
                    value_a3c = 0;
                    break;
                }
                if (target->value == 1) {
                    value_10c8 = 1;
                }
                switch (func_0008ABE0(target)) {
                case 1:
                case 4:
                case 7:
                case 10:
                    value_a38 = 0x10b;
                    value_a3c = 0;
                    break;
                case 2:
                case 5:
                case 8:
                case 11:
                    value_a38 = 0x10c;
                    value_a3c = 0;
                    break;
                default: {
                    unsigned int roll = func_0007F9B0(0x1e);
                    if (value_e50 == 1 && !func_000A0320() && roll < 20) {
                        value_118 = 1;
                        if (roll < 10) {
                            value_11c = 0xc4;
                            value_a38 = 0x10f;
                        } else {
                            value_11c = 0xc5;
                            value_a38 = 0x10f;
                        }
                    } else {
                        value_a38 = 0x10a;
                    }
                    value_a3c = 0;
                    break;
                }
                }
            }
            break;
        }
        if (count >= 20) {
            break;
        }
    }
}
