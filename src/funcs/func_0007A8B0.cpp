/* sym: ??0Object_00079B50@@QAE@PAUNode@@HIH@Z = 0x0007A8B0 */
/* sym: ??1Object_00079B50@@UAE@XZ = 0x00079B50 */
/* sym: ??0Object_00012170@@QAE@PAUNode@@HI@Z = 0x00012170 */
/* sym: ??1Object_00012170@@UAE@XZ = 0x000121D0 */
/* sym: ?func_00011C90_8@Object_00079B50@@UAEXXZ = 0x0007AB40 */
/* sym: ?func_00011C80_4@Object_00079B50@@UAEXH@Z = 0x00079BE0 */
struct Vector3 {
    float x;
    float y;
    float z;
};

struct Game {
    void *func_000128C0(int id);
    void func_000127C0(int index, unsigned int value);
};

extern Game *data_0022FCE0;
extern Vector3 data_00220A58;

void *func_00025700(unsigned int index, int first, int second, int third);

struct Object_000FEDB0 {
    void func_000FF060(int set);
};

struct Sprite_0007A8B0 {
    char unknown_00[0x24];
    unsigned int flags;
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
    char unknown_34[0x10];
};

struct Object_00012170 : Node {
    Object_00012170(Node *owner, int id, unsigned int flags);
    virtual ~Object_00012170();

    char unknown_44[0x50];
    int unknown_94;
};

// The node class whose table is at 0x1CCDE8 (destructor 0x79B50).
struct Object_00079B50 : Object_00012170 {
    Object_00079B50(Node *owner, int id, unsigned int flags, int value);
    virtual ~Object_00079B50();
    virtual void func_00011C90_8();
    virtual void func_00011C80_4(int argument);

    int value;
    Sprite_0007A8B0 *sprites[4];
    void *models[4];
    int unknown_bc;
    int unknown_c0;
    int unknown_c4;
    Vector3 position;
    int unknown_d4;
    int unknown_d8;
    int unknown_dc;
    int color[3];
    int unknown_ec;
    int unknown_f0;
    char unknown_f4[0x50];
};

// Clears game flags 0x1a1/0x1ae/0x19b..0x19d, marks object 0x1163 active, loads four sprites (0xf0..0xf3) and four
// models (0x28..0x2b) from set 0xa, copies the default position at 0x220A58, sets sprite flags, and resets state.
Object_00079B50::Object_00079B50(Node *owner, int id, unsigned int flags, int value)
    : Object_00012170(owner, id, flags)
{
    data_0022FCE0->func_000127C0(0x1a1, 0);
    data_0022FCE0->func_000127C0(0x1ae, 0);
    data_0022FCE0->func_000127C0(0x19b, 0);
    data_0022FCE0->func_000127C0(0x19c, 0);
    data_0022FCE0->func_000127C0(0x19d, 0);
    Object_000FEDB0 *object = (Object_000FEDB0 *)data_0022FCE0->func_000128C0(0x1163);
    if (object) {
        object->func_000FF060(1);
    }
    this->value = value;
    sprites[0] = (Sprite_0007A8B0 *)func_00025700(0xa, 0, 1, 0xf0);
    sprites[1] = (Sprite_0007A8B0 *)func_00025700(0xa, 0, 1, 0xf1);
    sprites[2] = (Sprite_0007A8B0 *)func_00025700(0xa, 0, 1, 0xf2);
    sprites[3] = (Sprite_0007A8B0 *)func_00025700(0xa, 0, 1, 0xf3);
    models[0] = func_00025700(0xa, 0, 2, 0x28);
    models[1] = func_00025700(0xa, 0, 2, 0x29);
    models[2] = func_00025700(0xa, 0, 2, 0x2a);
    models[3] = func_00025700(0xa, 0, 2, 0x2b);
    position.x = data_00220A58.x;
    position.y = data_00220A58.y;
    position.z = data_00220A58.z;
    for (int i = 0; i < 4; i++) {
        if (sprites[i]) {
            sprites[i]->flags &= ~1;
            sprites[i]->flags |= 1;
            sprites[i]->flags &= ~8;
        }
    }
    unknown_c4 = 0;
    for (int j = 0; j < 3; j++) {
        color[j] = 0xff;
    }
    unknown_d4 = 0;
    unknown_d8 = 0;
    unknown_bc = 0;
    unknown_c0 = 0;
    unknown_dc = 0;
    unknown_ec = 0;
    unknown_f0 = 0;
}
