/* sym: ??0Object_00062390@@QAE@PAUNode@@HIPAUDesc_00060A40@@1H@Z = 0x00060CB0 */
/* const: 0x200000 */
struct Vector3 {
    float x;
    float y;
    float z;
};

int func_0004EA70();
void __fastcall func_0014C410(Vector3 *out, const Vector3 *in);

struct Desc_00060A40 {
    char unknown_000[0x668];
    Desc_00060A40 *next;
};

struct Entry_001FA1F0 {
    Desc_00060A40 *desc;
    Desc_00060A40 *second;
    char unknown_08[0x8];
    int unknown_10;
    unsigned char flags;
    char unknown_15[0x13];
};

extern Entry_001FA1F0 data_001FA1F0[];
extern unsigned int data_00251DC0;

struct Node {
    Node(Node *owner, int id, unsigned int flags);
    virtual ~Node();

    char unknown_04[0x40];
};

struct Object_00062390 : Node {
    Object_00062390(Node *owner, int id, unsigned int flags, Desc_00060A40 *desc, Desc_00060A40 *second, int size);

    char unknown_044[0x12c];
    int key;
    int child;
    char unknown_178[0x104];
    Vector3 position;
    Vector3 direction;
    char unknown_294[0x1290];
    int unknown_1524;
    int unknown_1528;
    int unknown_152c;
    int unknown_1530;
    char unknown_1534[0x24];
};

struct Object_000607B0 : Node {
    int func_00060A40(Desc_00060A40 *desc);
    int func_00062030(int kind, Node *owner, Desc_00060A40 *desc, Desc_00060A40 *second, Vector3 *position, Vector3 *direction);
};

int Object_000607B0::func_00062030(int kind, Node *owner, Desc_00060A40 *desc, Desc_00060A40 *second, Vector3 *position, Vector3 *direction)
{
    if (kind == 6) {
        if (!(func_0004EA70() & 0x80)) {
            return -1;
        }
    } else if (kind == 7) {
        kind = 9;
    }
    int size = func_00060A40(desc);
    if (data_00251DC0 + size > 0x200000) {
        return -1;
    }
    Object_00062390 *entry = owner
        ? new Object_00062390(owner, -1, 0x1000, desc, second, size)
        : new Object_00062390(this, -1, 0x1000, desc, second, size);
    entry->unknown_1524 = kind;
    if (position) {
        entry->position.x = position->x;
        entry->position.y = position->y;
        entry->position.z = position->z;
    }
    if (direction) {
        entry->direction.x = direction->x;
        entry->direction.y = direction->y;
        entry->direction.z = direction->z;
        func_0014C410(&entry->direction, &entry->direction);
    }
    entry->unknown_1528 = data_001FA1F0[kind].unknown_10;
    if (data_001FA1F0[kind].flags & 1) {
        entry->unknown_152c = 1;
    }
    if (data_001FA1F0[kind].flags & 2) {
        entry->unknown_1530 = 1;
    }
    if (desc->next) {
        if (owner) {
            if (!second) {
                entry->child = func_00062030(kind, owner, desc->next, 0, position, direction);
            } else {
                entry->child = func_00062030(kind, owner, desc->next, second->next, position, direction);
            }
        } else {
            if (!second) {
                entry->child = func_00062030(kind, this, desc->next, 0, position, direction);
            } else {
                entry->child = func_00062030(kind, this, desc->next, second->next, position, direction);
            }
        }
    }
    return entry->key;
}
