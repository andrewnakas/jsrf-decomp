/* sym: ?func_00011C90@Object_001052D0@@UAEXXZ = 0x00105A60 */
struct Vector3 {
    float x;
    float y;
    float z;
};

struct Game {
    int func_000127E0(int index);
    void *func_000128C0(int id);
};

extern Game *data_0022FCE0;

struct Object_00107FE0 {
    int func_001084E0(int index);
};

struct Point_001052D0 {
    float x;
    float y;
};

struct Rect_001052D0 {
    float u0;
    float v0;
    float u1;
    float v1;
};

struct Layout_001060B0 {
    float x;
    float y;
    float u0;
    float v0;
    float u1;
    float v1;
    float width;
    float height;
};

extern Layout_001060B0 data_00220498[];
extern Layout_001060B0 data_002204B8[];
extern Layout_001060B0 data_002204D8[];
extern Vector3 data_00220558[][4];
extern Rect_001052D0 data_00220828[];
extern Point_001052D0 data_00220928[];
extern Point_001052D0 data_002209B8[];
extern float data_00220648[];

struct Corner_001060B0 {
    float x;
    float y;
    unsigned int color;
    unsigned int tint;
    float u;
    float v;
};

struct Interface_001052D0;

struct Node {
    virtual ~Node();
    virtual void func_00011C90();

    unsigned int flags;
    int id;
    unsigned int mask;
    float depth;
    char unknown_14[0x2c];
};

// The child of Node whose destructor is func_00105A00.
struct Object_001052D0 : Node {
    virtual ~Object_001052D0();
    virtual void func_00011C90();

    int unknown_040;
    Interface_001052D0 *resource;
    Corner_001060B0 quads[6][4];
    int texture;
    int state;
    int scaleIndex;
    float current;
    float maxValue;
    char unknown_29c[8];
    int view;
    int unknown_2a8;
    int kind;
    unsigned int pips;
    int ownerId;
};

// Slot 1: lays out the six boost/gauge HUD quads in states 0/1 and updates the gauge fill quad in state 2.
void Object_001052D0::func_00011C90()
{
    Object_00107FE0 *owner = (Object_00107FE0 *)data_0022FCE0->func_000128C0(ownerId);
    switch (state) {
    case 0:
        state = 1;
    case 1: {
        if ((unsigned int)data_0022FCE0->func_000127E0(0xc) > 1) {
            unknown_2a8 = 0xc;
            kind = 3;
            pips = 0x1e;
        }

        quads[0][0].x = data_00220558[data_0022FCE0->func_000127E0(0xc)][view].x + data_00220928[unknown_2a8].x;
        quads[0][0].y = data_00220558[data_0022FCE0->func_000127E0(0xc)][view].y + data_00220928[unknown_2a8].y;
        quads[0][1].x = data_002209B8[unknown_2a8].x + quads[0][0].x;
        quads[0][1].y = quads[0][0].y;
        quads[0][2].x = quads[0][0].x;
        quads[0][2].y = data_002209B8[unknown_2a8].y + quads[0][0].y;
        quads[0][3].x = quads[0][1].x;
        quads[0][3].y = quads[0][2].y;
        quads[0][0].u = data_00220828[unknown_2a8].u0;
        quads[0][0].v = data_00220828[unknown_2a8].v0;
        quads[0][1].u = data_00220828[unknown_2a8].u1;
        quads[0][1].v = data_00220828[unknown_2a8].v0;
        quads[0][2].u = data_00220828[unknown_2a8].u0;
        quads[0][2].v = data_00220828[unknown_2a8].v1;
        quads[0][3].u = data_00220828[unknown_2a8].u1;
        quads[0][3].v = data_00220828[unknown_2a8].v1;

        quads[1][0].x = data_00220558[data_0022FCE0->func_000127E0(0xc)][view].x + data_00220928[unknown_2a8].x;
        quads[1][0].y = data_00220558[data_0022FCE0->func_000127E0(0xc)][view].y + data_00220928[unknown_2a8].y;
        float width = data_002209B8[unknown_2a8].x;
        quads[1][1].x = quads[1][0].x + width * data_00220648[scaleIndex];
        quads[1][1].y = quads[1][0].y;
        quads[1][2].x = quads[1][0].x;
        quads[1][2].y = data_002209B8[unknown_2a8].y + quads[1][0].y;
        quads[1][3].x = quads[1][1].x;
        quads[1][3].y = quads[1][2].y;
        quads[1][0].u = data_00220828[unknown_2a8].u0;
        quads[1][0].v = data_00220828[unknown_2a8].v0;
        quads[1][1].u = data_00220828[unknown_2a8].u1;
        quads[1][1].v = data_00220828[unknown_2a8].v0;
        quads[1][2].u = data_00220828[unknown_2a8].u0;
        quads[1][2].v = data_00220828[unknown_2a8].v1;
        quads[1][3].u = data_00220828[unknown_2a8].u1;
        quads[1][3].v = data_00220828[unknown_2a8].v1;

        quads[2][0].x = quads[0][0].x;
        quads[2][0].y = quads[0][0].y;
        quads[2][2].x = quads[0][0].x;
        quads[2][2].y = quads[0][2].y;
        quads[2][0].u = data_00220828[unknown_2a8 + 1].u0;
        quads[2][0].v = data_00220828[unknown_2a8 + 1].v0;
        quads[2][1].u = data_00220828[unknown_2a8 + 1].u1;
        quads[2][1].v = data_00220828[unknown_2a8 + 1].v0;
        quads[2][2].u = data_00220828[unknown_2a8 + 1].u0;
        quads[2][2].v = data_00220828[unknown_2a8 + 1].v1;
        quads[2][3].u = data_00220828[unknown_2a8 + 1].u1;
        quads[2][3].v = data_00220828[unknown_2a8 + 1].v1;

        quads[3][0].u = data_002204B8[kind].u0;
        quads[3][0].v = data_002204B8[kind].v0;
        quads[3][1].u = data_002204B8[kind].u1;
        quads[3][1].v = data_002204B8[kind].v0;
        quads[3][2].u = data_002204B8[kind].u0;
        quads[3][2].v = data_002204B8[kind].v1;
        quads[3][3].u = data_002204B8[kind].u1;
        quads[3][3].v = data_002204B8[kind].v1;

        quads[4][0].x = data_00220498[kind].x + data_00220558[data_0022FCE0->func_000127E0(0xc)][view].x;
        quads[4][0].y = data_00220558[data_0022FCE0->func_000127E0(0xc)][view].y + data_00220498[kind].y;
        quads[4][1].x = data_00220498[kind].width + quads[4][0].x;
        quads[4][1].y = quads[4][0].y;
        quads[4][2].x = quads[4][0].x;
        quads[4][2].y = data_00220498[kind].height + quads[4][0].y;
        quads[4][3].x = quads[4][1].x;
        quads[4][3].y = quads[4][2].y;
        quads[4][0].u = data_00220498[kind].u0;
        quads[4][0].v = data_00220498[kind].v0;
        quads[4][1].u = data_00220498[kind].u1;
        quads[4][1].v = data_00220498[kind].v0;
        quads[4][2].u = data_00220498[kind].u0;
        quads[4][2].v = data_00220498[kind].v1;
        quads[4][3].u = data_00220498[kind].u1;
        quads[4][3].v = data_00220498[kind].v1;

        quads[5][0].x = data_00220558[data_0022FCE0->func_000127E0(0xc)][view].x + data_002204D8[kind].x;
        quads[5][0].y = data_00220558[data_0022FCE0->func_000127E0(0xc)][view].y + data_002204D8[kind].y;
        quads[5][1].x = data_002204D8[kind].width + quads[5][0].x;
        quads[5][1].y = quads[5][0].y;
        quads[5][2].x = quads[5][0].x;
        quads[5][2].y = data_002204D8[kind].height + quads[5][0].y;
        quads[5][3].x = quads[5][1].x;
        quads[5][3].y = quads[5][2].y;
        quads[5][0].u = data_002204D8[kind].u0;
        quads[5][0].v = data_002204D8[kind].v0;
        quads[5][1].u = data_002204D8[kind].u1;
        quads[5][1].v = data_002204D8[kind].v0;
        quads[5][2].u = data_002204D8[kind].u0;
        quads[5][2].v = data_002204D8[kind].v1;
        quads[5][3].u = data_002204D8[kind].u1;
        quads[5][3].v = data_002204D8[kind].v1;

        state = 2;
        break;
    }
    case 2:
        current = (float)(unsigned int)owner->func_001084E0(1);
        if (current > maxValue) {
            current = maxValue;
        }
        quads[2][1].x = (data_002209B8[unknown_2a8].x * (data_00220648[scaleIndex] * (current / maxValue))) + quads[2][0].x;
        quads[2][1].y = quads[2][0].y;
        quads[2][3].x = quads[2][1].x;
        quads[2][3].y = quads[2][2].y;
        break;
    }
}
