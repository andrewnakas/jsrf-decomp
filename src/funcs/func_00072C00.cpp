/* sym: ??0Object_000FBFD0@@QAE@PAUNode@@HIHPAHIH@Z = 0x000FBFD0 */
/* sym: ??0Object_0010F950@@QAE@PAUNode@@HIHH@Z = 0x0010F870 */
/* sym: ??0Object_0010FD30@@QAE@PAUNode@@HIHH@Z = 0x0010FD30 */
/* const: 0x200000 */
/* const: 0x100000 */
/* const: 0x80000 */
/* const: 0x40000 */
/* const: 0x20000 */
/* const: 0x10000 */
struct Game {
    void *func_000128C0(int id);
    int func_000128E0(int first, int last);
};
extern Game *data_0022FCE0;

void func_000F78C0(int value);
void func_000F78E0(float value);
struct Target_0010F4B0;
void func_0010F4B0(Target_0010F4B0 *target, int value);

struct Node {
    Node(Node *owner, int id, unsigned int flags);
    virtual ~Node();
    char unknown_04[0x24];
    Node *child;
    char unknown_2c[0x14];

    void func_00011BE0(Node *node);
    void func_00011C20(Node *node);
};

struct Object_000FBFD0 : Node {
    Object_000FBFD0(Node *owner, int id, unsigned int flags, int kind, int *result, unsigned int bits, int last);
    char unknown_40[0x6c];
};

struct Object_0010F950 : Node {
    Object_0010F950(Node *owner, int id, unsigned int flags, int value, int mode);
    char unknown_40[0x44];
};

struct Object_0010FD30 : Node {
    Object_0010FD30(Node *owner, int id, unsigned int flags, int kind, int mode);
    char unknown_040[0x1d8];
};

// The results screen (table 0x1CCB68).
struct Object_00073AD0 : Node {
    int unknown_40;
    int unknown_44;
    unsigned int flags_48;
    char unknown_4c[8];
    int result_54;
    char unknown_58[0x1c];
    int value_74;
    int value_78;
    int count_7c;
    int count_80;
    char unknown_84[0x10];
    int timer_94;
    char unknown_98[4];
    int id_9c;
    char unknown_a0[8];
    int id_a8;
    int id_ac;
    unsigned int flags_b0;

    int func_00072C00(int step);
    void func_00072BA0();
};

// Moves the results screen on from `step` to the next step its mode bits (0x48) ask for and returns it. Steps 0 and 1
// make the first Object_000FBFD0 (its kind picked from the mode bits), step 2 the next ones (3, 4); steps 5 to 10 set
// the tally bits at 0xb0 (5 also clears the top flag of node 0x9c); 11 and 12 replace node 0xa8 with an
// Object_0010F950, 13 and 14 node 0xac with an Object_0010FD30. With nothing left: 17 (func_00072BA0) when bit 15 is
// set, else 16 with the timer cleared.
int Object_00073AD0::func_00072C00(int step)
{
    int next = 0;
    int kind = 4;
    int angle = -1;
    switch (step) {
    case 0:
        if (flags_48 & 0x40000000) {
            next = 1;
            func_000F78C0(1);
            if (flags_48 & 0x80000000) {
                func_000F78E0(1.0f);
            } else {
                func_000F78E0(60.0f);
            }
            break;
        }
        if (flags_48 & 0x10000000) {
            kind = 7;
        } else if (flags_48 & 0x10000) {
            kind = 0;
            angle = 0xb4;
        } else if (flags_48 & 0x4000000) {
            kind = 0xd;
        } else if (flags_48 & 0x4000) {
            kind = 0xe;
        } else if (flags_48 & 0x80) {
            kind = 2;
        } else if (flags_48 & 0x40) {
            kind = 0xb;
        } else if (flags_48 & 0x20) {
            kind = 5;
        }
        new Object_000FBFD0(this, -1, 0x100, kind, &result_54, 0x14000000, angle);
        next = 2;
        break;
    case 1:
        if (flags_48 & 0x10000000) {
            kind = 7;
        } else if (flags_48 & 0x10000) {
            kind = 0;
            angle = 0xb4;
        } else if (flags_48 & 0x4000000) {
            kind = 0xd;
        } else if (flags_48 & 0x4000) {
            kind = 0xe;
        } else if (flags_48 & 0x80) {
            kind = 2;
        } else if (flags_48 & 0x40) {
            kind = 0xb;
        } else if (flags_48 & 0x20) {
            kind = 5;
        }
        new Object_000FBFD0(this, -1, 0x100, kind, &result_54, 0x14000000, angle);
        next = 2;
        break;
    case 2:
        if (flags_48 & 0x8000000) {
            new Object_000FBFD0(this, -1, 0x100, count_80 + 0xf, &result_54, 0x14000000, -1);
            next = 3;
        } else if (flags_48 & 0x2000000) {
            result_54 = 0;
            new Object_000FBFD0(this, -1, 0x100, count_7c + 0x27, &result_54, 0x14000000, -1);
            next = 4;
        } else if (flags_48 & 0x1000000) {
            flags_b0 |= 0x10000000;
            next = 5;
            func_0010F4B0((Target_0010F4B0 *)data_0022FCE0->func_000128C0(id_9c), 0);
        } else if (flags_48 & 0x400000) {
            flags_b0 |= 0x8000000;
            next = 6;
        } else if (flags_48 & 0x200000) {
            flags_b0 |= 0x4000000;
            next = 7;
        } else if (flags_48 & 0x100000) {
            flags_b0 |= 0x1000000;
            next = 8;
        } else if (flags_48 & 0x80000) {
            flags_b0 |= 0x2000000;
            next = 9;
        } else if (flags_48 & 0x40000) {
            flags_b0 |= 0x800000;
            next = 10;
        } else if (flags_48 & 0x400) {
            if (id_ac) {
                Node *node = (Node *)data_0022FCE0->func_000128C0(id_ac);
                if (node) {
                    node->func_00011BE0(node);
                    node->func_00011C20(node->child);
                }
            }
            id_ac = data_0022FCE0->func_000128E0(0x1208, 0x1288);
            new Object_0010FD30(this, id_ac, 0x300, 1, 0);
            next = 0xd;
        } else if (flags_48 & 0x200) {
            if (id_ac) {
                Node *node = (Node *)data_0022FCE0->func_000128C0(id_ac);
                if (node) {
                    node->func_00011BE0(node);
                    node->func_00011C20(node->child);
                }
            }
            id_ac = data_0022FCE0->func_000128E0(0x1208, 0x1288);
            new Object_0010FD30(this, id_ac, 0x300, 0, 0);
            next = 0xe;
        } else if (!(flags_48 & 0x8000)) {
            timer_94 = 0;
            next = 0x10;
        } else {
            next = 0x11;
            func_00072BA0();
        }
        break;
    case 4:
        if (flags_48 & 0x1000000) {
            flags_b0 |= 0x10000000;
            next = 5;
            func_0010F4B0((Target_0010F4B0 *)data_0022FCE0->func_000128C0(id_9c), 0);
        } else if (flags_48 & 0x400000) {
            flags_b0 |= 0x8000000;
            next = 6;
        } else if (flags_48 & 0x200000) {
            flags_b0 |= 0x4000000;
            next = 7;
        } else if (flags_48 & 0x100000) {
            flags_b0 |= 0x1000000;
            next = 8;
        } else if (flags_48 & 0x80000) {
            flags_b0 |= 0x2000000;
            next = 9;
        } else if (flags_48 & 0x40000) {
            flags_b0 |= 0x800000;
            next = 10;
        } else if (!(flags_48 & 0x8000)) {
            timer_94 = 0;
            next = 0x10;
        } else {
            next = 0x11;
            func_00072BA0();
        }
        break;
    case 5:
        if (flags_48 & 0x400000) {
            flags_b0 |= 0x8000000;
            next = 6;
        } else if (flags_48 & 0x200000) {
            flags_b0 |= 0x4000000;
            next = 7;
        } else if (flags_48 & 0x100000) {
            flags_b0 |= 0x1000000;
            next = 8;
        } else if (flags_48 & 0x80000) {
            flags_b0 |= 0x2000000;
            next = 9;
        } else if (flags_48 & 0x40000) {
            flags_b0 |= 0x800000;
            next = 10;
        } else if (flags_48 & 0x800000) {
            if (id_a8) {
                Node *node = (Node *)data_0022FCE0->func_000128C0(id_a8);
                if (node) {
                    node->func_00011BE0(node);
                    node->func_00011C20(node->child);
                }
            }
            id_a8 = data_0022FCE0->func_000128E0(0x1208, 0x1288);
            new Object_0010F950(this, id_a8, 0x300, value_78, 1);
            next = 0xb;
        } else if (!(flags_48 & 0x8000)) {
            timer_94 = 0;
            next = 0x10;
        } else {
            next = 0x11;
            func_00072BA0();
        }
        break;
    case 6:
        if (flags_48 & 0x200000) {
            flags_b0 |= 0x4000000;
            next = 7;
        } else if (flags_48 & 0x100000) {
            flags_b0 |= 0x1000000;
            next = 8;
        } else if (flags_48 & 0x80000) {
            flags_b0 |= 0x2000000;
            next = 9;
        } else if (flags_48 & 0x40000) {
            flags_b0 |= 0x800000;
            next = 10;
        } else if (!(flags_48 & 0x8000)) {
            timer_94 = 0;
            next = 0x10;
        } else {
            next = 0x11;
            func_00072BA0();
        }
        break;
    case 7:
        if (flags_48 & 0x100000) {
            flags_b0 |= 0x1000000;
            next = 8;
        } else if (flags_48 & 0x80000) {
            flags_b0 |= 0x2000000;
            next = 9;
        } else if (flags_48 & 0x40000) {
            flags_b0 |= 0x800000;
            next = 10;
        } else if (!(flags_48 & 0x8000)) {
            timer_94 = 0;
            next = 0x10;
        } else {
            next = 0x11;
            func_00072BA0();
        }
        break;
    case 8:
        if (flags_48 & 0x80000) {
            flags_b0 |= 0x2000000;
            next = 9;
        } else if (flags_48 & 0x40000) {
            flags_b0 |= 0x800000;
            next = 10;
        } else if (!(flags_48 & 0x8000)) {
            timer_94 = 0;
            next = 0x10;
        } else {
            next = 0x11;
            func_00072BA0();
        }
        break;
    case 9:
        if (flags_48 & 0x40000) {
            flags_b0 |= 0x800000;
            next = 10;
        } else if (!(flags_48 & 0x8000)) {
            timer_94 = 0;
            next = 0x10;
        } else {
            next = 0x11;
            func_00072BA0();
        }
        break;
    case 10:
        if (flags_48 & 0x20000) {
            if (id_a8) {
                Node *node = (Node *)data_0022FCE0->func_000128C0(id_a8);
                if (node) {
                    node->func_00011BE0(node);
                    node->func_00011C20(node->child);
                }
            }
            id_a8 = data_0022FCE0->func_000128E0(0x1208, 0x1288);
            new Object_0010F950(this, id_a8, 0x300, value_74, 1);
            next = 0xc;
        } else if (!(flags_48 & 0x8000)) {
            timer_94 = 0;
            next = 0x10;
        } else {
            next = 0x11;
            func_00072BA0();
        }
        break;
    case 3:
    case 15:
        if (!(flags_48 & 0x8000)) {
            timer_94 = 0;
            next = 0x10;
        } else {
            next = 0x11;
            func_00072BA0();
        }
        break;
    case 16:
        next = 0x12;
        break;
    }
    return next;
}
