/* sym: ??0Object_000BC0C0@@QAE@PAUNode@@HIPAUParams_000BAC60@@I@Z = 0x000BBD10 */
/* sym: ??1Object_000BC0C0@@UAE@XZ = 0x000BC0C0 */
/* sym: ??0Node@@QAE@PAU0@HI@Z = 0x00012100 */
/* sym: ??1Node@@UAE@XZ = 0x00011000 */
/* sym: ?func_00011C90@Object_000BC0C0@@UAEXXZ = 0x000BCF40 */
/* sym: ?func_00011C90_1@Object_000BC0C0@@UAEXXZ = 0x000BC160 */
/* sym: ?func_00011C80@Object_000BC0C0@@UAEXH@Z = 0x000BC7E0 */
/* sym: ?func_00011C90_2@Object_000BC0C0@@UAEXXZ = 0x000AECC0 */
/* sym: ?func_00011C90_3@Object_000BC0C0@@UAEXXZ = 0x000AEE80 */
/* sym: ?func_00011C80_1@Object_000BC0C0@@UAEXH@Z = 0x000AE660 */
/* sym: ?func_00011C80_3@Object_000BC0C0@@UAEXH@Z = 0x000B3DE0 */
/* sym: ?func_00011C80_4@Object_000BC0C0@@UAEXH@Z = 0x000B3DE0 */
/* const: 0x200100 */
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
struct Shape_000BBD10 {
    char unknown_00[0x60];
    float radius;
};

// A model from func_00025700 (6, bank, 2, key).
struct Model_000BBD10 {
    int unknown_00[2];
    Shape_000BBD10 *shape;
};

// A 0x40-byte record (bank 6, table 5 of group 7); the model key at 0x4.
struct Data_000BBD10 {
    int unknown_00;
    unsigned int modelKey;
    int unknown_08[14];
};

// The 0x24-byte block kept at 0x1b8.
struct Block_000BBD10 {
    char unknown_00[0xc];
    float radius;
    char unknown_10[0xc];
    int kind;
    int unknown_20;
};

// One of the node's entries (0x1d0 bytes).
struct Entry_000BC0C0 {
    int used;
    int unknown_004;
    int unknown_008;
    int key;
    int value_010;
    int visible;
    int value_018;
    int dirty;
    Params_000BAC60 placement;
    Data_000BBD10 data;
    Model_000BBD10 *model;
    int bank;
    int unknown_090;
    int value_094;
    Vector3 position;
    int value_0a4;
    int angles[3];
    float scale[3];
    char unknown_0c0[0x18];
    int unknown_0d8;
    int unknown_0dc;
    int unknown_0e0;
    char unknown_0e4[0xc];
    float radius;
    int alpha;
    char unknown_0f8[0xc0];
    Block_000BBD10 *block;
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

void *__cdecl operator new(unsigned int size);

extern "C" void *memset(void *destination, int value, unsigned int size);

void *func_00025700(unsigned int index, int first, int second, int third);
int func_000BA890(unsigned int key);

// One of 17 direct children of Node that share slots 4, 5, 6, 12 and 15 (table 0x1CDAA0).
struct Object_000BC0C0 : Node {
    Object_000BC0C0(Node *owner, int id, unsigned int flags, Params_000BAC60 *placements, unsigned int count);
    virtual ~Object_000BC0C0();
    virtual void func_00011C90();
    virtual void func_00011C90_1();
    virtual void func_00011C80(int argument);
    virtual void func_00011C90_2();
    virtual void func_00011C90_3();
    virtual void func_00011C80_1(int argument);
    virtual void func_00011C80_3(int argument);
    virtual void func_00011C80_4(int argument);

    char unknown_040[4];
    Entry_000BC0C0 *entries;
    unsigned int count;
};

// Makes an entry per placement: with flag 8, a placement whose model func_000BA890 accepts gets a node of its own
// (flags 0x200100) instead; otherwise the entry copies the placement and its bank-6 record (table 5 of group 7),
// keeps the placement's position, angles and scale, finds its model (radius = the shape's radius times the scale's
// x) and makes its 0x24-byte block.
Object_000BC0C0::Object_000BC0C0(Node *owner, int id, unsigned int flags, Params_000BAC60 *placements,
                                 unsigned int count)
    : Node(owner, id, flags)
{
    if (!placements) {
        func_00011BE0(this);
        func_00011C20(child);
        return;
    }
    this->count = count;
    // FAKEMATCH: a one-use size local, declared before the zero store. Retail keeps the size (imul edi, edi,
    // 0x1d0 at 0xBBD79) in edi across the allocation for the memset (0xBBDAF), and its loop puts the entry base
    // first in every [ebx+reg] address (0xBBDF3 `lea edi, [ebx+eax+0x20]` through 0xBC06A); without the local
    // ours swaps base and index in all of them.
    long argument = count * sizeof(Entry_000BC0C0);
    entries = 0; // retail stores the zero at 0xBBD83 and the allocation at 0xBBD92
    entries = (Entry_000BC0C0 *)operator new(count * sizeof(Entry_000BC0C0));
    if (!entries) {
        func_00011BE0(this);
        func_00011C20(child);
        return;
    }
    memset(entries, 0, argument);
    for (unsigned int i = 0; i < count; i++) {
        entries[i].placement = placements[i];
        unsigned int group = placements[i].model >> 10;
        if (group < 5) {
            entries[i].bank = group + 1;
        } else {
            entries[i].bank = 0;
        }
        unsigned int index = placements[i].model - (group << 10);
        Data_000BBD10 *records = (Data_000BBD10 *)func_00025700(6, entries[i].bank, 5, 7);
        entries[i].data = records[index];
        if ((flags & 8) && func_000BA890(entries[i].data.modelKey)) {
            entries[i].used = 0;
            new Object_000BC0C0(this, -1, 0x200100, &placements[i], 1);
            continue;
        }
        entries[i].used = 1;
        entries[i].visible = 0;
        entries[i].value_018 = 1;
        entries[i].dirty = 1;
        entries[i].model = 0;
        entries[i].block = 0;
        entries[i].key = -1;
        entries[i].value_010 = 0;
        for (int j = 0; j < 3; j++) {
            entries[i].angles[j] = entries[i].placement.angles[j];
            entries[i].scale[j] = (&entries[i].placement.scale.x)[j];
        }
        entries[i].position.x = entries[i].placement.position.x;
        entries[i].position.y = entries[i].placement.position.y;
        entries[i].position.z = entries[i].placement.position.z;
        entries[i].unknown_0d8 = 0;
        entries[i].unknown_0dc = 0;
        entries[i].unknown_0e0 = 0;
        entries[i].value_0a4 = 0;
        entries[i].unknown_090 = -1;
        entries[i].unknown_008 = 0;
        entries[i].unknown_004 = 0;
        entries[i].value_094 = 0;
        entries[i].alpha = 0xff;
        entries[i].radius = 0;
        entries[i].model = (Model_000BBD10 *)func_00025700(6, entries[i].bank, 2, entries[i].data.modelKey);
        if (entries[i].model) {
            entries[i].radius = entries[i].model->shape->radius * entries[i].placement.scale.x;
        }
        entries[i].block = new Block_000BBD10;
        entries[i].block->kind = 3;
        entries[i].block->unknown_20 = 0;
        entries[i].block->radius = entries[i].radius;
        entries[i].unknown_1bc = 1;
    }
}
