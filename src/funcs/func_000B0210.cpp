/* sym: ?func_00011C90@Object_000B0190@@UAEXXZ = 0x000B0210 */

struct Vector3 {
    float x;
    float y;
    float z;
};

struct Part_00017F60 {
    Vector3 position;
    int unknown_0c;
    Vector3 offset;
};

struct Mesh_00017F60 {
    Part_00017F60 *parts;
};

struct Item_000162A0 {
    int flags;
    int value_04;
    Mesh_00017F60 *mesh;
};

struct Item_00016200;

struct Object_00016200 {
    void func_00016240(Item_00016200 *item);
    void func_000162A0(Item_000162A0 *item);
    void func_00017F60(Mesh_00017F60 *mesh);
    void func_0001D940(void **reference);
};

extern Object_00016200 data_0022FCE8;

struct Object_0006A960 {
    int func_0006AAA0(Vector3 *position, int index);
    float func_0006AC40(Vector3 *position, int hint);
};

extern Object_0006A960 data_0020C6C0;

struct Game {
    char unknown_0000[0x87e4];
    int unknown_87e4;
};

extern Game *data_0022FCE0;

void __fastcall func_001BA9C0();
void func_001BA8A0();
void __fastcall func_001BAAA0(float *vector);
void __fastcall func_001BAC50(int *angles, int order);
void __fastcall func_001BB270(float *scale);
void __fastcall func_001BAA50();

struct Motion_000B0210 {
    short unknown_00;
    short frameCount;
};

struct Step_000B0210 {
    int limit;
    char unknown_04[0xc];
};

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

struct Object_000B0190 : Node {
    virtual void func_00011C90();

    char unknown_040[8];
    Vector3 initPos;
    int initAngles[3];
    Vector3 initScale;
    char unknown_06c[4];
    unsigned int entryFlags;
    int unknown_074;
    int count;
    char unknown_07c[0xc];
    int id_88;
    char unknown_08c[8];
    Step_000B0210 steps[8];
    char unknown_114[0x14];
    int area;
    float light;
    int active;
    char unknown_134[0x34];
    Motion_000B0210 *motions[10];
    float frame;
    int index;
    char unknown_198[0xc];
    Vector3 position;
    int angles[3];
    Vector3 scale;
    Vector3 pos_1c8;
    Vector3 pos_1d4;
    Vector3 offset;
    int alpha;
    char unknown_1f0[0x40];
    int value_230;
    int value_234;
    int timer_238;
    unsigned int mode;
    char unknown_240[4];
    Item_000162A0 item;
    char unknown_250[0x18];
    Mesh_00017F60 mesh;
    char unknown_26c[0x18];
    void **reference;
    int item_288;
};

// Slot 1: state machine (0 init/transform/lighting, 1 idle/collision/loop, 3 advance step, 4 fade out, 8 final motion
// clamp/loop, 10 unlink) updating collision mesh at +0x268 and finishing with data_0022FCE8.func_00016240(+0x288).
void Object_000B0190::func_00011C90()
{
    switch (mode) {
    case 0:
        position.x = initPos.x;
        position.y = initPos.y;
        position.z = initPos.z;
        angles[0] = initAngles[0];
        angles[1] = initAngles[1];
        angles[2] = initAngles[2];
        scale.x = initScale.x;
        scale.y = initScale.y;
        scale.z = initScale.z;
        pos_1c8.x = initPos.x;
        pos_1c8.y = initPos.y;
        pos_1c8.z = initPos.z;
        pos_1d4.x = initPos.x;
        pos_1d4.y = initPos.y;
        pos_1d4.z = initPos.z;
        offset.x = 0.0f;
        offset.y = 0.0f;
        offset.z = 0.0f;
        mode = 1;
        alpha = 0xff;
        timer_238 = 0;
        value_230 = 0;
        value_234 = 0;
        frame = 0.0f;
        mesh.parts->position.x = pos_1c8.x;
        mesh.parts->position.y = pos_1c8.y;
        mesh.parts->position.z = pos_1c8.z;
        mesh.parts->offset = offset;
        item.value_04 = 3;
        item.flags = 0x800;
        item.mesh = &mesh;
        func_001BA9C0();
        func_001BA8A0();
        func_001BAAA0(&initPos.x);
        func_001BAC50(initAngles, 0);
        func_001BB270(&initScale.x);
        data_0022FCE8.func_0001D940(reference);
        data_0022FCE8.func_0001D940(reference);
        func_001BAA50();
        area = data_0020C6C0.func_0006AAA0(&position, area);
        light = data_0020C6C0.func_0006AC40(&position, area);
        if (id_88 == 0x86b) {
            data_0022FCE0->unknown_87e4 = 0x3b3760;
        }
        if (entryFlags & 0x8000000) {
            mode = 3;
            break;
        }
    case 1:
        if (active) {
            if (!(entryFlags & 0x20000000)) {
                data_0022FCE8.func_00017F60(&mesh);
                data_0022FCE8.func_000162A0(&item);
            }
            if (motions[index]) {
                frame += 1.0f;
                if (frame >= (float)motions[index]->frameCount - 1.0f) {
                    frame = 0.0f;
                }
            }
        }
        break;
    case 3:
        if (++timer_238 >= steps[index].limit) {
            index++;
            frame = 0.0f;
            if (index >= count - 1) {
                mode = 8;
            }
            timer_238 = 0;
        }
        if (motions[index]) {
            frame += 1.0f;
            if (frame >= (float)motions[index]->frameCount - 1.0f) {
                frame = 0.0f;
            }
        }
        break;
    case 4:
        alpha -= 4;
        if (alpha < 0) {
            alpha = 0;
            mode = 0;
        }
        break;
    case 8:
        if (motions[index]) {
            frame += 1.0f;
            float last = (float)motions[index]->frameCount - 1.0f;
            if (frame >= last) {
                if (entryFlags & 0x10000000) {
                    frame = last;
                } else {
                    frame = 0.0f;
                }
            }
        }
        break;
    case 10:
        func_00011BE0(this);
        func_00011C20(child);
        break;
    }
    data_0022FCE8.func_00016240((Item_00016200 *)&item_288);
}
