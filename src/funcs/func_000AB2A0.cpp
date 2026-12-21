/* sym: ??0Node@@QAE@PAU0@HI@Z = 0x00012100 */
/* sym: ??0Object_000AB670@@QAE@PAUNode@@HIPAUParams_000BAC60@@I@Z = 0x000AB2A0 */
/* sym: ??1Object_000AB670@@UAE@XZ = 0x000AB670 */
/* sym: ??1Node@@UAE@XZ = 0x00011000 */
/* sym: ?func_00011C90@Object_000AB670@@UAEXXZ = 0x000AB740 */
/* sym: ?func_00011C90_1@Object_000AB670@@UAEXXZ = 0x000AC0B0 */
/* sym: ?func_00011C80@Object_000AB670@@UAEXH@Z = 0x000AC950 */
/* sym: ?func_00011C90_2@Object_000AB670@@UAEXXZ = 0x000AECC0 */
/* sym: ?func_00011C90_3@Object_000AB670@@UAEXXZ = 0x000AEE80 */
/* sym: ?func_00011C80_1@Object_000AB670@@UAEXH@Z = 0x000AE660 */
/* sym: ?func_00011C80_3@Object_000AB670@@UAEXH@Z = 0x000B3DE0 */
/* sym: ?func_00011C80_4@Object_000AB670@@UAEXH@Z = 0x000B3DE0 */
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

// What func_000BA290 is given for the extra child: a placement and the kind it is made as.
struct Spawn_000AB2A0 {
    Params_000BAC60 placement;
    int kind;
    int unknown_2c;
};

// The shape a model points at; its radius is at 0x60.
struct Shape_000AB2A0 {
    char unknown_00[0x60];
    float radius;
};

// A model from func_00025700 (6, bank, 2, key).
struct Model_000AB2A0 {
    int unknown_00[2];
    Shape_000AB2A0 *shape;
};

// A 0x30-byte model entry (bank 6, table 5 of group 2): a model key, flags (bit 31 picks the block radius) and a
// radius.
struct Entry_000AB2A0 {
    int model;
    char unknown_04[0x18];
    unsigned int flags;
    char unknown_20[0xc];
    float radius;
};

// The 0x24-byte block each item keeps at 0x1b8.
struct Block_000AB2A0 {
    char unknown_00[0xc];
    float radius;
    char unknown_10[0xc];
    int kind;
    int unknown_20;
};

// One placed copy (0x1d0 bytes).
struct Item_000AB2A0 {
    int unknown_00[3];
    int unknown_0c;
    int unknown_10;
    int unknown_14;
    Params_000BAC60 placement;
    Entry_000AB2A0 entry;
    int unknown_70;
    int unknown_74;
    Model_000AB2A0 *model;
    int unknown_7c[3];
    int unknown_88[3];
    int unknown_94[3];
    char unknown_a0[0x18];
    int unknown_b8[3];
    char unknown_c4[8];
    int unknown_cc;
    int unknown_d0;
    int unknown_d4;
    char unknown_d8[0xc];
    int bank;
    int unknown_e8;
    float radius;
    int alpha;
    char unknown_f4[0x48];
    int id;
    char unknown_140[0x78];
    Block_000AB2A0 *buffer;
    int unknown_1bc;
    char unknown_1c0[0x10];
};

struct Node {
    Node(Node *owner, int id, unsigned int flags);
    virtual ~Node();
    virtual void func_00011C90();
    virtual void func_00011C90_1();
    virtual void func_00011C80(int argument);
    virtual void func_00011C90_2();
    virtual void func_00011C90_3();
    virtual void func_00011C80_1(int argument);
    virtual void func_00011C90_4();
    virtual void func_00011C90_5();
    virtual void func_00011C80_2(int argument);
    virtual void func_00011C90_6();
    virtual void func_00011C90_7();
    virtual void func_00011C80_3(int argument);
    virtual void func_00011C90_8();
    virtual void func_00011C90_9();
    virtual void func_00011C80_4(int argument);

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
    void *func_000128C0(int id);
};

extern Game *data_0022FCE0;

extern "C" void *memset(void *, int, unsigned int);

void *func_00025700(unsigned int index, int first, int second, int third);
int func_000BA290(Node *owner, unsigned int kind, Params_000BAC60 *placements, unsigned int count);

// One of 17 direct children of Node that share slots 4, 5, 6, 12 and 15 (table 0x1CD6A0).
struct Object_000AB670 : Node {
    Object_000AB670(Node *owner, int id, unsigned int flags, Params_000BAC60 *placements, unsigned int count);
    virtual ~Object_000AB670();
    virtual void func_00011C90();
    virtual void func_00011C90_1();
    virtual void func_00011C80(int argument);
    virtual void func_00011C90_2();
    virtual void func_00011C90_3();
    virtual void func_00011C80_1(int argument);
    virtual void func_00011C80_3(int argument);
    virtual void func_00011C80_4(int argument);

    char unknown_040[4];
    Item_000AB2A0 *entries;
    unsigned int count;
};

// Makes one cleared item for each of `count` placements and fills it from the placement and its bank-6 model entry,
// with its model, the model's radius and its block (radius: the entry's, or 1.5 times the model's when bit 31
// of the entry's flags is set). Models 0x43E and 0xC71 also get a kind-7 child (func_000BA290, model 0x12
// or 0x822, raised by 5.5656) when node 0xEB exists. With no placements or no memory for the items the node
// leaves the draw links.
Object_000AB670::Object_000AB670(Node *owner, int id, unsigned int flags, Params_000BAC60 *placements,
                                 unsigned int count)
    : Node(owner, id, flags)
{
    // FAKEMATCH: the first exit runs through a flag (as in func_000A87E0). With it the unrolled j loop puts the
    // item base first in its five addresses as retail (0xAB43A `mov [edi+ecx-0xc], esi` through 0xAB461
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
    entries = 0;
    entries = (Item_000AB2A0 *)operator new(count * sizeof(Item_000AB2A0));
    if (!entries) {
        func_00011BE0(this);
        func_00011C20(child);
        return;
    }
    memset(entries, 0, count * sizeof(Item_000AB2A0));
    for (unsigned int i = 0; i < count; i++) {
        entries[i].placement = placements[i];
        unsigned int group = placements[i].model >> 10;
        if (group < 5) {
            entries[i].bank = group + 1;
        } else {
            entries[i].bank = 0;
        }
        unsigned int index = placements[i].model - (group << 10);
        Entry_000AB2A0 *models = (Entry_000AB2A0 *)func_00025700(6, entries[i].bank, 5, 2);
        entries[i].entry = models[index];
        entries[i].unknown_0c = 0;
        entries[i].unknown_14 = 1;
        entries[i].unknown_10 = 1;
        entries[i].model = 0;
        entries[i].buffer = 0;
        entries[i].unknown_70 = -1;
        entries[i].unknown_74 = 0;
        entries[i].unknown_d4 = -1;
        for (int j = 0; j < 3; j++) {
            entries[i].unknown_88[j] = 0;
            entries[i].unknown_94[j] = 0x3f800000;
        }
        entries[i].unknown_7c[0] = 0;
        entries[i].unknown_7c[1] = 0;
        entries[i].unknown_7c[2] = 0;
        entries[i].unknown_cc = 0;
        entries[i].unknown_b8[0] = 0;
        entries[i].unknown_b8[1] = 0;
        entries[i].unknown_b8[2] = 0;
        entries[i].unknown_00[2] = 0;
        entries[i].unknown_00[1] = 0;
        entries[i].unknown_00[0] = 0;
        entries[i].alpha = 0xff;
        entries[i].radius = 0;
        entries[i].unknown_e8 = -1;
        entries[i].id = 0;
        entries[i].model = (Model_000AB2A0 *)func_00025700(6, entries[i].bank, 2, entries[i].entry.model);
        if (entries[i].model) {
            entries[i].radius = entries[i].model->shape->radius;
        }
        entries[i].buffer = new Block_000AB2A0;
        entries[i].buffer->kind = 3;
        entries[i].buffer->unknown_20 = 0;
        if (entries[i].entry.flags & 0x80000000) {
            entries[i].buffer->radius = entries[i].radius * 1.5f;
        } else {
            entries[i].buffer->radius = entries[i].entry.radius;
        }
        entries[i].unknown_1bc = 1;
        void *node = data_0022FCE0->func_000128C0(0xeb);
        if (entries[i].entry.model == 0x43e || entries[i].entry.model == 0xc71) {
            Spawn_000AB2A0 spawn;
            spawn.placement = entries[i].placement;
            spawn.placement.position.y += 5.5656f;
            spawn.placement.model = entries[i].entry.model == 0x43e ? 0x12 : 0x822;
            spawn.kind = 7;
            if (node) {
                entries[i].id = func_000BA290(this, 7, &spawn.placement, 1);
            }
        }
    }
}
