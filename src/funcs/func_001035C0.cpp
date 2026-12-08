/* sym: ?func_00011C90@Object_00103040@@UAEXXZ = 0x001035C0 */
struct Node {
    virtual ~Node();
    virtual void func_00011C90();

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

    void func_00011BE0(Node *node);
    void func_00011C20(Node *node);
};

struct Game {
    int func_000127E0(int index);
    void *func_000128C0(int id);
};

extern Game *data_0022FCE0;

struct Object_00107FE0 {
    int func_001084E0(int index);
};

struct InfoData_00103040 {
    char unknown_00[0x10];
    int value;
};

struct Info_0004D460 {
    char unknown_000[0x114];
    InfoData_00103040 *data;
};

void func_0004EA50(Info_0004D460 *info);

struct Point_00102920 {
    float x;
    float y;
    float z;
};

struct Pair_00102920 {
    float x;
    float y;
};

struct Rect_00101F20 {
    float u0;
    float v0;
    float u1;
    float v1;
};

struct Rect_00103AE0 {
    float u0;
    float v0;
    float u1;
    float v1;
};

extern float data_00220350;
extern float data_00220354;
extern float data_00220358;
extern float data_0022035C;
extern Point_00102920 data_00220360[][4];
extern Rect_00101F20 data_002206A8[];
extern float data_00220888;
extern float data_0022088C;
extern float data_00220890;
extern float data_00220894;
extern Rect_00103AE0 data_00220898[];
extern float data_00220958;
extern float data_0022095C;
extern Pair_00102920 data_00220960[];
extern float data_002209E8;
extern float data_002209EC;
extern Pair_00102920 data_002209F0[];

struct Corner_00103AE0 {
    float x;
    float y;
    int index;
    unsigned int color;
    float u;
    float v;
};

struct Interface_00103040;

struct Object_00103040 : Node {
    virtual ~Object_00103040();
    virtual void func_00011C90();

    int unknown_040;
    Interface_00103040 *resource;
    int digit;
    int shown;
    int slot;
    Corner_00103AE0 quads[4][4];
    int texture;
    int count;
    int kind;
    int unknown_1e0;
    int state;
    int unknown_1e8;
    unsigned int alpha;
    int ownerId;
};

// Slot 1: polls the owner's entry 9 and updates the HUD quad positions and UVs according to state.
void Object_00103040::func_00011C90()
{
    Object_00107FE0 *owner = (Object_00107FE0 *)data_0022FCE0->func_000128C0(ownerId);
    digit = owner->func_001084E0(9);
    if (digit != shown) {
        state = 2;
    }
    switch (state) {
    case 0: {
        Info_0004D460 info;
        func_0004EA50(&info);
        slot = info.data->value;
        quads[2][0].u = data_002206A8[slot].u0;
        quads[2][0].v = data_002206A8[slot].v0;
        quads[2][1].u = data_002206A8[slot].u1;
        quads[2][1].v = data_002206A8[slot].v0;
        quads[2][2].u = data_002206A8[slot].u0;
        quads[2][2].v = data_002206A8[slot].v1;
        quads[2][3].u = data_002206A8[slot].u1;
        quads[2][3].v = data_002206A8[slot].v1;
        unknown_1e8 = 0;
        alpha = 0xff;
        shown = digit;
        state = 1;
    }
    case 1:
        quads[0][0].x = data_00220350 + data_00220360[data_0022FCE0->func_000127E0(0xc)][kind].x;
        quads[0][0].y = data_00220354 + data_00220360[data_0022FCE0->func_000127E0(0xc)][kind].y;
        quads[0][1].x = quads[0][0].x + 25.0f;
        quads[0][1].y = quads[0][0].y;
        quads[0][2].x = quads[0][0].x;
        quads[0][2].y = quads[0][0].y + 27.0f;
        quads[0][3].x = quads[0][1].x;
        quads[0][3].y = quads[0][2].y;

        quads[2][0].x = data_00220358 + data_00220360[data_0022FCE0->func_000127E0(0xc)][kind].x;
        quads[2][0].y = data_0022035C + data_00220360[data_0022FCE0->func_000127E0(0xc)][kind].y;
        quads[2][1].x = quads[2][0].x + 16.0f;
        quads[2][1].y = quads[2][0].y;
        quads[2][2].x = quads[2][0].x;
        quads[2][2].y = quads[2][0].y + 19.0f;
        quads[2][3].x = quads[2][1].x;
        quads[2][3].y = quads[2][2].y;
        quads[2][0].u = data_002206A8[slot].u0;
        quads[2][0].v = data_002206A8[slot].v0;
        quads[2][1].u = data_002206A8[slot].u1;
        quads[2][1].v = data_002206A8[slot].v0;
        quads[2][2].u = data_002206A8[slot].u0;
        quads[2][2].v = data_002206A8[slot].v1;
        quads[2][3].u = data_002206A8[slot].u1;
        quads[2][3].v = data_002206A8[slot].v1;

        quads[1][0].x = data_00220958 + data_00220360[data_0022FCE0->func_000127E0(0xc)][kind].x;
        quads[1][0].y = data_0022095C + data_00220360[data_0022FCE0->func_000127E0(0xc)][kind].y;
        quads[1][1].x = data_002209E8 + quads[1][0].x;
        quads[1][1].y = quads[1][0].y;
        quads[1][2].x = quads[1][0].x;
        quads[1][2].y = data_002209EC + quads[1][0].y;
        quads[1][3].x = quads[1][1].x;
        quads[1][3].y = quads[1][2].y;
        quads[1][0].u = data_00220888;
        quads[1][0].v = data_0022088C;
        quads[1][1].u = data_00220890;
        quads[1][1].v = data_0022088C;
        quads[1][2].u = data_00220888;
        quads[1][2].v = data_00220894;
        quads[1][3].u = data_00220890;
        quads[1][3].v = data_00220894;

        quads[3][0].x = data_00220960[0].x + data_00220360[data_0022FCE0->func_000127E0(0xc)][kind].x;
        quads[3][0].y = data_00220960[0].y + data_00220360[data_0022FCE0->func_000127E0(0xc)][kind].y;
        quads[3][1].x = data_002209F0[0].x + quads[3][0].x;
        quads[3][1].y = quads[3][0].y;
        quads[3][2].x = quads[3][0].x;
        quads[3][2].y = data_002209F0[0].y + quads[3][0].y;
        quads[3][3].x = quads[3][1].x;
        quads[3][3].y = quads[3][2].y;
        quads[3][0].u = data_00220898[0].u0;
        quads[3][0].v = data_00220898[0].v0;
        quads[3][1].u = data_00220898[0].u1;
        quads[3][1].v = data_00220898[0].v0;
        quads[3][2].u = data_00220898[0].u0;
        quads[3][2].v = data_00220898[0].v1;
        quads[3][3].u = data_00220898[0].u1;
        quads[3][3].v = data_00220898[0].v1;
        state = 2;
        break;
    case 3:
        func_00011BE0(this);
        func_00011C20(child);
        break;
    }
}
