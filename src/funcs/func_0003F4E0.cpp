/* sym: ??0Object_0003F760@@QAE@PAUNode@@HIHHHH@Z = 0x0003F4E0 */
/* sym: ??1Object_0003F760@@UAE@XZ = 0x0003F760 */
/* sym: ??0Node@@QAE@PAU0@HI@Z = 0x00012100 */
/* sym: ??1Node@@UAE@XZ = 0x00011000 */
struct Vector3 {
    float x;
    float y;
    float z;
};

void *func_00025700(unsigned int index, int first, int second, int third);

// The shape an effect is made from: a position at +0x90 and a value at +0xa8.
struct Source_0003EE90 {
    char unknown_00[0x90];
    Vector3 position;
    char unknown_9c[0xc];
    int unknown_a8;
};

// One part of an effect entry (0xb8 bytes).
struct Part_0003EE90 {
    char unknown_00[0x90];
    float scale;
    char unknown_94[0x24];
};

// An effect entry: its parts (+0x94) and their count (+0x98), its key (+0x9c), three bits per part (+0xa4) and the
// next entry of its bucket (+0x104).
struct Entry_0003E720 {
    char unknown_00[0x94];
    Part_0003EE90 *parts;
    unsigned int count;
    int key;
    char unknown_a0[4];
    unsigned int slots;
    char unknown_a8[0x5c];
    Entry_0003E720 *next;
};

// The table at 0x2314B0: entries hashed by the low byte of their key (heads at +0x8).
struct Object_0003E750 {
    void *vtable;
    unsigned int count;
    Entry_0003E720 *buckets[0x100];

    int func_0003EE90(void *effect, int first, int second, int third, float scale, int kind, int owner, int fourth);

    Entry_0003E720 *find(int key)
    {
        int index = key & 0xff;
        for (Entry_0003E720 *entry = buckets[index]; entry; entry = entry->next) {
            if (entry->key == key)
                return entry;
        }
        return 0;
    }
};

extern Object_0003E750 data_002314B0;

// The list class at 0x1EFFB0.
struct Object_00039BE0 {
    int func_0003A340(unsigned int id, unsigned int entry, int field);
};

extern Object_00039BE0 data_001EFFB0;

struct Object_0006A960 {
    int func_0006AAA0(Vector3 *position, int index);
};

extern Object_0006A960 data_0020C6C0;

// What func_00025700 (0x1d, ...) gives: a kind at +0x8.
struct Item_0003F4E0 {
    char unknown_00[8];
    int kind;
};

// The other one: it gets a pointer to the node's +0x84 at +0x8.
struct Link_0003F4E0 {
    char unknown_00[8];
    int *flag;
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
    char unknown_34[0x10];
};

// The node class whose table is at 0x1CA558 (0x190 bytes).
struct Object_0003F760 : Node {
    Object_0003F760(Node *owner, int id, unsigned int flags, int a, int b, int c, int d);
    virtual ~Object_0003F760();

    int unknown_44;
    int unknown_48;
    int unknown_4c;
    int unknown_50;
    Source_0003EE90 *source;
    int key;
    int unknown_5c;
    int unknown_60;
    void *objects[7];
    int unknown_80;
    int unknown_84;
    void *unknown_88;
    Item_0003F4E0 *item;
    Link_0003F4E0 *link;
    char unknown_94[0xf0];
    int unknown_184;
    int unknown_188;
    int entry;
};

// Sets flags 0x84 and keeps its arguments (+0x44, +0x48, +0x5c and the shape `d` at +0x54); makes the effect entry of
// the shape (func_0003EE90 of 0x2314B0, key at +0x58), takes fields 0 and 1 of (b, c) from 0x1EFFB0, looks up the
// shape's position (func_0006AAA0 of 0x20C6C0), seven objects of group 0xb and two of group 0x1d (+0x8c, +0x90).
// When the first of those is there: sets +0x84, takes object 0x101, 0x100 or 1 of group 0xb by its kind and points
// the second one at +0x84. Then gives every part of the effect entry whose three bits are not 7 the scale 1.5 and
// clears +0x184; no entry (+0x18c) yet.
Object_0003F760::Object_0003F760(Node *owner, int id, unsigned int flags, int a, int b, int c, int d)
    : Node(owner, id, flags)
{
    this->flags |= 0x84;
    unknown_44 = a;
    unknown_48 = b;
    unknown_5c = c;
    source = (Source_0003EE90 *)d;
    unknown_60 = 0;
    key = data_002314B0.func_0003EE90((void *)d, b, c, 0, 0.0f, 0, -1, -1);
    unknown_4c = data_001EFFB0.func_0003A340(unknown_48, unknown_5c, 0);
    unknown_50 = data_001EFFB0.func_0003A340(unknown_48, unknown_5c, 1);
    unknown_188 = data_0020C6C0.func_0006AAA0(&((Source_0003EE90 *)d)->position, -1);
    objects[0] = func_00025700(0xb, 0, 1, 6);
    objects[1] = func_00025700(0xb, 0, 1, 7);
    objects[2] = func_00025700(0xb, 0, 1, 8);
    objects[3] = func_00025700(0xb, 0, 1, 9);
    objects[4] = func_00025700(0xb, 0, 1, 0xa);
    objects[5] = func_00025700(0xb, 0, 1, 8);
    objects[6] = func_00025700(0xb, 0, 4, 4);
    unknown_80 = 0;
    item = (Item_0003F4E0 *)func_00025700(0x1d, unknown_44, 0, source->unknown_a8);
    link = (Link_0003F4E0 *)func_00025700(0x1d, unknown_44, 1, source->unknown_a8);
    if (item) {
        unknown_84 = 1;
        switch (item->kind) {
        case 0:
        case 1:
        case 2:
        case 3:
            unknown_88 = func_00025700(0xb, 0, 0, 0x101);
            break;
        case 4:
            unknown_88 = func_00025700(0xb, 0, 0, 0x100);
            break;
        case 5:
            unknown_88 = func_00025700(0xb, 0, 0, 1);
            break;
        }
        if (link)
            link->flag = &unknown_84;
    }
    Entry_0003E720 *effect = data_002314B0.find(key);
    for (unsigned int i = 0; i < effect->count; i++) {
        if ((effect->slots >> (i * 3) & 7) != 7)
            effect->parts[i].scale = 1.5f;
    }
    unknown_184 = 0;
    entry = -1;
}
