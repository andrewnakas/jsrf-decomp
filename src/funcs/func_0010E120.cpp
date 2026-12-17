/* sym: ??0Object_0010E2C0@@QAE@PAUNode@@HIHH@Z = 0x0010E120 */
/* sym: ??1Object_0010E2C0@@UAE@XZ = 0x0010E2C0 */
/* sym: ??1Node@@UAE@XZ = 0x00011000 */
/* sym: ??0Node@@QAE@PAU0@HI@Z = 0x00012100 */
/* sym: ?func_00011C90@Object_0010E2C0@@UAEXXZ = 0x0010E2D0 */
/* sym: ?func_00011C80@Object_0010E2C0@@UAEXH@Z = 0x0010E750 */
/* sym: ?func_00011C90_8@Object_0010E2C0@@UAEXXZ = 0x000AECC0 */
/* sym: ?func_00011C80_4@Object_0010E2C0@@UAEXH@Z = 0x000B3DE0 */
struct Vector3 {
    float x;
    float y;
    float z;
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
};


struct Game {
    void func_000127C0(int index, unsigned int value);
};

extern Game *data_0022FCE0;

void *func_00025700(unsigned int index, int first, int second, int third);

extern Vector3 data_00220A58;

// A direct child of Node (table 0x1D23B0, destructor func_0010E2C0).
struct Object_0010E2C0 : Node {
    Object_0010E2C0(Node *owner, int id, unsigned int flags, int kind, int value);
    virtual ~Object_0010E2C0();
    virtual void func_00011C90();
    virtual void func_00011C80(int argument);
    virtual void func_00011C90_8();
    virtual void func_00011C80_4(int argument);

    int unknown_040;
    int value;
    int state;
    Vector3 position;
    int kind;
    void *sprites[2][4];
    float fades[4];
    float scales[4];
    float sizes[4];
    int unknown_ac;
    int unknown_b0;
    int unknown_b4;
};

// Keeps the kind at 0x58 and the value at 0x44 (kind 0 also calls func_000127C0(0x1b4, 1)), the position from
// 0x220A58, clears 0x48, 0xb0, 0xb4 and 0xac and the four entries at 0x7c and 0x8c (those at 0x9c start at 1). Kind 0
// takes the sprites 0x63 to 0x66 of set 1 and 0xa to 0xd of set 2 (func_00025700, bank 0xa); kinds 1 and 2 take
// one of each (0x67/0xe and 0x68/0xf) and clear the other slots.
Object_0010E2C0::Object_0010E2C0(Node *owner, int id, unsigned int flags, int kind, int value) : Node(owner, id, flags)
{
    this->value = value;
    this->kind = kind;
    state = 0;
    if (kind == 0) {
        data_0022FCE0->func_000127C0(0x1b4, 1);
    }
    position.x = data_00220A58.x;
    position.y = data_00220A58.y;
    position.z = data_00220A58.z;
    unknown_b0 = 0;
    unknown_b4 = 0;
    for (int i = 0; i < 4; i++) {
        scales[i] = 0.0f;
        fades[i] = 0.0f;
        sizes[i] = 1.0f;
    }
    unknown_ac = 0;
    switch (this->kind) {
    case 0:
        sprites[0][0] = func_00025700(0xa, 0, 1, 0x63);
        sprites[0][1] = func_00025700(0xa, 0, 1, 0x64);
        sprites[0][2] = func_00025700(0xa, 0, 1, 0x65);
        sprites[0][3] = func_00025700(0xa, 0, 1, 0x66);
        sprites[1][0] = func_00025700(0xa, 0, 2, 0xa);
        sprites[1][1] = func_00025700(0xa, 0, 2, 0xb);
        sprites[1][2] = func_00025700(0xa, 0, 2, 0xc);
        sprites[1][3] = func_00025700(0xa, 0, 2, 0xd);
        break;
    case 1:
        sprites[0][0] = func_00025700(0xa, 0, 1, 0x67);
        sprites[0][1] = 0;
        sprites[0][2] = 0;
        sprites[0][3] = 0;
        sprites[1][0] = func_00025700(0xa, 0, 2, 0xe);
        sprites[1][1] = 0;
        sprites[1][2] = 0;
        sprites[1][3] = 0;
        break;
    case 2:
        sprites[0][0] = func_00025700(0xa, 0, 1, 0x68);
        sprites[0][1] = 0;
        sprites[0][2] = 0;
        sprites[0][3] = 0;
        sprites[1][0] = func_00025700(0xa, 0, 2, 0xf);
        sprites[1][1] = 0;
        sprites[1][2] = 0;
        sprites[1][3] = 0;
        break;
    }
}
