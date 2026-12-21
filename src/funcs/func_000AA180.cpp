/* sym: ??0Object_000AA4B0@@QAE@PAUNode@@HIPAUParams_000BAC60@@I@Z = 0x000AA180 */
/* sym: ??1Object_000AA4B0@@UAE@XZ = 0x000AA4B0 */
/* sym: ??0Node@@QAE@PAU0@HI@Z = 0x00012100 */
/* sym: ??1Node@@UAE@XZ = 0x00011000 */
struct Vector3 {
    float x;
    float y;
    float z;
};

// Where func_000BAC60 places the object: position, angles, scale and a model code (bank << 10 | index).
struct Params_000BAC60 {
    Vector3 position;
    int angles[3];
    Vector3 scale;
    unsigned int model;
};

// The shape a model points at; its radius is at 0x60.
struct Shape_000AA180 {
    char unknown_00[0x60];
    float radius;
};

// A model from func_00025700 (6, bank, 2, key).
struct Model_000AA180 {
    int unknown_00[2];
    Shape_000AA180 *shape;
    int unknown_0c;
    int kind;
    char unknown_14[0x10];
    unsigned int flags;
};

// A 0x30-byte model entry (bank 6, table 5 of group 1): a model key and a radius.
struct Entry_000AA180 {
    int model;
    char unknown_04[0x28];
    float radius;
};

// The 0x24-byte block each item keeps at 0x1a4.
struct Block_000AA180 {
    char unknown_00[0xc];
    float radius;
    char unknown_10[0xc];
    int kind;
    int unknown_20;
};

// One placed copy (0x1bc bytes).
struct Item_000AA180 {
    int unknown_00[3];
    int unknown_0c;
    int unknown_10;
    Params_000BAC60 placement;
    Entry_000AA180 entry;
    int unknown_6c;
    int unknown_70;
    Model_000AA180 *model;
    int unknown_78;
    int unknown_7c;
    int bank;
    int unknown_84;
    int unknown_88[3];
    int unknown_94[3];
    float scale[3];
    char unknown_ac[0x18];
    int unknown_c4[3];
    char unknown_d0[0xc];
    float radius;
    int alpha;
    char unknown_e4[0xc0];
    Block_000AA180 *buffer;
    int unknown_1a8;
    char unknown_1ac[0x10];
};

struct Node {
    Node(Node *owner, int id, unsigned int flags);
    virtual ~Node();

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
    char unknown_34[0xc];

    void func_00011BE0(Node *node);
    void func_00011C20(Node *node);
};

extern "C" void *memset(void *, int, unsigned int);

void *func_00025700(unsigned int index, int first, int second, int third);

// One of 17 direct children of Node that share slots 4, 5, 6, 12 and 15 (table 0x1CD658).
struct Object_000AA4B0 : Node {
    Object_000AA4B0(Node *owner, int id, unsigned int flags, Params_000BAC60 *placements, unsigned int count);
    virtual ~Object_000AA4B0();

    int unknown_40;
    Item_000AA180 *items;
    unsigned int count;
};

// Makes one cleared item for each of `count` placements and fills it from the placement and its bank-6 model entry,
// with its model, the entry's radius (the model's when the entry's is not above zero) and its block; with no
// placements or no memory for the items the node leaves the draw links.
Object_000AA4B0::Object_000AA4B0(Node *owner, int id, unsigned int flags, Params_000BAC60 *placements,
                                 unsigned int count)
    : Node(owner, id, flags)
{
    // FAKEMATCH: the first exit runs through a flag (as in func_000A87E0). With it the unrolled j loop puts the
    // item base first in its five addresses as retail (0xAA308 `mov [edi+ecx-0xc], esi` through 0xAA32F
    // `mov [edi+edx+8], ecx`); with a plain `return` ours swaps base and index in all five.
    int found = 0;
    if (!placements) {
        func_00011BE0(this);
        func_00011C20(child);
        found = 1;
    }
    if (found)
        return;
    this->count = count;
    items = 0; // retail stores the zero at 0xAA1F2 and the allocation at 0xAA201
    items = (Item_000AA180 *)operator new(count * sizeof(Item_000AA180));
    if (!items) {
        func_00011BE0(this);
        func_00011C20(child);
        return;
    }
    memset(items, 0, count * sizeof(Item_000AA180));
    for (unsigned int i = 0; i < count; i++) {
        items[i].placement = placements[i];
        unsigned int group = placements[i].model >> 10;
        if (group < 5) {
            items[i].bank = group + 1;
        } else {
            items[i].bank = 0;
        }
        unsigned int index = placements[i].model - (group << 10);
        Entry_000AA180 *entries = (Entry_000AA180 *)func_00025700(6, items[i].bank, 5, 1);
        items[i].entry = entries[index];
        items[i].unknown_0c = 0;
        items[i].unknown_10 = 1;
        items[i].model = 0;
        items[i].buffer = 0;
        items[i].unknown_6c = -1;
        items[i].unknown_70 = 0;
        for (int j = 0; j < 3; j++) {
            items[i].unknown_94[j] = 0;
            items[i].unknown_94[j + 3] = 0x3f800000;
        }
        items[i].unknown_88[0] = 0;
        items[i].unknown_88[1] = 0;
        items[i].unknown_88[2] = 0;
        items[i].unknown_c4[0] = 0;
        items[i].unknown_c4[1] = 0;
        items[i].unknown_c4[2] = 0;
        items[i].unknown_00[2] = 0;
        items[i].unknown_00[1] = 0;
        items[i].unknown_00[0] = 0;
        items[i].alpha = 0xff;
        items[i].radius = 0;
        items[i].unknown_84 = -1;
        items[i].unknown_78 = -1;
        items[i].unknown_7c = -1;
        items[i].model = (Model_000AA180 *)func_00025700(6, items[i].bank, 2, items[i].entry.model);
        if (items[i].model) {
            if (items[i].entry.radius <= 0.0f) {
                items[i].radius = items[i].model->shape->radius;
            } else {
                items[i].radius = items[i].entry.radius;
            }
        }
        items[i].buffer = new Block_000AA180;
        items[i].buffer->kind = 3;
        items[i].buffer->unknown_20 = 0;
        items[i].buffer->radius = items[i].radius;
        items[i].unknown_1a8 = 1;
    }
}
