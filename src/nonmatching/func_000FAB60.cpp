/* fuzzy: 95.1 */
/* sym: ??0Object_000FAB60@@QAE@PAUNode@@HIHHHH@Z = 0x000FAB60 */
/* sym: ??0Object_000FDDC0@@QAE@PAUNode@@HIHHHPBDHH@Z = 0x000FD870 */
/* sym: ??1Object_000FAB60@@UAE@XZ = 0x000FA500 */
/* sym: ??1Object_000FDDC0@@UAE@XZ = 0x000FD9B0 */
/* sym: ?func_00011C90_2@Object_000FDDC0@@UAEXXZ = 0x000AECC0 */
/* sym: ?func_00011C80_1@Object_000FDDC0@@UAEXH@Z = 0x000B3DE0 */
/* sym: ?func_00011C90_6@Object_000FDDC0@@UAEXXZ = 0x000AECC0 */
/* sym: ?func_00011C80_3@Object_000FDDC0@@UAEXH@Z = 0x000B3DE0 */
/* sym: ?func_00011C90_8@Object_000FDDC0@@UAEXXZ = 0x000AECC0 */
/* sym: ?func_00011C80_4@Object_000FDDC0@@UAEXH@Z = 0x000B3DE0 */
/* sym: ?func_00011C90@Object_000FAB60@@UAEXXZ = 0x000FADA0 */
/* sym: ?func_00011C80@Object_000FAB60@@UAEXH@Z = 0x000FA580 */
/* sym: ?func_00011C90_4@Object_000FAB60@@UAEXXZ = 0x000AECC0 */
struct Vector3 {
    float x;
    float y;
    float z;
};

struct Node {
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
};

struct Game {
    int func_000127E0(int index);
};
extern Game *data_0022FCE0;

struct Object_00043700 {
    int func_00043700();
};
extern Object_00043700 data_001FC724;

// An entry of the 0x14-byte table the global points at.
struct Line_000FA780 {
    char unknown_00[0xc];
    unsigned int count;
    int unknown_10;
};

// A sprite: bit 0 of 0x24 shows it, bit 3 ...
struct Sprite_000FAB60 {
    char unknown_00[0x24];
    unsigned int flags;
};

extern Line_000FA780 *data_0021FBC4[];
// Retail's bytes come out exactly when data_00258898 is a file-static of this unit; units define no data, so it is
// extern here and the order of a load and a store differs:
// three stores (+0xe4, +0x90 and the word) sit after the load of +0x7c in retail, before it in ours.
extern Line_000FA780 *data_00258898;
extern int data_0021C510[];
extern Vector3 data_00220A58;

void func_00116810();
void *func_00025700(unsigned int index, int first, int second, int third);
float func_0014CCA0(float value, float low, float high);

// The child of Node whose table is at 0x1D1BA8 (destructor func_000FD9B0); slot 16 is func_000FDDC0.
struct Object_000FDDC0 : Node {
    Object_000FDDC0(Node *owner, int id, unsigned int flags, int kind, int value, int first, const char *text,
                    int second, int third);
    virtual ~Object_000FDDC0();
    virtual void func_00011C90();
    virtual void func_00011C80(int argument);
    virtual void func_00011C90_2();
    virtual void func_00011C80_1(int argument);
    virtual void func_00011C90_6();
    virtual void func_00011C80_3(int argument);
    virtual void func_00011C90_8();
    virtual void func_00011C80_4(int argument);
    virtual void func_000FDDC0();
    char unknown_040[0x3c];
    int kind;
    char unknown_080[0x10];
};

struct Object_000FAB60 : Object_000FDDC0 {
    Object_000FAB60(Node *owner, int id, unsigned int flags, int kind, int index, int first, int second);
    virtual ~Object_000FAB60();
    virtual void func_00011C90();
    virtual void func_00011C80(int argument);
    virtual void func_00011C90_4();
    Sprite_000FAB60 *sprite;
    int state;
    char unknown_098[4];
    Vector3 position;
    int unknown_a8;
    float unknown_ac;
    float unknown_b0;
    char unknown_b4[4];
    void *data;
    unsigned int count;
    float unknown_c0;
    float unknown_c4;
    float unknown_c8;
    int unknown_cc;
    int unknown_d0;
    int unknown_d4;
    int unknown_d8;
    int unknown_dc;
    int unknown_e0;
    int unknown_e4;
    int unknown_e8;

    float func_000FA8A0(int value);
    int func_000FA7E0(int kind);
};

Object_000FAB60::Object_000FAB60(Node *owner, int id, unsigned int flags, int kind, int index, int first,
                                 int second)
    : Object_000FDDC0(owner, id, flags, kind, first, 0, "test$r", 0, 0)
{
    func_00116810();
    this->kind = index;
    Line_000FA780 *lines = data_0021FBC4[data_001FC724.func_00043700()];
    state = 0;
    unknown_e4 = data_0021C510[first];
    unknown_e8 = second;
    sprite = 0;
    data_00258898 = lines;
    count = lines[this->kind].count;
    unknown_a8 = 0;
    position.x = data_00220A58.x;
    position.y = data_00220A58.y;
    position.z = data_00220A58.z;
    data = 0;
    float value = 0.0f;
    if (lines[this->kind].unknown_10) {
        value = func_000FA8A0(unknown_e4);
    }
    unknown_c4 = value + 475.0f;
    unknown_c8 = 1.0f / func_0014CCA0(value, 130.0f, 260.0f);
    unknown_cc = 0;
    unknown_e0 = func_000FA7E0(this->kind);
    data_0022FCE0->func_000127E0(0x1b8);
    int players = data_0022FCE0->func_000127E0(0xc);
    unknown_d8 = 0x246;
    unknown_d0 = 0x6b;
    unknown_ac = 582.0f;
    if (players > 2) {
        unknown_b0 = 225.0f;
        unknown_c0 = -24.0f;
        unknown_d4 = 0xe1;
        unknown_dc = 0x100;
    } else {
        unknown_b0 = 408.0f;
        unknown_c0 = -42.1f;
        unknown_d4 = 0x198;
        unknown_dc = 0x1b7;
    }
    sprite = (Sprite_000FAB60 *)func_00025700(0xa, 0, 1, 0xee);
    if (sprite) {
        sprite->flags &= ~1;
        sprite->flags |= 1;
        sprite->flags &= ~8;
    }
}
