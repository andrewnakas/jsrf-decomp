/* sym: ??0Object_000C5B50@@QAE@PAUNode@@HI@Z = 0x000C5830 */
/* sym: ??0Object_000C1270@@QAE@XZ = 0x000C0E00 */
struct Node {
    char unknown_00[0x44];
};

struct Game {
    int func_000128E0(int first, int last);
};

extern Game *data_0022FCE0;

struct Target_000C0880;
struct Message_000C0880;
struct Message_000C07B0;
struct Message_000C08F0;
struct Message_000C0980;
struct Target_000C0A20 {
    char unknown_00[0x98];
    int timer;
    char unknown_9c[8];
    unsigned int flags;
};
struct Message_000C0A20 {
    char unknown_00[0xc];
    int value;
};

struct Object_000C5B50 : Node {
    Object_000C5B50(Node *owner, int id, unsigned int flags);

    char unknown_44[0x54];
    int count_98;
    int kind_9c;
    int value_a0;
    unsigned int flags_a4;
    char unknown_a8[0x10];
    int value_b8;
    char unknown_bc[0x10];
    int value_cc;
    char unknown_d0[0x10];
    int value_e0;
    int value_e4;
    char unknown_e8[4];
};

struct ListNode_000C0B30 {
    Object_000C5B50 *object;
    ListNode_000C0B30 *next;
};

struct Object_000C1270 {
    Object_000C1270();

    int unknown_00;
    ListNode_000C0B30 *lists[0x1b6];
};

extern Object_000C1270 *data_00257CE4;

struct Desc_000C0B30 {
    int kind;
    int value_04;
    int value_08;
    int unknown_0c;
    void *data_10;
};

typedef void (*Factory_000C0B30)(Object_000C5B50 *object, Desc_000C0B30 *desc);
extern Factory_000C0B30 data_00215D68[28];

struct Object_000C0A20 {
    char unknown_00[0x48];
    int totalCount;

    void func_000C07B0(Object_000C5B50 *target, Message_000C07B0 *message);
    void func_000C0880(Target_000C0880 *target, Message_000C0880 *message);
    void func_000C08F0(Object_000C5B50 *target, Message_000C08F0 *message);
    void func_000C0980(Object_000C5B50 *target, Message_000C0980 *message);
    void func_000C0A20(Target_000C0A20 *target, Message_000C0A20 *message);
    void func_000C0A60(Target_000C0A20 *target, Message_000C0A20 *message);
    int func_000C0B30(Node *parent, Desc_000C0B30 *desc, int flag);
};

// Spawns an Object_000C5B50 for `desc`, creates data_00257CE4 if absent, initializes it by kind, registers it in
// data_00257CE4's per-kind list, invokes the factory in data_00215D68[kind], and returns its node ID (or -1).
int Object_000C0A20::func_000C0B30(Node *parent, Desc_000C0B30 *desc, int flag)
{
    if (!data_00215D68[desc->kind]) {
        return -1;
    }
    if (!desc->data_10) {
        return -1;
    }
    int id = data_0022FCE0->func_000128E0(0x12b2, 0x13b2);
    Object_000C5B50 *object = new Object_000C5B50(parent, id, 0);
    if (!data_00257CE4) {
        data_00257CE4 = new Object_000C1270;
    }

    object->value_e0 = 0;
    object->value_e4 = 0;
    object->flags_a4 = 0x101;
    object->kind_9c = desc->kind;
    object->value_a0 = desc->value_04;
    object->value_cc = desc->value_08;
    object->value_b8 = -1;
    if (flag) {
        object->flags_a4 = 0x4101;
    }

    switch (desc->kind) {
    case 2:
    case 6:
    case 7:
    case 8:
    case 9:
    case 11:
        func_000C0880((Target_000C0880 *)object, (Message_000C0880 *)desc);
        break;
    case 1:
        func_000C08F0(object, (Message_000C08F0 *)desc);
        break;
    case 10:
    case 12:
        func_000C0980(object, (Message_000C0980 *)desc);
        break;
    case 13:
    case 15:
    case 16:
    case 18:
    case 19:
    case 22:
    case 24:
    case 25:
    case 27:
        func_000C0A20((Target_000C0A20 *)object, (Message_000C0A20 *)desc);
        break;
    case 17:
    case 20:
    case 21:
    case 23:
    case 26:
        func_000C0A60((Target_000C0A20 *)object, (Message_000C0A20 *)desc);
        break;
    default:
        func_000C07B0(object, (Message_000C07B0 *)desc);
        break;
    }

    totalCount += object->count_98;

    if ((unsigned int)object->kind_9c < 0x18) {
        ListNode_000C0B30 *node = data_00257CE4->lists[object->kind_9c];
        if (!node) {
            ListNode_000C0B30 *entry = new ListNode_000C0B30;
            data_00257CE4->lists[object->kind_9c] = entry;
            entry->object = object;
            entry->next = 0;
        } else {
            while (node->next) {
                node = node->next;
            }
            ListNode_000C0B30 *entry = new ListNode_000C0B30;
            node->next = entry;
            entry->object = object;
            entry->next = 0;
        }
    } else {
        data_00257CE4->lists[object->kind_9c] = 0;
    }

    if (data_00215D68[object->kind_9c]) {
        data_00215D68[object->kind_9c](object, desc);
    }

    return id;
}

void Object_000C0A20::func_000C0A20(Target_000C0A20 *target, Message_000C0A20 *message)
{
    target->timer = message->value;
    if (target->timer <= 0) {
        target->timer = 0;
        target->flags |= 0x2020;
    }
}

void Object_000C0A20::func_000C0A60(Target_000C0A20 *target, Message_000C0A20 *)
{
    target->timer = 0;
    target->flags |= 0x2020;
}
