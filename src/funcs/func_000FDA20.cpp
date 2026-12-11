/* sym: ?func_00011C90@Object_000FDDC0@@UAEXXZ = 0x000FDA20 */
/* sym: ??0Object_000F96A0@@QAE@PAUNode@@HIHHIPBDHHHH@Z = 0x000F96A0 */
struct Game {
    int func_000128E0(int first, int last);
};

extern Game *data_0022FCE0;

struct Node {
    virtual ~Node();
    virtual void func_00011C90();
    virtual void func_00011C90_1();
    virtual void func_00011C80(int argument);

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

    Node *func_00011BD0();
    void func_00011BE0(Node *node);
    void func_00011C20(Node *node);
};

struct Place_000FDDF0 {
    float x;
    float y;
};

extern Place_000FDDF0 data_0021FEC0[];

struct Object_000F96A0 : Node {
    Object_000F96A0(Node *owner, int id, unsigned int flags, int x, int y, unsigned int color, const char *text,
                    int first, int second, int third, int last);

    char unknown_40[0x164];
};

struct Object_000FDF30 {
    void func_000FE370(int kind);
};

struct Object_000FDDC0 : Node {
    virtual ~Object_000FDDC0();
    virtual void func_00011C90();

    int unknown_040;
    const char *text;
    char unknown_048[0x1c];
    unsigned int state;
    int unknown_068;
    int value_6c;
    int value_70;
    int value_74;
    int marker;
    unsigned int kind;
    unsigned int flags_80;
    int unknown_084;
    int textId;
};

// State machine for Object_000FDDC0: states 0/1 spawn the child Object_000F96A0 text node at data_0021FEC0[kind],
// state 2 transitions to 4 (bit 31) or 3 (bit 28), state 3 re-arms bit 29 and returns to 2, state 4 waits for bit 30
// to clear before state 5 notifies the parent (func_000FE370) and unlinks this node and its child.
void Object_000FDDC0::func_00011C90()
{
    switch (state) {
    case 0:
        state = 0;
    case 1:
        state = 2;
        flags_80 |= 0x20000000;
        textId = data_0022FCE0->func_000128E0(0x1208, 0x1288);
        switch (kind) {
        case 0:
            new Object_000F96A0(this, textId, 4, *(int *)&data_0021FEC0[kind].x, *(int *)&data_0021FEC0[kind].y,
                                0xffffff, text, value_6c, value_70, value_74, 0);
            break;
        case 1:
            new Object_000F96A0(this, textId, 4, *(int *)&data_0021FEC0[kind].x, *(int *)&data_0021FEC0[kind].y,
                                0, text, value_6c, value_70, value_74, 0);
            break;
        case 2:
            new Object_000F96A0(this, textId, 4, *(int *)&data_0021FEC0[kind].x, *(int *)&data_0021FEC0[kind].y,
                                0xffffff, text, value_6c, value_70, value_74, 0xc0000000);
            break;
        case 3:
            new Object_000F96A0(this, textId, 4, *(int *)&data_0021FEC0[kind].x, *(int *)&data_0021FEC0[kind].y,
                                0xffffff, text, value_6c, value_70, value_74, 0);
            break;
        case 4:
            new Object_000F96A0(this, textId, 4, *(int *)&data_0021FEC0[kind].x, *(int *)&data_0021FEC0[kind].y,
                                0xffffff, text, value_6c, value_70, value_74, 0);
            break;
        case 5:
            new Object_000F96A0(this, textId, 4, *(int *)&data_0021FEC0[kind].x, *(int *)&data_0021FEC0[kind].y,
                                0xffffff, text, value_6c, value_70, value_74, 0x80000000);
            break;
        }
        break;
    case 2:
        if (flags_80 & 0x80000000) {
            unknown_068 = 0;
            state = 4;
        } else if (flags_80 & 0x10000000) {
            unknown_068 = 0;
            state = 3;
        }
        break;
    case 3:
        state = 2;
        flags_80 |= 0x20000000;
        break;
    case 4:
        if (!(flags_80 & 0x40000000)) {
            state = 5;
        }
        break;
    case 5: {
        Object_000FDF30 *owner = (Object_000FDF30 *)func_00011BD0();
        owner->func_000FE370(kind);
        func_00011BE0(this);
        func_00011C20(child);
        break;
    }
    }
}
