/* sym: ??0Object_000B5CC0@@QAE@PAUNode@@HIPAUParams_000BAC60@@I@Z = 0x000B4FD0 */
/* sym: ??1Object_000B5CC0@@UAE@XZ = 0x000B5CC0 */
/* sym: ??0Object_000B9960@@QAE@PAUNode@@HIPAUParams_000BAC60@@@Z = 0x000B8230 */
/* sym: ??0Node@@QAE@PAU0@HI@Z = 0x00012100 */
/* sym: ??1Node@@UAE@XZ = 0x00011000 */
/* const: 0x200010 */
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

struct Matrix_001BA950 {
    float m[4][4];
};

// A model from func_00025700 (6, bank, 2, key); flags at 0x24.
struct Model_000B4FD0 {
    char unknown_00[0x24];
    unsigned int flags;
};

// A 0x78-byte record (bank 6, table 5 of group 5): the model key, the keys of its parts, an offset and turn
// (degrees) and 16 keys of further placements (-1 when unused).
struct Data_000B4FD0 {
    unsigned int modelKey;
    int key3;
    int itemKey;
    int unknown_0c;
    Vector3 offset;
    Vector3 turn;
    int keys[16];
    int value_68;
    int value_6c;
    char unknown_70[0x8];
};

// One of the node's entries (0x248 bytes).
struct Entry_000B5CC0 {
    int used;
    char unknown_004[0x8];
    int unknown_00c;
    int unknown_010;
    Params_000BAC60 placement;
    Data_000B4FD0 data;
    int unknown_0b4;
    int unknown_0b8;
    int unknown_0bc;
    Vector3 position;
    int angles[3];
    Vector3 direction;
    Vector3 velocity;
    Model_000B4FD0 *model;
    void *model2;
    int sounds[16];
    int unknown_138;
    unsigned int keyCount;
    int *keys;
    void *part;
    int value_148;
    int value_14c;
    void *part1;
    void *part2;
    int unknown_158;
    int unknown_15c;
    char unknown_160[0x8];
    float scale1;
    float scale2;
    char unknown_170[0x40];
    int unknown_1b0;
    char unknown_1b4[0x4];
    Matrix_001BA950 matrix;
    int ids[16];
    void *item;
    int handle;
    int handle2;
    int unknown_244;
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

void *__cdecl operator new(unsigned int size);
void __cdecl operator delete(void *memory) throw();

struct Game {
    int func_000128E0(int first, int last);
};

extern Game *data_0022FCE0;

struct Object_00016200 {
    int func_0001D810(void *list, int index);
    int func_0001D950(void *source, int id);
};

extern Object_00016200 data_0022FCE8;

struct Object_00039BE0 {
    int func_00039D10(unsigned int index);
};

extern Object_00039BE0 data_001EFFB0;

extern "C" void *memset(void *destination, int value, unsigned int size);

void *func_00025700(unsigned int index, int first, int second, int third);
int func_000BA290(Node *owner, unsigned int kind, Params_000BAC60 *placements, unsigned int count);
int func_000BA890(unsigned int key);
void __fastcall func_001BA950(Matrix_001BA950 *matrix);
void __fastcall func_001BA9C0();
void func_001BAA00();
void __fastcall func_001BAA50();
void __fastcall func_001BAAA0(float *vector);
void __fastcall func_001BAB20(Vector3 *out, const Vector3 *in);
void __fastcall func_001BAC50(int *angles, int zero);
void __fastcall func_001BB2E0(int angle);
void __fastcall func_001BB330(int angle);
void __fastcall func_001BB380(int angle);
void __fastcall func_001BB410(Vector3 *out);
void func_001BB9C0(int *angles, int unused);

// The 0x374-byte node made for each further placement of kind 6.
struct Object_000B9960 : Node {
    Object_000B9960(Node *owner, int id, unsigned int flags, Params_000BAC60 *placement);

    char unknown_040[0x334];
};

// One of 17 direct children of Node that share slots 4, 6, 12 and 15 (table 0x1CD910).
struct Object_000B5CC0 : Node {
    Object_000B5CC0(Node *owner, int id, unsigned int flags, Params_000BAC60 *placements, unsigned int count);
    virtual ~Object_000B5CC0();

    int unknown_40;
    Entry_000B5CC0 *entries;
    unsigned int count;
};

// Makes an entry per placement: model 0x1402 is skipped once flag 0x11 of data_001EFFB0 is set, and with flag 8 a
// placement whose model func_000BA890 accepts gets a node of its own (flags 0x200010). Otherwise the entry copies the
// placement and its bank-6 record, takes its world position and angles from the matrix stack, finds its models
// (with per-model flag fixes), registers its item, loads the keys of models 0x83C, 0x868, 0xC43 and 0xC44, aims
// model 0x852 down, and hands the record's further placements to func_000BA290 (or, for kind 6, to a node each).
Object_000B5CC0::Object_000B5CC0(Node *owner, int id, unsigned int flags, Params_000BAC60 *placements,
                                 unsigned int count)
    : Node(owner, id, flags)
{
    if (!placements) {
        func_00011BE0(this);
        func_00011C20(child);
        return;
    }
    entries = 0;
    this->count = count;
    entries = new Entry_000B5CC0[count];
    if (!entries) {
        func_00011BE0(this);
        func_00011C20(child);
        return;
    }
    memset(entries, 0, count * sizeof(Entry_000B5CC0));
    for (unsigned int i = 0; i < count; i++) {
        entries[i].placement = placements[i];
        unsigned int group = placements[i].model >> 10;
        int bank;
        if (group < 5) {
            bank = group + 1;
        } else {
            bank = 0;
        }
        unsigned int index = placements[i].model - (group << 10);
        Data_000B4FD0 *records = (Data_000B4FD0 *)func_00025700(6, bank, 5, 5);
        entries[i].data = records[index];
        if (placements[i].model == 0x1402 && data_001EFFB0.func_00039D10(0x11)) {
            entries[i].used = 0;
            continue;
        }
        if ((flags & 8) && func_000BA890(entries[i].data.modelKey)) {
            entries[i].used = 0;
            new Object_000B5CC0(this, -1, 0x200010, &placements[i], 1);
            continue;
        }
        entries[i].used = 1;
        func_001BAA00();
        func_001BAAA0(&entries[i].placement.position.x);
        func_001BAC50(entries[i].placement.angles, 0);
        func_001BAAA0(&entries[i].data.offset.x);
        func_001BB2E0((int)(entries[i].data.turn.x * 182.04445f));
        func_001BB330((int)(entries[i].data.turn.y * 182.04445f));
        func_001BB380((int)(entries[i].data.turn.z * 182.04445f));
        func_001BA950(&entries[i].matrix);
        float point[4];
        func_001BB410((Vector3 *)point);
        func_001BB9C0(entries[i].angles, 0);
        func_001BAA50();
        entries[i].position.x = point[0];
        entries[i].position.y = point[1];
        entries[i].position.z = point[2];
        entries[i].unknown_010 = 0;
        entries[i].unknown_138 = 0;
        entries[i].unknown_0bc = 1;
        entries[i].model = 0;
        entries[i].model2 = 0;
        entries[i].part1 = 0;
        entries[i].part2 = 0;
        entries[i].unknown_158 = 0;
        entries[i].unknown_15c = 0;
        entries[i].unknown_0b4 = -1;
        entries[i].unknown_0b8 = 0;
        for (int s = 0; s < 16; s++) {
            entries[i].sounds[s] = -1;
        }
        entries[i].unknown_00c = 0;
        entries[i].part = 0;
        entries[i].value_148 = entries[i].data.value_68;
        entries[i].value_14c = entries[i].data.value_6c;
        entries[i].unknown_1b0 = 0;
        if (entries[i].data.modelKey != -1) {
            entries[i].model = (Model_000B4FD0 *)func_00025700(6, bank, 2, entries[i].data.modelKey);
            switch (entries[i].data.modelKey) {
            case 4:
                entries[i].model = (Model_000B4FD0 *)func_00025700(0xb, 0, 1, 0x11);
                break;
            case 0x493:
            case 0x494:
            case 0x4b1:
            case 0x4b2:
                entries[i].model->flags &= ~1;
                break;
            case 0x868:
            case 0xc1a:
                entries[i].model->flags &= ~8;
                break;
            case 0xc1c:
                entries[i].model->flags &= ~1;
                entries[i].model->flags &= ~8;
                break;
            }
        }
        switch (entries[i].data.modelKey) {
        case 4:
            if (entries[i].data.key3 != -1) {
                entries[i].part = func_00025700(0xb, 0, 4, 8);
            }
            break;
        case 0x86e:
            entries[i].unknown_010 = 1;
            entries[i].part1 = func_00025700(6, bank, 3, 0x827);
            entries[i].part2 = func_00025700(6, bank, 3, 0x828);
            entries[i].unknown_158 = 0;
            entries[i].unknown_15c = 0;
            entries[i].scale1 = 1.0f;
            entries[i].scale2 = 1.0f;
            entries[i].part = entries[i].part2;
            entries[i].model2 = func_00025700(6, bank, 2, 0x885);
            break;
        default:
            if (entries[i].data.key3 != -1) {
                entries[i].part = func_00025700(6, bank, 3, entries[i].data.key3);
            }
            break;
        }
        entries[i].item = 0;
        if (entries[i].data.itemKey != -1) {
            entries[i].item = func_00025700(6, bank, 4, entries[i].data.itemKey);
            if (entries[i].item) {
                entries[i].handle = data_0022FCE8.func_0001D950(entries[i].item, -1);
                entries[i].handle2 = entries[i].handle;
            }
        }
        entries[i].keyCount = 0;
        entries[i].keys = 0;
        func_001BA9C0();
        func_001BAAA0(&entries[i].position.x);
        func_001BAC50(entries[i].angles, 0);
        switch (entries[i].data.modelKey) {
        case 0x868:
            entries[i].keyCount = 1;
            entries[i].keys = new int[entries[i].keyCount];
            for (unsigned int k = 0; k < entries[i].keyCount; k++) {
                void *list = func_00025700(6, bank, 6, k + 0x804);
                entries[i].keys[k] = data_0022FCE8.func_0001D810(list, -1);
            }
            break;
        case 0x83c:
            entries[i].keyCount = 4;
            entries[i].keys = new int[entries[i].keyCount];
            for (unsigned int k = 0; k < entries[i].keyCount; k++) {
                void *list = func_00025700(6, bank, 6, k + 0x800);
                entries[i].keys[k] = data_0022FCE8.func_0001D810(list, -1);
            }
            break;
        case 0xc43:
            entries[i].keyCount = 2;
            entries[i].keys = new int[entries[i].keyCount];
            for (unsigned int k = 0; k < entries[i].keyCount; k++) {
                void *list = func_00025700(6, bank, 6, k + 0xc0f);
                entries[i].keys[k] = data_0022FCE8.func_0001D810(list, -1);
            }
            break;
        case 0xc44:
            entries[i].keyCount = 2;
            entries[i].keys = new int[entries[i].keyCount];
            for (unsigned int k = 0; k < entries[i].keyCount; k++) {
                void *list = func_00025700(6, bank, 6, k + 0xc11);
                entries[i].keys[k] = data_0022FCE8.func_0001D810(list, -1);
            }
            break;
        }
        func_001BAA50();
        if (entries[i].data.modelKey != 0x852) {
            entries[i].velocity.x = 0.0f;
            entries[i].velocity.y = 0.0f;
            entries[i].velocity.z = 0.0f;
        } else {
            Vector3 down;
            down.x = 0.0f;
            down.y = 0.0f;
            down.z = -1.0f;
            entries[i].velocity.x = 0.0f;
            entries[i].velocity.y = 0.0f;
            entries[i].velocity.z = -127.0f;
            func_001BAA00();
            func_001BAAA0(&entries[i].position.x);
            func_001BAC50(entries[i].angles, 0);
            func_001BAB20(&entries[i].velocity, &entries[i].velocity);
            func_001BAA50();
            func_001BAA00();
            func_001BAC50(entries[i].angles, 0);
            func_001BAB20(&entries[i].direction, &down);
            func_001BAA50();
        }
        unsigned int kind;
        unsigned int found = 0;
        for (int n = 0; n < 16; n++) {
            if (entries[i].data.keys[n] != -1) {
                switch (entries[i].placement.model) {
                case 0x40d:
                    kind = 4;
                    entries[i].model = 0;
                    found++;
                    break;
                case 0x820:
                case 0x821:
                    kind = 6;
                    found++;
                    break;
                default:
                    kind = 5;
                    found++;
                    break;
                }
            }
        }
        if (found > 0) {
            // FAKEMATCH: the four self-assignments from here to the start of the loop below leave no code. They set the
            // order of base and index in the element addresses, which VC7 picks from what it has seen in the whole
            // function: retail has `[edx+ebx+0x14]` at 0xB50BB, `[edx+ecx-4]` at 0xB5A26 and `[ebx+ecx+0x14]` from
            // 0xB5A2D to 0xB5B9E, the plain source swaps the two registers in all of them.
            entries[i].used = entries[i].used;
            Params_000BAC60 *list = new Params_000BAC60[found];
            if (list) {
                unsigned int made = 0;
                Params_000BAC60 *next = list;
                next[0].model = next[0].model;
                next[1].model = next[1].model;
                for (int n = 0; n < 16; n++) {
                    list[0].model = list[0].model;
                    if (entries[i].data.keys[n] != -1) {
                        *next = entries[i].placement;
                        next->model = entries[i].data.keys[n];
                        made++;
                        next++;
                    }
                }
                if (kind != 6) {
                    void *item = (void *)func_000BA290(this, kind, list, found);
                    // FAKEMATCH: a volatile read of `i`. Retail loads it again (0xB5BED) and multiplies again (0xB5BF7);
                    // a plain read reuses the element offset still held in ebx.
                    entries[*(volatile unsigned int *)&i].item = item;
                } else {
                    for (unsigned int k = 0; k < made; k++) {
                        entries[i].ids[k] = data_0022FCE0->func_000128E0(0xec, 0x10ec);
                        new Object_000B9960(this, entries[i].ids[k], 0x200010, &list[k]);
                    }
                }
                delete[] list;
            }
        }
    }
}
