/* const: 0x4b134 */
/* sym: ??0Object_0001DA20@@QAE@PAUNode@@HI@Z = 0x0001DAF0 */
/* sym: ??0Object_000667D0@@QAE@PAUNode@@HI@Z = 0x00066870 */
/* sym: ??0Object_0003C2B0@@QAE@PAUNode@@HI@Z = 0x0003C150 */
/* const: 0x10003 */
int func_00025680();
int func_000256A0(unsigned int index, int argument);
int func_000256C0(unsigned int index, int argument);
int func_0006F1B0();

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

struct Game {
    void *func_000128C0(int id);
};

extern Game *data_0022FCE0;

// The node 0x1289 (0x9c bytes).
struct Object_0001DA20 {
    Object_0001DA20(Node *owner, int id, unsigned int flags);

    char unknown_00[0x9c];
};

// The node 0x1def kept at 0x251F24 (0xc0 bytes).
struct Object_000667D0 {
    Object_000667D0(Node *owner, int id, unsigned int flags);

    char unknown_00[0xc0];
};

extern Object_000667D0 *data_00251F24;

// The node 0x1166 (0x4b134 bytes).
struct Object_0003C2B0 {
    Object_0003C2B0(Node *owner, int id, unsigned int flags);

    char unknown_00[0x4b134];
};

struct Object_0007C250 : Node {
    char unknown_44[4];
    int state;

    void func_0007BE30();
};

// State handler 0 of the table at 0x20D2B8: makes node 0x1289 under this object unless it exists; starts need 0x17
// (unless held back, func_00025680) and once it is ready makes node 0x1def (0x251F24) unless there is one; starts need
// 0x11 the same way and once it is ready makes node 0x1166 under node 0x1289 unless it exists and goes to state 3 when
// func_0006F1B0 says so, else state 1.
void Object_0007C250::func_0007BE30()
{
    if (!data_0022FCE0->func_000128C0(0x1289)) {
        new Object_0001DA20(this, 0x1289, 0x10003);
    }
    if (!func_000256C0(0x17, 0) && !func_00025680()) {
        func_000256A0(0x17, 0);
    }
    if (func_000256C0(0x17, 0) && !data_00251F24) {
        data_00251F24 = new Object_000667D0(this, 0x1def, 0x10003);
    }
    if (!func_000256C0(0x11, 0) && !func_00025680()) {
        func_000256A0(0x11, 0);
    }
    if (func_000256C0(0x11, 0)) {
        if (!data_0022FCE0->func_000128C0(0x1166)) {
            new Object_0003C2B0((Node *)data_0022FCE0->func_000128C0(0x1289), 0x1166, 0x100);
        }
        state = func_0006F1B0() ? 3 : 1;
    }
}
