/* sym: ??0Object_000A8B50@@QAE@PAUNode@@HIPAUParams_000BAC60@@I@Z = 0x000A87E0 */
/* sym: ??1Object_000A8B50@@UAE@XZ = 0x000A8B50 */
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
struct Shape_000A87E0 {
    char unknown_00[0x60];
    float radius;
};

// A model from func_00025700 (6, bank, 2, key).
struct Model_000A87E0 {
    int unknown_00[2];
    Shape_000A87E0 *shape;
    int unknown_0c;
    int kind;
    char unknown_14[0x10];
    unsigned int flags;
};

// A 0x40-byte model entry (bank 6, table 5 of group 0): a model key, a frame key (table 4) and a radius.
struct Entry_000A87E0 {
    int model;
    int unknown_04;
    int frame;
    int unknown_0c[6];
    float radius;
    int unknown_28[6];
};

// The 0x24-byte block each item keeps at 0x1a4.
struct Block_000A87E0 {
    char unknown_00[0xc];
    float radius;
    char unknown_10[0xc];
    int kind;
    int unknown_20;
};

// Rotation and scale.
struct Transform_000A87E0 {
    int rotation[3];
    float scale[3];
};

// One placed copy (0x1cc bytes).
struct Item_000A87E0 {
    int unknown_00[3];
    int unknown_0c;
    int unknown_10;
    int unknown_14;
    int bank;
    int unknown_1c;
    Params_000BAC60 placement;
    Entry_000A87E0 entry;
    int unknown_88;
    int unknown_8c;
    Model_000A87E0 *model;
    int unknown_94[3];
    Transform_000A87E0 transform;
    char unknown_b8[0x18];
    int unknown_d0[3];
    float radius;
    int alpha;
    char unknown_e4[0xc0];
    Block_000A87E0 *buffer;
    int unknown_1a8;
    char unknown_1ac[0x10];
    void *frame;
    int handles[2];
    int unknown_1c8;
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

struct Object_00016200 {
    int func_0001D950(void *frame, int value);
};

extern Object_00016200 data_0022FCE8;

void *func_00025700(unsigned int index, int first, int second, int third);

// One of 17 direct children of Node that share slots 4, 5, 6, 12 and 15 (table 0x1CD608).
struct Object_000A8B50 : Node {
    Object_000A8B50(Node *owner, int id, unsigned int flags, Params_000BAC60 *placements, unsigned int count);
    virtual ~Object_000A8B50();

    int unknown_40;
    Item_000A87E0 *items;
    unsigned int count;
};

// Makes one cleared item for each of `count` placements and fills it from the placement and its bank-6 model entry,
// with its model, the entry's radius times the placement's x scale, its block and, when the entry has one, its frame
// (table 4) registered with data_0022FCE8; with no placements, no memory for the items or an item without a model the
// node leaves the draw links.
Object_000A8B50::Object_000A8B50(Node *owner, int id, unsigned int flags, Params_000BAC60 *placements,
                                 unsigned int count)
    : Node(owner, id, flags)
{
    // FAKEMATCH: the first exit runs through a flag. With it the unrolled j loop puts the item base first in its
    // five addresses as retail (0xA8966 `mov [edi+edx-0xc], esi` through 0xA898D `mov [edi+ecx+8], eax`); with a
    // plain `return` ours swaps base and index in all five.
    int found = 0;
    if (!placements) {
        func_00011BE0(this);
        func_00011C20(child);
        found = 1;
    }
    if (found)
        return;
    this->count = count;
    items = 0; // retail stores the zero at 0xA8852 and the allocation at 0xA8861
    items = (Item_000A87E0 *)operator new(count * sizeof(Item_000A87E0));
    if (!items) {
        func_00011BE0(this);
        func_00011C20(child);
        return;
    }
    memset(items, 0, count * sizeof(Item_000A87E0));
    for (unsigned int i = 0; i < count; i++) {
        items[i].placement = placements[i];
        unsigned int group = placements[i].model >> 10;
        if (group < 5) {
            items[i].bank = group + 1;
        } else {
            items[i].bank = 0;
        }
        unsigned int index = placements[i].model - (group << 10);
        Entry_000A87E0 *entries = (Entry_000A87E0 *)func_00025700(6, items[i].bank, 5, 0);
        items[i].entry = entries[index];
        items[i].model = 0;
        items[i].buffer = 0;
        items[i].unknown_88 = -1;
        items[i].unknown_8c = 0;
        items[i].unknown_0c = 0;
        items[i].unknown_10 = 1;
        items[i].unknown_14 = 1;
        items[i].unknown_1c = -1;
        for (int j = 0; j < 3; j++) {
            items[i].transform.rotation[j] = 0;
            items[i].transform.scale[j] = 1.0f;
        }
        items[i].unknown_94[0] = 0;
        items[i].unknown_94[1] = 0;
        items[i].unknown_94[2] = 0;
        items[i].unknown_d0[0] = 0;
        items[i].unknown_d0[1] = 0;
        items[i].unknown_d0[2] = 0;
        items[i].unknown_00[2] = 0;
        items[i].unknown_00[1] = 0;
        items[i].unknown_00[0] = 0;
        items[i].alpha = 0xff;
        items[i].radius = 0;
        items[i].model = (Model_000A87E0 *)func_00025700(6, items[i].bank, 2, items[i].entry.model);
        if (!items[i].model) {
            func_00011BE0(this);
            func_00011C20(child);
            return;
        }
        items[i].radius = items[i].entry.radius * items[i].placement.scale.x;
        items[i].buffer = new Block_000A87E0;
        items[i].buffer->kind = 3;
        items[i].buffer->unknown_20 = 0;
        items[i].buffer->radius = items[i].radius;
        items[i].unknown_1a8 = 1;
        if (items[i].entry.frame != -1) {
            items[i].frame = func_00025700(6, items[i].bank, 4, items[i].entry.frame);
            items[i].handles[0] = data_0022FCE8.func_0001D950(items[i].frame, -1);
            items[i].handles[1] = items[i].handles[0];
        }
    }
}
