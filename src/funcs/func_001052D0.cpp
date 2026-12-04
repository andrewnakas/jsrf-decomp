/* sym: ??0Object_001052D0@@QAE@PAUNode@@HIH@Z = 0x001052D0 */
/* sym: ??1Object_001052D0@@UAE@XZ = 0x00105A00 */
/* sym: ??0Node@@QAE@PAU0@HI@Z = 0x00012100 */
/* sym: ??1Node@@UAE@XZ = 0x00011000 */
void *func_00025700(unsigned int index, int first, int second, int third);

struct Object_0006E130 {
    int func_0006E130(int id);
};

extern Object_0006E130 data_00252790;

struct Game {
    int func_000127E0(int index);
    void *func_000128C0(int id);
};

extern Game *data_0022FCE0;

struct Object_00107FE0 {
    int func_00107AB0();
    int func_001084E0(int index);
};

struct Vector3 {
    float x;
    float y;
    float z;
};

struct Interface_001052D0 {
    virtual long __stdcall slot0();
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
    virtual long __stdcall slot9(int first, int second, Interface_001052D0 **result);
};

extern Interface_00251D74 *data_00251D74;

struct Corner_001060B0 {
    float x;
    float y;
    unsigned int color;
    unsigned int tint;
    float u;
    float v;
};

struct Point_001052D0 {
    float x;
    float y;
};

struct Rect_001052D0 {
    float left;
    float top;
    float right;
    float bottom;
};

// The 0x20-byte layouts: a position, its texture rectangle and its size.
struct Layout_001060B0 {
    float x;
    float y;
    Rect_001052D0 uv;
    float width;
    float height;
};

extern Vector3 data_00220558[][4];
extern Point_001052D0 data_00220928[];
extern Point_001052D0 data_002209B8[];
extern Rect_001052D0 data_00220828[];
extern float data_00220648[];
extern Layout_001060B0 data_00220498[];

struct Node {
    Node(Node *owner, int id, unsigned int flags);
    virtual ~Node();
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
    char unknown_34[0xc];
};

struct Object_001052D0 : Node {
    Object_001052D0(Node *owner, int id, unsigned int flags, int ownerId);
    virtual ~Object_001052D0();

    int unknown_040;
    Interface_001052D0 *resource;
    Corner_001060B0 quads[6][4];
    int texture;
    int unknown_28c;
    int scale;
    float unknown_294;
    float unknown_298;
    float unknown_29c;
    int unknown_2a0;
    int view;
    int style;
    int kind;
    unsigned int pips;
    int ownerId;
};

// Reads the owner's view and sizes, picks the small or large layout (12 / 3 / 30 pips when func_000127E0(12) is
// above 1), makes the 0x33-byte resource at 0x44 (unlinks the node when that fails) and lays out the six quads.
Object_001052D0::Object_001052D0(Node *owner, int id, unsigned int flags, int ownerId)
    : Node(owner, id, flags)
{
    this->ownerId = ownerId;
    resource = 0;
    texture = -1;
    unknown_28c = 0;
    Object_00107FE0 *object = (Object_00107FE0 *)data_0022FCE0->func_000128C0(ownerId);
    unknown_298 = (float)(unsigned int)object->func_001084E0(0);
    unknown_294 = unknown_29c = (float)(unsigned int)object->func_001084E0(1);
    view = object->func_00107AB0();
    scale = object->func_001084E0(0x10);
    style = 0;
    kind = 0;
    pips = 0x2e;
    if ((unsigned int)data_0022FCE0->func_000127E0(12) > 1) {
        style = 12;
        kind = 3;
        pips = 0x1e;
    }
    if (data_00251D74->slot9(0x33, 0, &resource) < 0) {
        func_00011BE0(this);
        func_00011C20(child);
        resource = 0;
        return;
    }
    texture = data_00252790.func_0006E130((int)func_00025700(10, 0, 0, 0));
    for (int i = 0; i < 4; i++) {
        quads[0][i].color = 0xffffffff;
        quads[0][i].tint = 0xffffff;
        quads[1][i].color = 0xff000000;
        quads[1][i].tint = 0;
        quads[2][i].color = 0xffffc800;
        quads[2][i].tint = 0xffffc800;
        quads[3][i].color = 0xffffffff;
        quads[3][i].tint = 0xffffff;
        quads[4][i].color = 0xffffffff;
        quads[4][i].tint = 0xffffff;
        quads[5][i].color = 0xffffffff;
        quads[5][i].tint = 0xffffff;
    }

    quads[0][0].x = data_00220558[data_0022FCE0->func_000127E0(12)][view].x + data_00220928[style].x;
    quads[0][0].y = data_00220558[data_0022FCE0->func_000127E0(12)][view].y + data_00220928[style].y;
    quads[0][1].x = data_002209B8[style].x + quads[0][0].x;
    quads[0][1].y = quads[0][0].y;
    quads[0][2].x = quads[0][0].x;
    quads[0][2].y = data_002209B8[style].y + quads[0][0].y;
    quads[0][3].x = quads[0][1].x;
    quads[0][3].y = quads[0][2].y;
    quads[0][0].u = data_00220828[style].left;
    quads[0][0].v = data_00220828[style].top;
    quads[0][1].u = data_00220828[style].right;
    quads[0][1].v = data_00220828[style].top;
    quads[0][2].u = data_00220828[style].left;
    quads[0][2].v = data_00220828[style].bottom;
    quads[0][3].u = data_00220828[style].right;
    quads[0][3].v = data_00220828[style].bottom;

    quads[1][0].x = data_00220558[data_0022FCE0->func_000127E0(12)][view].x + data_00220928[style].x;
    quads[1][0].y = data_00220558[data_0022FCE0->func_000127E0(12)][view].y + data_00220928[style].y;
    float width = data_002209B8[style].x;
    quads[1][1].x = width * data_00220648[scale] + quads[1][0].x;
    quads[1][1].y = quads[1][0].y;
    quads[1][2].x = quads[1][0].x;
    quads[1][2].y = data_002209B8[style].y + quads[1][0].y;
    quads[1][3].x = quads[1][1].x;
    quads[1][3].y = quads[1][2].y;
    quads[1][0].u = data_00220828[style].left;
    quads[1][0].v = data_00220828[style].top;
    quads[1][1].u = data_00220828[style].right;
    quads[1][1].v = data_00220828[style].top;
    quads[1][2].u = data_00220828[style].left;
    quads[1][2].v = data_00220828[style].bottom;
    quads[1][3].u = data_00220828[style].right;
    quads[1][3].v = data_00220828[style].bottom;

    quads[2][0].x = quads[0][0].x;
    quads[2][0].y = quads[0][0].y;
    quads[2][2].x = quads[0][2].x;
    quads[2][2].y = quads[0][2].y;
    quads[2][0].u = data_00220828[style + 1].left;
    quads[2][0].v = data_00220828[style + 1].top;
    quads[2][1].u = data_00220828[style + 1].right;
    quads[2][1].v = data_00220828[style + 1].top;
    quads[2][2].u = data_00220828[style + 1].left;
    quads[2][2].v = data_00220828[style + 1].bottom;
    quads[2][3].u = data_00220828[style + 1].right;
    quads[2][3].v = data_00220828[style + 1].bottom;

    quads[3][0].u = data_00220498[kind + 1].uv.left;
    quads[3][0].v = data_00220498[kind + 1].uv.top;
    quads[3][1].u = data_00220498[kind + 1].uv.right;
    quads[3][1].v = data_00220498[kind + 1].uv.top;
    quads[3][2].u = data_00220498[kind + 1].uv.left;
    quads[3][2].v = data_00220498[kind + 1].uv.bottom;
    quads[3][3].u = data_00220498[kind + 1].uv.right;
    quads[3][3].v = data_00220498[kind + 1].uv.bottom;

    quads[4][0].x = data_00220558[data_0022FCE0->func_000127E0(12)][view].x + data_00220498[kind].x;
    quads[4][0].y = data_00220558[data_0022FCE0->func_000127E0(12)][view].y + data_00220498[kind].y;
    quads[4][1].x = data_00220498[kind].width + quads[4][0].x;
    quads[4][1].y = quads[4][0].y;
    quads[4][2].x = quads[4][0].x;
    quads[4][2].y = data_00220498[kind].height + quads[4][0].y;
    quads[4][3].x = quads[4][1].x;
    quads[4][3].y = quads[4][2].y;
    quads[4][0].u = data_00220498[kind].uv.left;
    quads[4][0].v = data_00220498[kind].uv.top;
    quads[4][1].u = data_00220498[kind].uv.right;
    quads[4][1].v = data_00220498[kind].uv.top;
    quads[4][2].u = data_00220498[kind].uv.left;
    quads[4][2].v = data_00220498[kind].uv.bottom;
    quads[4][3].u = data_00220498[kind].uv.right;
    quads[4][3].v = data_00220498[kind].uv.bottom;

    quads[5][0].x = data_00220558[data_0022FCE0->func_000127E0(12)][view].x + data_00220498[kind + 2].x;
    quads[5][0].y = data_00220558[data_0022FCE0->func_000127E0(12)][view].y + data_00220498[kind + 2].y;
    quads[5][1].x = data_00220498[kind + 2].width + quads[5][0].x;
    quads[5][1].y = quads[5][0].y;
    quads[5][2].x = quads[5][0].x;
    quads[5][2].y = data_00220498[kind + 2].height + quads[5][0].y;
    quads[5][3].x = quads[5][1].x;
    quads[5][3].y = quads[5][2].y;
    quads[5][0].u = data_00220498[kind + 2].uv.left;
    quads[5][0].v = data_00220498[kind + 2].uv.top;
    quads[5][1].u = data_00220498[kind + 2].uv.right;
    quads[5][1].v = data_00220498[kind + 2].uv.top;
    quads[5][2].u = data_00220498[kind + 2].uv.left;
    quads[5][2].v = data_00220498[kind + 2].uv.bottom;
    quads[5][3].u = data_00220498[kind + 2].uv.right;
    quads[5][3].v = data_00220498[kind + 2].uv.bottom;
}
