/* sym: ?func_00011C90@Object_000B3200@@UAEXXZ = 0x000B3270 */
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
    Node *drawNext;
    Node **drawLink;
    Node ***drawTail;
};

struct Vector3 {
    float x;
    float y;
    float z;
};

struct Box_00017CC0 {
    Vector3 min;
    Vector3 max;
};

struct Item_00016260 {
    int unknown_00;
    int value;
    Box_00017CC0 box;
    int unknown_20[8];
    Item_00016260 *next;
};

struct Part_00017F60 {
    Vector3 center;
    float radius;
    Vector3 extent;
    char unknown_1c[8];
};

struct Mesh_00017F60 {
    Part_00017F60 *parts;
    unsigned int count;
};

struct Item_000162A0 {
    int kind;
    int value;
    Mesh_00017F60 *mesh;
};

struct Object_00016200 {
    void func_00016260(Item_00016260 *item, int value);
    void func_000162A0(Item_000162A0 *item);
    void func_00017D90(Box_00017CC0 *box, const Vector3 *points, unsigned int count, float radius);
    void func_00017F60(Mesh_00017F60 *mesh);
};

extern Object_00016200 data_0022FCE8;

struct Object_0006A960 {
    int func_0006AAA0(Vector3 *position, int hint);
    float func_0006AC40(Vector3 *position, int key);
};

extern Object_0006A960 data_0020C6C0;

struct Motion_0005F060 {
    short unknown_00;
    short frames;
};

void func_0005EC20(void *target, int first, int second, int third, int fourth, Motion_0005F060 *blend,
                   float blendFrame, float weight);

struct Model_00101A70 {
    char unknown_00[8];
    void *target;
};

struct Params_000BAC60 {
    Vector3 position;
    int angles[3];
    float scale[3];
    unsigned int model;
};

struct Object_000B3200 : Node {
    virtual void func_00011C90();

    char unknown_040[4];
    unsigned int flags_44;
    int ticks;
    unsigned int state;
    int seen;
    int posed;
    Params_000BAC60 placement;
    char unknown_080[0x1c];
    unsigned int flags_9c;
    char unknown_0a0[0x10];
    float drag;
    char unknown_0b4[4];
    int key;
    float floor;
    char unknown_0c0[8];
    Model_00101A70 *model;
    Motion_0005F060 *active;
    Motion_0005F060 *first;
    Motion_0005F060 *second;
    Motion_0005F060 *third;
    float time;
    float blendFrame;
    float weight;
    char unknown_0e8[0xc];
    Vector3 position;
    int angles[3];
    float scale[3];
    Vector3 center;
    Vector3 previous;
    Vector3 velocity;
    float radius;
    int alpha;
    char unknown_144[0x40];
    int value_184;
    char unknown_188[4];
    Item_00016260 shape;
    char unknown_1d0[0x10];
    Item_000162A0 item;
    char unknown_1ec[0x18];
    Mesh_00017F60 mesh;
};

// Slot 1: state 0 resets the node to its placement (no velocity, alpha 0xff), makes the mesh and finds its key and
// floor, then goes on as state 1: a seen and posed node blends from the third motion into the first (weight +0.02)
// and queues its mesh. State 3 slides with drag until the rise slows below 0.01 (state 4, sign bit set), state 4
// blends into the second motion (then state 5), state 5 falls (drag * 0.01, at most 0.5 a frame); both move the
// collision shape and mesh and step the active motion's time (1 or 0.75 a frame). State 6 goes back to 0.
void Object_000B3200::func_00011C90()
{
    switch (state) {
    case 0:
        state = 1;
        for (int i = 0; i < 3; i++) {
            angles[i] = placement.angles[i];
            scale[i] = placement.scale[i];
        }
        position.x = placement.position.x;
        position.y = placement.position.y;
        position.z = placement.position.z;
        center.x = placement.position.x;
        center.y = placement.position.y;
        center.z = placement.position.z;
        previous.x = placement.position.x;
        previous.y = placement.position.y;
        previous.z = placement.position.z;
        velocity.x = 0;
        velocity.y = 0;
        velocity.z = 0;
        alpha = 0xff;
        ticks = 0;
        value_184 = 0;
        shape.unknown_00 = 0xf;
        if (mesh.parts) {
            data_0022FCE8.func_00017F60(&mesh);
            mesh.parts->center.x = center.x;
            mesh.parts->center.y = center.y;
            mesh.parts->center.z = center.z;
            mesh.parts->extent = velocity;
            item.value = 3;
            item.kind = 8;
            item.mesh = &mesh;
            data_0022FCE8.func_000162A0(&item);
        }
        key = data_0020C6C0.func_0006AAA0(&position, key);
        floor = data_0020C6C0.func_0006AC40(&position, key);
    case 1:
        if (!seen || !posed) {
            break;
        }
        if (!(flags_44 & 0x40000000) && !(flags_9c & 0x80000000)) {
            if (!(flags_44 & 0x20000000) && time != 0.0f) {
                flags_44 |= 0x20000000;
                blendFrame = time;
                time = 0;
                active = third;
                weight = 0;
            }
            if (flags_44 & 0x20000000) {
                func_0005EC20(model->target, (int)third, 0, (int)second, *(int *)&blendFrame, first, 0.0f, weight);
                weight += 0.02f;
                if (weight >= 1.0f) {
                    active = first;
                    flags_44 &= ~0x20000000;
                }
            }
        }
        data_0022FCE8.func_00017F60(&mesh);
        data_0022FCE8.func_000162A0(&item);
        break;
    case 3:
        velocity.x -= velocity.x * drag;
        velocity.y -= velocity.y * drag;
        velocity.z -= velocity.z * drag;
        position.x += velocity.x;
        position.y += velocity.y;
        position.z += velocity.z;
        if (velocity.y < 0.01f) {
            velocity.x = 0;
            velocity.y = 0;
            velocity.z = 0;
            state = 4;
            if (!(flags_44 & 0x40000000)) {
                flags_44 |= 0x80000000;
            }
        }
        center.x = position.x;
        center.y = position.y;
        center.z = position.z;
        data_0022FCE8.func_00017D90(&shape.box, &center, 1, radius);
        shape.unknown_00 = 0xffff;
        data_0022FCE8.func_00016260(&shape, -1);
        mesh.parts->center.x = center.x;
        mesh.parts->center.y = center.y;
        mesh.parts->center.z = center.z;
        mesh.parts->extent = velocity;
        data_0022FCE8.func_00017F60(&mesh);
        data_0022FCE8.func_000162A0(&item);
        ticks++;
        time += 1.0f;
        if (time > active->frames) {
            time -= active->frames;
        }
        break;
    case 4:
        if (!(flags_44 & 0x40000000)) {
            if (!(flags_44 & 0x20000000) && time != 0.0f) {
                flags_44 |= 0x20000000;
                blendFrame = time;
                time = 0;
                active = third;
                weight = 0;
            }
            if (flags_44 & 0x20000000) {
                func_0005EC20(model->target, (int)third, 0, (int)first, *(int *)&blendFrame, second, 0.0f, weight);
                weight += 0.02f;
                if (weight >= 1.0f) {
                    active = second;
                    state = 5;
                    flags_44 &= ~0x20000000;
                }
            } else {
                active = second;
                state = 5;
                flags_44 &= ~0x20000000;
            }
        }
        mesh.parts->center.x = center.x;
        mesh.parts->center.y = center.y;
        mesh.parts->center.z = center.z;
        mesh.parts->extent = velocity;
        data_0022FCE8.func_00017F60(&mesh);
        data_0022FCE8.func_000162A0(&item);
        break;
    case 5:
        velocity.x -= velocity.x * drag;
        velocity.y -= drag * 0.01f;
        velocity.z -= velocity.z * drag;
        if (velocity.y <= -0.5f) {
            velocity.y = -0.5f;
        }
        position.x += velocity.x;
        position.y += velocity.y;
        position.z += velocity.z;
        center.x = position.x;
        center.y = position.y;
        center.z = position.z;
        data_0022FCE8.func_00017D90(&shape.box, &center, 1, radius);
        data_0022FCE8.func_00016260(&shape, -1);
        mesh.parts->center.x = center.x;
        mesh.parts->center.y = center.y;
        mesh.parts->center.z = center.z;
        mesh.parts->extent = velocity;
        data_0022FCE8.func_00017F60(&mesh);
        data_0022FCE8.func_000162A0(&item);
        if (!(flags_44 & 0x40000000)) {
            time += 0.75f;
            if (time > active->frames) {
                time -= active->frames;
            }
        }
        break;
    case 6:
        state = 0;
        break;
    }
}
