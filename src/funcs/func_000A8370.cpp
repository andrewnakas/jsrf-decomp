/* sym: ?func_00011C90@Object_000A8360@@UAEXXZ = 0x000A8370 */
/* sym: ??0Object_000A6980@@QAE@PAUNode@@HIPAUDesc_000A6B10@@@Z = 0x000A6980 */
struct Vector3 {
    float x;
    float y;
    float z;
};

int func_0004EA30();

struct Game {
    void func_000127C0(int index, unsigned int value);
    int func_000127E0(int index);
    void *func_000128C0(int id);
};

extern Game *data_0022FCE0;

struct Node {
    virtual ~Node();
    virtual void func_00011C90();
    virtual void func_00011C90_1();
    virtual void func_00011C80(int argument);

    unsigned int flags;
    unsigned int id;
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
};

struct Entry_000A61C0 {
    int kind;
    char unknown_04[0x30];
};

struct Desc_000A6B10 {
    Entry_000A61C0 *entry;
    int param_04;
    int value_08;
    int value_0c;
    int kind;
    int value;
    int unknown_18;
    unsigned int id;
    int first;
    int second;
};

struct Object_000A63C0 : Node {
    void func_000A6360(Vector3 *position);
};

struct Object_000A6980 : Object_000A63C0 {
    Object_000A6980(Node *owner, int id, unsigned int flags, Desc_000A6B10 *desc);
    void func_000A6B10(Desc_000A6B10 *desc);

    char unknown_040[0x8a8];
};

// A direct child of Node (table 0x1CD5C8, destructor func_000A8360).
struct Object_000A8360 : Node {
    virtual ~Object_000A8360();
    virtual void func_00011C90();

    int unknown_40;
    Desc_000A6B10 slots[32];
    Entry_000A61C0 parts[2][32];
    int ids[32];
};

// Slot 1: processes up to 32 character spawn/update slots from Game globals, updating existing Object_000A6980
// nodes or allocating new ones under node 9; in modes 2..3 spawns missing multiplayer slots 0..3; then counts
// active nodes 0x4c..0x4f and stores the count in Game slot 0xc.
void Object_000A8360::func_00011C90()
{
    int nextKind = 0;
    for (unsigned int i = 0; i < 32; i++) {
        Entry_000A61C0 *src = (Entry_000A61C0 *)data_0022FCE0->func_000127E0(i + 0x6d);
        int param = data_0022FCE0->func_000127E0(i + 0x2d);
        Object_000A6980 *obj = (Object_000A6980 *)data_0022FCE0->func_000128C0(i + 0xc);
        if (src && (param != -1 || obj)) {
            int val = data_0022FCE0->func_000127E0(i + 0xad);
            if (src->kind == 10) {
                parts[1][i] = *src;
                slots[i].entry = &parts[1][i];
            } else {
                parts[0][i] = *src;
                slots[i].entry = &parts[0][i];
            }
            slots[i].param_04 = param;
            slots[i].value_08 = 0;
            slots[i].value_0c = val;
            slots[i].id = i;
            slots[i].first = data_0022FCE0->func_000127E0(i + 0x10d);
            slots[i].second = data_0022FCE0->func_000127E0(i + 0x12d);
            slots[i].value = data_0022FCE0->func_000127E0(i + 0xcd);
            if (val != -1) {
                if (i < 4) {
                    slots[i].kind = nextKind++;
                }
            } else {
                slots[i].kind = 4;
            }
            if (obj) {
                obj->func_000A6B10(&slots[i]);
            } else {
                ids[i] = i + 0xc;
                Node *parent = (Node *)data_0022FCE0->func_000128C0(9);
                obj = new Object_000A6980(parent, ids[i], 0, &slots[i]);
            }
            Vector3 *vec = (Vector3 *)data_0022FCE0->func_000127E0(i + 0x8d);
            if (vec) {
                obj->func_000A6360(vec);
            }
        }
        data_0022FCE0->func_000127C0(i + 0x6d, 0);
        data_0022FCE0->func_000127C0(i + 0x8d, 0);
    }

    unsigned int mode = data_0022FCE0->func_000127E0(0xb);
    if (mode >= 2 && mode <= 3) {
        for (unsigned int i = 0; i < 4; i++) {
            Entry_000A61C0 *src = (Entry_000A61C0 *)data_0022FCE0->func_000127E0(i + 0x14d);
            int param = data_0022FCE0->func_000127E0(i + 0x2d);
            if (src && param != -1 && !data_0022FCE0->func_000128C0(i + 0xc)) {
                Node *parent = (Node *)data_0022FCE0->func_000128C0(9);
                if (parent && func_0004EA30()) {
                    parts[0][i] = *src;
                    slots[i].param_04 = param;
                    slots[i].value_08 = 0;
                    slots[i].value_0c = -1;
                    slots[i].kind = 4;
                    ids[i] = i + 0xc;
                    new Object_000A6980(parent, ids[i], 0, &slots[i]);
                }
            }
        }
    }

    unsigned int active = 0;
    for (int id = 0x4c; id <= 0x4f; id++) {
        if (data_0022FCE0->func_000128C0(id)) {
            active++;
        }
    }
    if (active <= 4) {
        data_0022FCE0->func_000127C0(0xc, active);
    }
}
