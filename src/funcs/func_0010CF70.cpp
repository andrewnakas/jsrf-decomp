/* sym: ??0Object_0010CF70@@QAE@PAUNode@@HIH@Z = 0x0010CF70 */
/* sym: ??1Object_0010CF70@@UAE@XZ = 0x0010D300 */
/* sym: ??0Node@@QAE@PAU0@HI@Z = 0x00012100 */
/* sym: ??1Node@@UAE@XZ = 0x00011000 */
/* sym: ?func_00011C90@Object_0010CF70@@UAEXXZ = 0x0010D380 */
/* sym: ?func_00011C80@Object_0010CF70@@UAEXH@Z = 0x0010D480 */
/* sym: ?func_00011C90_2@Object_0010CF70@@UAEXXZ = 0x000AECC0 */
/* sym: ?func_00011C90_4@Object_0010CF70@@UAEXXZ = 0x000AECC0 */
/* sym: ?func_00011C90_6@Object_0010CF70@@UAEXXZ = 0x000AECC0 */
/* sym: ?func_00011C90_8@Object_0010CF70@@UAEXXZ = 0x000AECC0 */
struct Node {
    Node(Node *parent, int id, unsigned int mask);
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

    void func_00011BE0(Node *node);
    void func_00011C20(Node *node);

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
    void *func_000128C0(int id);
};

extern Game *data_0022FCE0;

struct Object_00107FE0 {
    int func_001084E0(int index);
};

void *func_00025700(unsigned int index, int first, int second, int third);

struct Object_0006E130 {
    int func_0006E130(int texture);
};

extern Object_0006E130 data_00252790;

struct Interface_0010CF70 {
    virtual long __stdcall slot0();
    virtual long __stdcall slot1();
    virtual long __stdcall slot2();
};

struct Interface_00251D74 {
    virtual long __stdcall slot0();
    virtual long __stdcall slot1();
    virtual long __stdcall slot2();
    virtual long __stdcall slot3();
    virtual long __stdcall slot4();
    virtual long __stdcall slot5();
    virtual long __stdcall slot6();
    virtual long __stdcall slot7();
    virtual long __stdcall slot8();
    virtual long __stdcall slot9(int first, int second, Interface_0010CF70 **result);
};

extern Interface_00251D74 *data_00251D74;

extern float data_00220858;
extern float data_0022085C;
extern float data_00220860;
extern float data_00220864;
extern float data_00220868;
extern float data_0022086C;
extern float data_00220870;
extern float data_00220874;
extern float data_00220878;
extern float data_0022087C;
extern float data_00220880;
extern float data_00220884;
extern float data_00220948;
extern float data_0022094C;
extern float data_00220950;
extern float data_00220954;
extern float data_002209D8;
extern float data_002209DC;
extern float data_002209E0;
extern float data_002209E4;

struct Corner_0010CF70 {
    float x;
    float y;
    unsigned int color;
    unsigned int tint;
    float u;
    float v;
};

// The child of Node whose table is at 0x1D2328 (destructor func_0010D300).
struct Object_0010CF70 : Node {
    Object_0010CF70(Node *parent, int id, unsigned int mask, int ownerId);
    virtual ~Object_0010CF70();
    virtual void func_00011C90();
    virtual void func_00011C80(int argument);
    virtual void func_00011C90_2();
    virtual void func_00011C90_4();
    virtual void func_00011C90_6();
    virtual void func_00011C90_8();

    int unknown_040;
    Interface_0010CF70 *first;
    Corner_0010CF70 quad0[4];
    Corner_0010CF70 quad1[4];
    Corner_0010CF70 quad2[4];
    Interface_0010CF70 *second;
    Corner_0010CF70 quad3[4];
    int texture;
    float level;
    float limit;
    int owner;
};

// Initialises the gauge node: reads entries 2 and 3 from the owner, allocates two resources (10 and 1) from
// data_00251D74 (unlinking on failure), takes texture (0xa, 0, 0, 0), and fills the four corner quads.
Object_0010CF70::Object_0010CF70(Node *parent, int id, unsigned int mask, int ownerId)
    : Node(parent, id, mask)
{
    owner = ownerId;
    first = 0;
    second = 0;
    texture = -1;
    Object_00107FE0 *object = (Object_00107FE0 *)data_0022FCE0->func_000128C0(ownerId);
    float maxVal;
    *(int *)&maxVal = object->func_001084E0(2);
    limit = maxVal;
    float curVal;
    *(int *)&curVal = object->func_001084E0(3);
    level = curVal;
    if (data_00251D74->slot9(10, 0, &first) < 0) {
        func_00011BE0(this);
        func_00011C20(child);
        first = 0;
        return;
    }
    if (data_00251D74->slot9(1, 0, &second) < 0) {
        func_00011BE0(this);
        func_00011C20(child);
        second = 0;
        return;
    }
    texture = data_00252790.func_0006E130((int)func_00025700(0xa, 0, 0, 0));
    for (int i = 0; i < 4; i++) {
        quad0[i].color = 0xffffffff;
        quad0[i].tint = 0xffffff;
        quad1[i].color = 0xff0064be;
        quad1[i].tint = 0xffffff;
        quad2[i].color = 0xffffffff;
        quad2[i].tint = 0xffffff;
        quad3[i].color = 0xffffffff;
        quad3[i].tint = 0xffffff;
    }
    quad0[0].x = data_00220948;
    quad0[0].y = data_0022094C;
    quad0[1].x = quad0[0].x + data_002209D8;
    quad0[1].y = quad0[0].y;
    quad0[2].x = quad0[0].x;
    quad0[2].y = quad0[0].y + data_002209DC;
    quad0[3].x = quad0[1].x;
    quad0[3].y = quad0[2].y;
    quad0[0].u = data_00220868;
    quad0[0].v = data_0022086C;
    quad0[1].u = data_00220870;
    quad0[1].v = data_0022086C;
    quad0[2].u = data_00220868;
    quad0[2].v = data_00220874;
    quad0[3].u = data_00220870;
    quad0[3].v = data_00220874;

    quad3[0].x = data_00220950;
    quad3[0].y = data_00220954;
    quad3[1].x = quad3[0].x + data_002209E0;
    quad3[1].y = quad3[0].y;
    quad3[2].x = quad3[0].x;
    quad3[2].y = quad3[0].y + data_002209E4;
    quad3[3].x = quad3[1].x;
    quad3[3].y = quad3[2].y;
    quad3[0].u = data_00220878;
    quad3[0].v = data_0022087C;
    quad3[1].u = data_00220880;
    quad3[1].v = data_0022087C;
    quad3[2].u = data_00220878;
    quad3[2].v = data_00220884;
    quad3[3].u = data_00220880;
    quad3[3].v = data_00220884;

    quad1[0].x = quad0[0].x;
    quad1[0].y = quad0[0].y;
    quad1[2].x = quad0[0].x;
    quad1[2].y = quad0[2].y;
    quad1[0].u = data_00220858;
    quad1[0].v = data_0022085C;
    quad1[1].u = data_00220860;
    quad1[1].v = data_0022085C;
    quad1[2].u = data_00220858;
    quad1[2].v = data_00220864;
    quad1[3].u = data_00220860;
    quad1[3].v = data_00220864;
    float barX = quad1[0].x;
    quad1[1].x = barX;
    quad1[1].y = quad1[0].y;
    quad1[1].color = 0xff1dd484;
    quad1[3].x = barX;
    quad1[3].y = quad1[2].y;
    quad1[3].color = 0xff1dd484;
}
