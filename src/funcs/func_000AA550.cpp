/* sym: ?func_00011C90@Object_000AA4B0@@UAEXXZ = 0x000AA550 */
struct Vector3 {
    float x;
    float y;
    float z;
};

// The first part of a mesh: a centre and an extent.
struct Part_00017F60 {
    Vector3 center;
    float radius;
    Vector3 extent;
    char unknown_1c[8];
};

struct Mesh_00017F60 {
    Part_00017F60 *parts;
    char unknown_04[0x14];
};

struct Item_000162A0 {
    int kind;
    int value;
    Mesh_00017F60 *mesh;
    char unknown_0c[0x18];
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

struct Object_00016200 {
    void func_00016260(Item_00016260 *item, int value);
    void func_000162A0(Item_000162A0 *item);
    void func_00017D90(Box_00017CC0 *box, const Vector3 *points, unsigned int count, float radius);
    void func_00017F60(Mesh_00017F60 *mesh);
};

extern Object_00016200 data_0022FCE8;

struct Object_0006A960 {
    int func_0006AAA0(Vector3 *position, int hint);
    float func_0006AC40(Vector3 *position, int hint);
};

extern Object_0006A960 data_0020C6C0;

void __fastcall func_001BA9C0();
void __fastcall func_001BAA50();
void __fastcall func_001BAAA0(float *vector);
void __fastcall func_001BAC50(int *angles, int order);
void __fastcall func_001BAB20(Vector3 *out, const Vector3 *in);
float func_0014C7F0(float value);

struct Game {
    void *func_000128C0(int id);
};

extern Game *data_0022FCE0;

struct Object_000607B0 {
    void func_000606C0(int key, Vector3 *value);
    void func_00060730(int key, Vector3 *value);
};


// Where the entry is placed: position, angles, scale and a model code.
struct Params_000BAC60 {
    Vector3 position;
    int angles[3];
    float scale[3];
    unsigned int model;
};

struct Shape_000AA550 {
    char unknown_00[0x60];
    float radius;
};

struct Model_000AA550 {
    char unknown_00[8];
    Shape_000AA550 *shape;
};

// One of the node's entries (0x1bc bytes).
struct Entry_000AA4B0 {
    unsigned int flags;
    int age;
    int kind;
    int seen;
    int shown;
    Params_000BAC60 placement;
    char unknown_3c[8];
    int handle;
    char unknown_48[8];
    float gravity;
    char unknown_54[8];
    Vector3 offset;
    char unknown_68[4];
    int key;
    float floor;
    Model_000AA550 *model;
    int value_78;
    int effect;
    char unknown_80[8];
    Vector3 position;
    int angles[3];
    float scale[3];
    Vector3 first;
    Vector3 second;
    Vector3 velocity;
    Vector3 effectDirection;
    char unknown_dc[4];
    int alpha;
    char unknown_e4[0x40];
    int value_124;
    int value_128;
    Item_00016260 segment;
    char unknown_170[0x10];
    Item_000162A0 item;
    Mesh_00017F60 mesh;
};

struct Node {
    virtual ~Node();
    virtual void func_00011C90();

    unsigned int flags;
    int id;
    unsigned int mask;
    float depth;
    char unknown_14[0x2c];
};

// One of 17 direct children of Node that share slots 4, 5, 6, 12 and 15 (table 0x1CD658).
struct Object_000AA4B0 : Node {
    virtual void func_00011C90();

    char unknown_040[4];
    Entry_000AA4B0 *entries;
    unsigned int count;
};

// Slot 1: steps each entry by its kind. Kind 0 takes the placement, places the mesh and the item, finds the key and
// floor and goes on as kind 1, which queues a seen, shown entry with a mesh. Kind 3 falls (gravity at 0x50), rolls
// its angles by its velocity over the model's circumference, moves its segment and its effect (when the handle at
// 0x44 is set), and below -50 fades out by 5 a step until it ends as kind 4.
void Object_000AA4B0::func_00011C90()
{
    Vector3 point;
    for (unsigned int i = 0; i < count; i++) {
        switch (entries[i].kind) {
        case 3:
            entries[i].velocity.y -= entries[i].gravity;
            entries[i].position.x += entries[i].velocity.x;
            entries[i].position.y += entries[i].velocity.y;
            entries[i].position.z += entries[i].velocity.z;
            if (entries[i].model) {
                float distance = entries[i].velocity.z;
                float degrees = distance / (entries[i].model->shape->radius * 6.28f) * 360.0f;
                entries[i].angles[0] += (int)(degrees * 182.04445f);
                distance = entries[i].velocity.x * -1.0f;
                degrees = distance / (entries[i].model->shape->radius * 6.28f) * 360.0f;
                entries[i].angles[2] += (int)(degrees * 182.04445f);
            }
            entries[i].first.x = entries[i].position.x;
            entries[i].first.y = entries[i].position.y;
            entries[i].first.z = entries[i].position.z;
            data_0022FCE8.func_00017D90(&entries[i].segment.box, &entries[i].first, 1,
                entries[i].mesh.parts->radius);
            entries[i].segment.unknown_00 = 0xffff;
            data_0022FCE8.func_00016260(&entries[i].segment, -1);
            if (entries[i].handle != -1) {
                Object_000607B0 *effects = (Object_000607B0 *)data_0022FCE0->func_000128C0(0xe8);
                if (effects) {
                    func_001BA9C0();
                    func_001BAAA0(&entries[i].position.x);
                    func_001BAC50(entries[i].angles, 0);
                    func_001BAB20(&point, &entries[i].offset);
                    effects->func_000606C0(entries[i].effect, &point);
                    func_001BAB20(&point, &entries[i].effectDirection);
                    effects->func_00060730(entries[i].effect, &point);
                    func_001BAA50();
                    entries[i].effectDirection.y += 0.1f;
                    if (entries[i].effectDirection.y > 2.0f) {
                        entries[i].effectDirection.y = 2.0f;
                    }
                }
            }
            entries[i].age++;
            if (entries[i].position.y <= -50.0f) {
                entries[i].alpha -= 5;
                if (entries[i].alpha < 0) {
                    entries[i].alpha = 0;
                    entries[i].kind = 4;
                }
            }
            break;
        case 0:
            entries[i].kind = 1;
            for (unsigned int j = 0; j < 3; j++) {
                entries[i].angles[j] = entries[i].placement.angles[j];
                entries[i].scale[j] = entries[i].placement.scale[j];
            }
            entries[i].position.x = entries[i].placement.position.x;
            entries[i].position.y = entries[i].placement.position.y;
            entries[i].position.z = entries[i].placement.position.z;
            entries[i].first.x = entries[i].placement.position.x;
            entries[i].first.y = entries[i].placement.position.y;
            entries[i].first.z = entries[i].placement.position.z;
            entries[i].second.x = entries[i].placement.position.x;
            entries[i].second.y = entries[i].placement.position.y;
            entries[i].second.z = entries[i].placement.position.z;
            entries[i].velocity.x = 0;
            entries[i].velocity.y = 0;
            entries[i].velocity.z = 0;
            entries[i].alpha = 0xff;
            entries[i].age = 0;
            entries[i].effect = -1;
            entries[i].value_78 = -1;
            entries[i].effectDirection.x = 0;
            entries[i].effectDirection.y = 0;
            entries[i].effectDirection.z = 0;
            entries[i].value_124 = 0;
            entries[i].flags &= 0x7fffffff;
            entries[i].segment.unknown_00 = 0xf;
            entries[i].value_128 = 0;
            if (entries[i].mesh.parts) {
                data_0022FCE8.func_00017F60(&entries[i].mesh);
                entries[i].mesh.parts->center.x = entries[i].first.x;
                entries[i].mesh.parts->center.y = entries[i].first.y;
                entries[i].mesh.parts->center.z = entries[i].first.z;
                entries[i].mesh.parts->extent = entries[i].velocity;
                entries[i].item.value = 1;
                entries[i].item.kind = 0x800;
                entries[i].item.mesh = &entries[i].mesh;
                data_0022FCE8.func_000162A0(&entries[i].item);
            }
            entries[i].key = data_0020C6C0.func_0006AAA0(&entries[i].position, entries[i].key);
            entries[i].floor = data_0020C6C0.func_0006AC40(&entries[i].position, entries[i].key);
        case 1:
            if (entries[i].seen && entries[i].shown && entries[i].mesh.parts) {
                data_0022FCE8.func_00017F60(&entries[i].mesh);
                entries[i].mesh.parts->center.x = entries[i].first.x;
                entries[i].mesh.parts->center.y = entries[i].first.y;
                entries[i].mesh.parts->center.z = entries[i].first.z;
                entries[i].mesh.parts->extent = entries[i].velocity;
                data_0022FCE8.func_000162A0(&entries[i].item);
            }
            break;
        }
    }
}
