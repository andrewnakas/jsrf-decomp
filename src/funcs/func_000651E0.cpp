/* sym: ??0Object_00062390@@QAE@PAUNode@@HIPAUDesc_00060A40@@1H@Z = 0x00060CB0 */
/* const: 0x200000 */
extern "C" void *memset(void *destination, int value, unsigned int size);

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
    int func_000651E0(int kind, void *position, Vector3 *direction);
};

// Spawns an Object_00062390 of `kind` at `position` facing `direction` (defaulting to (0,0,0) and (0,1,0)), recursively
// spawning its chained desc->next child, and returns its key (or -1 if invalid or exceeding the 0x200000 budget).
int Object_000607B0::func_000651E0(int kind, void *position, Vector3 *direction)
{
    Desc_00060A40 *desc = data_001FA1F0[kind].desc;
    Desc_00060A40 *second = data_001FA1F0[kind].second;
    if (kind >= 0x84) {
        return -1;
    }
    if (!desc) {
        return -1;
    }
    if (kind == 6 && !(func_0004EA70() & 0x80)) {
        return -1;
    }
    int size = func_00060A40(desc);
    if (data_00251DC0 + size > 0x200000) {
        return -1;
    }
    if (kind == 7) {
        kind = 9;
    }
    Object_00062390 *entry = new Object_00062390(this, -1, 0x1000, desc, second, size);
    entry->unknown_1524 = kind;
    if (position) {
        entry->position = *(Vector3 *)position;
    } else {
        memset(&entry->position, 0, sizeof(Vector3));
    }
    if (direction) {
        entry->direction = *direction;
        func_0014C410(&entry->direction, &entry->direction);
    } else {
        memset(&entry->direction, 0, sizeof(Vector3));
        entry->direction.y = 1.0f;
    }
    entry->unknown_1528 = data_001FA1F0[kind].unknown_10;
    if (data_001FA1F0[kind].flags & 1) {
        entry->unknown_152c = 1;
    }
    if (data_001FA1F0[kind].flags & 2) {
        entry->unknown_1530 = 1;
    }
    if (desc->next) {
        if (!second) {
            entry->child = func_00062030(kind, 0, desc->next, 0, (Vector3 *)position, direction);
        } else {
            entry->child = func_00062030(kind, 0, desc->next, second->next, (Vector3 *)position, direction);
        }
    }
    return entry->key;
}
