/* sym: ??0Object_0006CE00@@QAE@PAUNode@@HIPAUDesc_0006C540@@HH@Z = 0x0006C840 */
/* sym: ??1Object_0006CE00@@UAE@XZ = 0x0006CE00 */
/* sym: ?func_00011C90@Object_0006CE00@@UAEXXZ = 0x0006CAF0 */
/* sym: ??0Node@@QAE@PAU0@HI@Z = 0x00012100 */
/* sym: ??1Node@@UAE@XZ = 0x00011000 */
struct Vector3 {
    float x;
    float y;
    float z;
};

struct Matrix_001BA950 {
    float values[4][4];
};

struct Item_0006C840 {
    int id;
    unsigned int flags;
    Matrix_001BA950 matrix;
};

struct Desc_0006C540 {
    char unknown_000[8];
    Matrix_001BA950 matrix;
    char unknown_048[0x120];
    Item_0006C840 *items;
    unsigned int count;
};

struct Entry_0006C840 {
    int unknown_00;
    int unknown_04;
    int unknown_08;
    Vector3 position;
    int angles[3];
    int unknown_24;
    int unknown_28;
    int unknown_2c;
    int unknown_30;
};

struct Game {
    void func_000127C0(int id, unsigned int value);
    int func_000127E0(int id);
    int func_00012910(int id);
};

extern Game *data_0022FCE0;

struct Object_000149B0 {
    int func_0006C540(Desc_0006C540 *desc, int first, int second);
};

extern Object_000149B0 data_0020C750;

struct Object_0006DB80 {
    int func_0006DAE0(int first, int second, int third, int fourth);
    void func_0006DEB0(int key, int value);
    void func_0006DFC0(int key, const Vector3 *position);
};

extern Object_0006DB80 data_00251F78;

void func_00080230(int *angles);
void __fastcall func_001BA8F0(Matrix_001BA950 *matrix);
void func_001BAA00();
void __fastcall func_001BAA50();
void __fastcall func_001BAB20(Vector3 *out, const Vector3 *in);
void func_001BB650(float distance);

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
    char unknown_34[0x10];
};

struct Object_0006CE00 : Node {
    Object_0006CE00(Node *owner, int id, unsigned int flags, Desc_0006C540 *desc, int first, int second);
    virtual ~Object_0006CE00();
    virtual void func_00011C90();

    int key;
    char unknown_048[0xc];
    unsigned int count;
    int *ids;
    Entry_0006C840 *entries;
    int unknown_60;
    int entry;
};

// Constructor for Object_0006CE00 (vtable 0x1CC158): registers the descriptor with data_0020C750, allocates
// ids and 0x34-byte entries for each item in desc->items, assigns free game slots 4..31, and creates the
// sound/effect entry in data_00251F78 positioned 15 units forward along desc->matrix.
Object_0006CE00::Object_0006CE00(Node *owner, int id, unsigned int flags, Desc_0006C540 *desc, int first, int second)
    : Node(owner, id, flags)
{
    key = data_0020C750.func_0006C540(desc, first, second);
    count = desc->count;
    ids = new int[count];
    entries = new Entry_0006C840[count];

    for (unsigned int i = 0; i < count; i++) {
        if (desc->items[i].id != -1) {
            entries[i].unknown_00 = 8;
            entries[i].unknown_04 = 0;
            entries[i].unknown_08 = 0;
            func_001BAA00();
            func_001BA8F0(&desc->items[i].matrix);
            func_001BAB20(&entries[i].position, 0);
            func_00080230(entries[i].angles);
            func_001BAA50();
            entries[i].unknown_24 = 0x18;
            entries[i].unknown_28 = 0;
            entries[i].unknown_2c = 0;
            entries[i].unknown_30 = 0;
            for (unsigned int slot = 4; slot < 0x20; slot++) {
                if (data_0022FCE0->func_00012910(slot + 0xc) && !data_0022FCE0->func_000127E0(slot + 0x6d)) {
                    ids[i] = slot + 0xc;
                    data_0022FCE0->func_000127C0(slot + 0x2d, desc->items[i].id);
                    data_0022FCE0->func_000127C0(slot + 0x6d, (int)&entries[i]);
                    data_0022FCE0->func_000127C0(slot + 0xad, -1);
                    data_0022FCE0->func_000127C0(slot + 0x8d, 0);
                    data_0022FCE0->func_000127C0(slot + 0x173, (desc->items[i].flags & 0xffff) + 6);
                    data_0022FCE0->func_000127C0(slot + 0xcd, 1);
                    break;
                }
            }
        } else {
            ids[i] = -1;
        }
    }

    entry = data_00251F78.func_0006DAE0(2, 1, -1, -1);
    func_001BAA00();
    func_001BA8F0(&desc->matrix);
    func_001BB650(15.0f);
    Vector3 pos;
    func_001BAB20(&pos, 0);
    data_00251F78.func_0006DFC0(entry, &pos);
    func_001BAA50();
    data_00251F78.func_0006DEB0(entry, 0);
    unknown_60 = 0;
}
