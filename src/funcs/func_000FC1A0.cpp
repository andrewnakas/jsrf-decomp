/* sym: ??1Node@@UAE@XZ = 0x00011000 */
/* sym: ??1Object_000FBFD0@@UAE@XZ = 0x000FC1A0 */
/* sym: ?func_00011C90@Object_000FBFD0@@UAEXXZ = 0x000FC250 */
/* sym: ?func_00011C80@Object_000FBFD0@@UAEXH@Z = 0x000FC370 */
/* sym: ?func_00011C90_2@Object_000FBFD0@@UAEXXZ = 0x000AECC0 */
/* sym: ?func_00011C80_1@Object_000FBFD0@@UAEXH@Z = 0x000B3DE0 */
/* sym: ?func_00011C90_4@Object_000FBFD0@@UAEXXZ = 0x000AECC0 */
/* sym: ?func_00011C80_2@Object_000FBFD0@@UAEXH@Z = 0x000B3DE0 */
/* sym: ?func_00011C90_6@Object_000FBFD0@@UAEXXZ = 0x000AECC0 */
/* sym: ?func_00011C80_3@Object_000FBFD0@@UAEXH@Z = 0x000B3DE0 */
/* sym: ?func_00011C90_8@Object_000FBFD0@@UAEXXZ = 0x000AECC0 */
/* sym: ?func_00011C80_4@Object_000FBFD0@@UAEXH@Z = 0x000B3DE0 */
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

    Node(Node *parent, int id, unsigned int mask);
    Node *func_00011BD0();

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

struct Vector3 {
    float x;
    float y;
    float z;
};

struct Game {
    void *func_000128C0(int id);
};

extern Game *data_0022FCE0;

// The objects with ids 0x115e to 0x1162 (table 0x1D2020).
struct Object_00107FE0 {
    void func_001077C0(int index);
};

// The parent's ids at 0xb0 and 0xb8.
struct Parent_000FBFD0 : Node {
    char unknown_040[0x70];
    int id_b0;
    char unknown_0b4[4];
    int id_b8;
};

struct Sprite_000FC630;

// The class whose table is at 0x1D1B68 (destructor func_000FC1A0); its constructor runs entry `mode` (at 0x58) of the
// member-function table at 0x21FDA8 on itself.
struct Object_000FBFD0 : Node {
    Object_000FBFD0(Node *parent, int id, unsigned int mask, int kind, int *result, unsigned int flags, int value);
    virtual ~Object_000FBFD0();
    virtual void func_00011C90();
    virtual void func_00011C80(int argument);
    virtual void func_00011C90_2();
    virtual void func_00011C80_1(int argument);
    virtual void func_00011C90_4();
    virtual void func_00011C80_2(int argument);
    virtual void func_00011C90_6();
    virtual void func_00011C80_3(int argument);
    virtual void func_00011C90_8();
    virtual void func_00011C80_4(int argument);

    int unknown_040;
    unsigned int bits;
    Vector3 position;
    int kind;
    int mode;
    unsigned int flags_5c;
    Sprite_000FC630 *sprite_60;
    Sprite_000FC630 *sprite_64;
    Sprite_000FC630 *sprite_68;
    Sprite_000FC630 *sprite_6c;
    char unknown_070[4];
    float alpha;
    char unknown_078[4];
    Sprite_000FC630 *sprite_7c;
    Sprite_000FC630 *sprite_80;
    Sprite_000FC630 *sprite_84;
    Sprite_000FC630 *sprite_88;
    int value_8c;
    float fade;
    int value_94;
    int value_98;
    int *result;
    int value_a0;
    int ownerValue;
    float scale;
};

// With flag 0x1000000 at 0x5c, clears id 0x10 (func_001077C0) of its 0x115e-range owner: the parent itself (flag
// 0x8000000) or the object whose id the parent keeps at 0xb8 (0x4000000) or 0xb0 (0x2000000).
Object_000FBFD0::~Object_000FBFD0()
{
    if (flags_5c & 0x1000000) {
        Object_00107FE0 *owner;
        if (flags_5c & 0x8000000) {
            owner = (Object_00107FE0 *)func_00011BD0();
            if (owner)
                owner->func_001077C0(0x10);
        } else if (flags_5c & 0x4000000) {
            owner = (Object_00107FE0 *)data_0022FCE0->func_000128C0(((Parent_000FBFD0 *)func_00011BD0())->id_b8);
            if (owner)
                owner->func_001077C0(0x10);
        } else if (flags_5c & 0x2000000) {
            owner = (Object_00107FE0 *)data_0022FCE0->func_000128C0(((Parent_000FBFD0 *)func_00011BD0())->id_b0);
            if (owner)
                owner->func_001077C0(0x10);
        }
    }
}
