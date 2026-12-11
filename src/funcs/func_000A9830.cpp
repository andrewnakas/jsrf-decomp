/* sym: ?func_00011C90@Object_000A8B50@@UAEXXZ = 0x000A9830 */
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

struct Item_00016200 {
    int unknown_00[2];
};

struct Object_00016200 {
    void func_00016240(Item_00016200 *item);
    void func_00016260(Item_00016260 *item, int value);
    void func_000162A0(Item_000162A0 *item);
    void func_00017D90(Box_00017CC0 *box, const Vector3 *points, unsigned int count, float radius);
    void func_00017F60(Mesh_00017F60 *mesh);
    void func_0001D940(void **reference);
};

extern Object_00016200 data_0022FCE8;

struct Object_0006A960 {
    int func_0006AAA0(Vector3 *position, int hint);
    float func_0006AC40(Vector3 *position, int hint);
};

extern Object_0006A960 data_0020C6C0;

void func_001BA8A0();
void __fastcall func_001BA9C0();
void __fastcall func_001BAA50();
void __fastcall func_001BAAA0(float *vector);
void __fastcall func_001BAC50(int *angles, int order);
void __fastcall func_001BB270(float *scale);
float func_0014C7F0(float value);
unsigned int func_0014C690(float value);
int func_000B99D0(int angle, int delta);

// Where the entry is placed: position, angles, scale and a model code.
struct Params_000BAC60 {
    Vector3 position;
    int angles[3];
    float scale[3];
    unsigned int model;
};

// One of the node's entries (0x1cc bytes).
struct Entry_000A8B50 {
    unsigned int flags;
    int value_04;
    int kind;
    int seen;
    int value_10;
    int shown;
    char unknown_18[8];
    Params_000BAC60 placement;
    char unknown_48[8];
    int handle;
    float gravity;
    char unknown_58[4];
    float limitZ;
    float limitX;
    unsigned int flags_64;
    char unknown_68[0x20];
    int key;
    float floor;
    char unknown_90[4];
    Vector3 position;
    int angles[3];
    float scale[3];
    Vector3 first;
    Vector3 second;
    Vector3 velocity;
    float height;
    int alpha;
    char unknown_e4[0x40];
    int value_124;
    int value_128;
    Item_00016260 segment;
    char unknown_170[0x10];
    Item_000162A0 item;
    Mesh_00017F60 mesh;
    char unknown_1bc[4];
    void **reference;
    Item_00016200 link;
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

// A direct child of Node (table 0x1CD688, destructor func_000A8B50).
struct Object_000A8B50 : Node {
    virtual void func_00011C90();

    int unknown_040;
    Entry_000A8B50 *entries;
    unsigned int count;

    int func_000A95B0(int index);
};

// Slot 1: steps each entry by its kind. Kind 0 takes the placement, places the mesh and the item, transforms the
// model and finds the key and floor (kind 1, or 5 for flag 0x8000000 entries); kind 1 queues a seen, shown entry;
// kind 3 falls (gravity at 0x54, no faster than the height), lands back as kind 1 when it is back at its first
// point, else rolls its angles by its velocity and moves its segment, mesh and model; kind 5 with flag 0x20000000
// finds its key and floor and falls.
void Object_000A8B50::func_00011C90()
{
    for (unsigned int i = 0; i < count; i++) {
        switch (entries[i].kind) {
        case 0:
            entries[i].kind = ((entries[i].flags_64 & 0x8000000) | 0x2000000) >> 25;
            for (int j = 0; j < 3; j++) {
                entries[i].angles[j] = 0;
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
            if (entries[i].flags_64 & 0x1000000) {
                entries[i].first.y += entries[i].height;
                entries[i].second.y += entries[i].height;
            }
            entries[i].velocity.x = 0;
            entries[i].velocity.y = 0;
            entries[i].velocity.z = 0;
            entries[i].alpha = 0xff;
            entries[i].value_04 = 0;
            entries[i].value_124 = 0;
            entries[i].segment.unknown_00 = 0xf;
            entries[i].value_128 = 0;
            if (entries[i].mesh.parts) {
                data_0022FCE8.func_00017F60(&entries[i].mesh);
                entries[i].mesh.parts->center.x = entries[i].first.x;
                entries[i].mesh.parts->center.y = entries[i].first.y;
                entries[i].mesh.parts->center.z = entries[i].first.z;
                entries[i].mesh.parts->extent = entries[i].velocity;
                entries[i].item.value = 3;
                entries[i].item.kind = 0x800;
                entries[i].item.mesh = &entries[i].mesh;
                data_0022FCE8.func_000162A0(&entries[i].item);
            }
            if (entries[i].handle != -1) {
                func_001BA9C0();
                func_001BA8A0();
                func_001BAAA0(&entries[i].position.x);
                func_001BAC50(entries[i].placement.angles, 0);
                func_001BAC50(entries[i].angles, 0);
                func_001BB270(entries[i].scale);
                data_0022FCE8.func_0001D940(entries[i].reference);
                data_0022FCE8.func_0001D940(entries[i].reference);
                func_001BAA50();
            }
            entries[i].key = data_0020C6C0.func_0006AAA0(&entries[i].position, entries[i].key);
            entries[i].floor = data_0020C6C0.func_0006AC40(&entries[i].position, entries[i].key);
            break;
        case 1:
            if (entries[i].seen && entries[i].shown) {
                data_0022FCE8.func_00017F60(&entries[i].mesh);
                data_0022FCE8.func_000162A0(&entries[i].item);
                if (entries[i].handle != -1) {
                    data_0022FCE8.func_00016240(&entries[i].link);
                }
            }
            break;
        case 3: {
            entries[i].velocity.y -= entries[i].gravity;
            if (-entries[i].height > entries[i].velocity.y) {
                entries[i].velocity.y = -entries[i].height;
            }
            float y = entries[i].position.y;
            entries[i].position.x += entries[i].velocity.x;
            entries[i].position.y += entries[i].velocity.y;
            entries[i].position.z += entries[i].velocity.z;
            if (func_0014C7F0(entries[i].first.x - entries[i].position.x) <= 0.001f
                && func_0014C7F0(entries[i].first.y - entries[i].position.y) <= 0.001f
                && func_0014C7F0(entries[i].first.z - entries[i].position.z) <= 0.001f
                && entries[i].flags & 0x80000000) {
                entries[i].position.y = y;
                entries[i].velocity.x = 0;
                entries[i].velocity.y = 0;
                entries[i].velocity.z = 0;
                entries[i].kind = 1;
                break;
            }
            if (!(entries[i].flags_64 & 0x4000000)) {
                if (func_0014C7F0(entries[i].velocity.z) >= entries[i].limitZ) {
                    float step = (float)(int)func_0014C690(entries[i].velocity.z) * 5.0f;
                    entries[i].angles[0] = func_000B99D0(entries[i].angles[0], step * 182.04445f);
                    entries[i].flags &= 0x7fffffff;
                } else if (!(entries[i].flags & 0x80000000)) {
                    if (entries[i].velocity.z > 0.0f) {
                        entries[i].angles[0] = func_000B99D0(entries[i].angles[0], 0x38e);
                    } else {
                        entries[i].angles[0] = func_000B99D0(entries[i].angles[0], -0x38e);
                    }
                }
                if (func_0014C7F0(entries[i].velocity.x) >= entries[i].limitX) {
                    float step = (float)(int)func_0014C690(entries[i].velocity.x) * -5.0f;
                    entries[i].angles[2] = func_000B99D0(entries[i].angles[2], step * 182.04445f);
                    entries[i].flags &= 0x7fffffff;
                } else if (!(entries[i].flags & 0x80000000)) {
                    if (entries[i].velocity.x > 0.0f) {
                        entries[i].angles[2] = func_000B99D0(entries[i].angles[2], -0x38e);
                    } else {
                        entries[i].angles[2] = func_000B99D0(entries[i].angles[2], 0x38e);
                    }
                }
            }
            if (func_000A95B0(i) == 1) {
                entries[i].flags |= 0x80000000;
            }
            entries[i].first.x = entries[i].position.x;
            entries[i].first.y = entries[i].position.y;
            if (entries[i].flags_64 & 0x1000000) {
                entries[i].first.y += entries[i].height;
            }
            entries[i].first.z = entries[i].position.z;
            if (entries[i].flags_64 & 0x8000000) {
                break;
            }
            data_0022FCE8.func_00017D90(&entries[i].segment.box, &entries[i].first, 1,
                entries[i].mesh.parts->radius);
            entries[i].mesh.parts->center.x = entries[i].first.x;
            entries[i].mesh.parts->center.y = entries[i].first.y;
            entries[i].mesh.parts->center.z = entries[i].first.z;
            entries[i].mesh.parts->extent = entries[i].velocity;
            data_0022FCE8.func_00017D90(&entries[i].segment.box, &entries[i].first, 1,
                entries[i].mesh.parts->radius);
            data_0022FCE8.func_00017F60(&entries[i].mesh);
            data_0022FCE8.func_000162A0(&entries[i].item);
            data_0022FCE8.func_00016260(&entries[i].segment, -1);
            if (entries[i].handle != -1) {
                func_001BA9C0();
                func_001BA8A0();
                func_001BAAA0(&entries[i].position.x);
                func_001BAC50(entries[i].placement.angles, 0);
                func_001BAC50(entries[i].angles, 0);
                func_001BB270(entries[i].scale);
                data_0022FCE8.func_0001D940(entries[i].reference);
                func_001BAA50();
                data_0022FCE8.func_00016240(&entries[i].link);
            }
            break;
        }
        case 5:
            if (entries[i].flags & 0x20000000) {
                entries[i].key = data_0020C6C0.func_0006AAA0(&entries[i].position, entries[i].key);
                entries[i].floor = data_0020C6C0.func_0006AC40(&entries[i].position, entries[i].key);
                entries[i].kind = 3;
            }
            break;
        }
    }
}
