/* sym: ?func_00011C90@Object_000AE970@@UAEXXZ = 0x000AE9D0 */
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

struct Object_00016200 {
    void func_000162A0(Item_000162A0 *item);
    void func_00017F60(Mesh_00017F60 *mesh);
};

extern Object_00016200 data_0022FCE8;

struct Object_0006A960 {
    int func_0006AAA0(Vector3 *position, int index);
    float func_0006AC40(Vector3 *position, int hint);
};

extern Object_0006A960 data_0020C6C0;

struct Motion_000AE9D0 {
    short unknown_00;
    short frameCount;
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

// One of 17 direct children of Node that share slots 4, 5, 6, 12 and 15 (table 0x1CD770).
struct Object_000AE970 : Node {
    virtual void func_00011C90();

    int unknown_040;
    unsigned int flags_44;
    char unknown_048[0x18];
    Vector3 scale;
    char unknown_06c[0x44];
    int area;
    float light;
    int active;
    char unknown_0bc[0x10];
    Motion_000AE9D0 *motion0;
    Motion_000AE9D0 *motion1;
    float frame0;
    float frame1;
    Vector3 position;
    int angles[3];
    Vector3 savedScale;
    Vector3 offset;
    char unknown_10c[0x10];
    int alpha;
    char unknown_120[0x40];
    int value_160;
    int value_164;
    int value_168;
    unsigned int state;
    char unknown_170[4];
    Item_000162A0 item;
    char unknown_180[0x18];
    Mesh_00017F60 mesh;
};

// Slot 1: state machine (0 init/lighting, 1 idle, 2 open animation, 3 open hold, 4 close animation, 5 unlink)
// updating the collision mesh at 0x198 via data_0022FCE8 and stepping both motion frames at 0xd4/0xd8.
void Object_000AE970::func_00011C90()
{
    switch (state) {
    case 0:
        state = 1;
        savedScale.x = scale.x;
        savedScale.y = scale.y;
        savedScale.z = scale.z;
        offset.x = 0.0f;
        offset.y = 0.0f;
        offset.z = 0.0f;
        alpha = 0xff;
        value_168 = 0;
        value_160 = 0;
        value_164 = 0;
        if (mesh.parts) {
            data_0022FCE8.func_00017F60(&mesh);
            mesh.parts->position.x = position.x;
            mesh.parts->position.y = position.y;
            mesh.parts->position.z = position.z;
            mesh.parts->offset = offset;
            item.value_04 = 3;
            item.flags = 0x800;
            item.mesh = &mesh;
            data_0022FCE8.func_000162A0(&item);
        }
        area = data_0020C6C0.func_0006AAA0(&position, area);
        light = data_0020C6C0.func_0006AC40(&position, area);
    case 1:
        if (active && mesh.parts) {
            data_0022FCE8.func_00017F60(&mesh);
            data_0022FCE8.func_000162A0(&item);
        }
        break;
    case 2:
        frame0 += 1.0f;
        frame1 += 1.0f;
        if (frame0 >= (float)motion0->frameCount) {
            frame0 = (float)motion0->frameCount - 1.0f;
            flags_44 |= 0x20000000;
        }
        if (frame1 >= (float)motion1->frameCount) {
            frame1 = (float)motion1->frameCount - 1.0f;
            flags_44 |= 0x10000000;
        }
        if ((flags_44 & 0x20000000) && (flags_44 & 0x10000000)) {
            state = 3;
        }
        data_0022FCE8.func_00017F60(&mesh);
        data_0022FCE8.func_000162A0(&item);
        break;
    case 3:
        data_0022FCE8.func_00017F60(&mesh);
        data_0022FCE8.func_000162A0(&item);
        break;
    case 4:
        frame0 -= 1.0f;
        frame1 -= 1.0f;
        if (frame0 <= 0.0f) {
            frame0 = 0.0f;
            flags_44 |= 0x20000000;
        }
        if (frame1 <= 0.0f) {
            frame1 = 0.0f;
            flags_44 |= 0x10000000;
        }
        if ((flags_44 & 0x20000000) && (flags_44 & 0x10000000)) {
            state = 1;
        }
        break;
    case 5:
        func_00011BE0(this);
        func_00011C20(child);
        break;
    }
}
