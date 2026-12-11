/* fuzzy: 93.5 */
/* sym: ??0Object_000FB530@@QAE@PAUNode@@HIHHHH@Z = 0x000FB870 */
/* sym: ??1Object_000FB530@@UAE@XZ = 0x000FB300 */
/* sym: ??0Object_000FDDC0@@QAE@PAUNode@@HIHHHPBDHH@Z = 0x000FD870 */
/* sym: ??1Object_000FDDC0@@UAE@XZ = 0x000FD9B0 */
struct Vector3 {
    float x;
    float y;
    float z;
};

void *func_00025700(unsigned int index, int first, int second, int third);
void func_00116810();

struct Object_00043700 {
    int value;

    int func_00043700();
};

extern Object_00043700 data_001FC724;

// An entry of the 0x14-byte tables at 0x21FBC4 (one per language): the count at +0xc.
struct Line_000FA780 {
    char unknown_00[0xc];
    unsigned int count;
    int unknown_10;
};

extern Line_000FA780 *data_0021FBC4[];
// Retail's bytes come out exactly when data_0025889C is a file-static of this unit; units define no data, so it is
// extern here and the order of a load and a store differs:
// three stores (+0xc0, +0x90 and the word) sit after the load of +0x7c in retail, before it in ours.
extern Line_000FA780 *data_0025889C;
extern int data_0021C510[];
extern Vector3 data_00220A58;

// A model from func_00025700: its flags at 0x24.
struct Model_000FB530 {
    char unknown_00[0x24];
    unsigned int flags;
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

// A direct child of Node (table 0x1D1BA8, destructor func_000FD9B0) with a copy of a "$r"-ended text.
struct Object_000FDDC0 : Node {
    Object_000FDDC0(Node *owner, int id, unsigned int flags, int kind, int value, int first, const char *text,
                    int second, int third);
    virtual ~Object_000FDDC0();

    char unknown_044[0x38];
    int kind;
    char unknown_080[0xc];
    int value;
};

// The child of Object_000FDDC0 whose table is at 0x1D1B20 (destructor func_000FB300).
struct Object_000FB530 : Object_000FDDC0 {
    Object_000FB530(Node *owner, int id, unsigned int flags, int base, int kind, int value, int extra);
    virtual ~Object_000FB530();

    void func_000FB680(int entry);
    int func_000FB5C0(int kind);

    Model_000FB530 *model;
    int value_94;
    int unknown_098;
    Vector3 position;
    char unknown_0a8[0xc];
    void *data;
    unsigned int count;
    int unknown_bc;
    int entry;
    int extra;
    int unknown_c8;
    int targetId;
    char unknown_0d0[0x10];
    int unknown_e0;
};

// Builds the base with the text "test$r" and no numbers, then takes the kind, the entry of `value` in the table at
// 0x21C510 and the line table of the current language (kept in data_0025889C) with the kind's count; starts at the
// position 0x220A58, runs func_000FB680 when the kind's line has a value at +0x10, and loads its model (sprite
// (0xa, 0, 1, 0)) with flag 1 set and flag 8 clear.
Object_000FB530::Object_000FB530(Node *owner, int id, unsigned int flags, int base, int kind, int value, int extra)
    : Object_000FDDC0(owner, id, flags, base, value, 0, "test$r", 0, 0)
{
    func_00116810();
    this->kind = kind;
    Line_000FA780 *lines = data_0021FBC4[data_001FC724.func_00043700()];
    value_94 = 0;
    entry = data_0021C510[value];
    this->extra = extra;
    model = 0;
    data_0025889C = lines;
    count = lines[this->kind].count;
    position.x = data_00220A58.x;
    position.y = data_00220A58.y;
    position.z = data_00220A58.z;
    data = 0;
    if (lines[this->kind].unknown_10) {
        func_000FB680(entry);
    }
    unknown_bc = func_000FB5C0(this->kind);
    unknown_c8 = 0;
    unknown_e0 = -1;
    model = (Model_000FB530 *)func_00025700(0xa, 0, 1, 0);
    if (model) {
        model->flags &= ~1;
        model->flags |= 1;
        model->flags &= ~8;
    }
    targetId = -1;
}
