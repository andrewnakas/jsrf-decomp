/* sym: ?func_00011C90@Object_000AB670@@UAEXXZ = 0x000AB740 */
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
int func_000B99D0(int angle, int delta);

struct Game {
    void *func_000128C0(int id);
};

extern Game *data_0022FCE0;

struct Object_000607B0 {
    void func_000606C0(int key, Vector3 *value);
    void func_00060730(int key, Vector3 *value);
    void func_000607B0(int key);
};

struct Object_00066980 {
    float func_00066950();
};

extern Object_00066980 data_00257C80;

// Where the entry is placed: position, angles, scale and a model code.
struct Params_000BAC60 {
    Vector3 position;
    int angles[3];
    float scale[3];
    unsigned int model;
};

// One of the node's entries (0x1d0 bytes).
struct Entry_000AB670 {
    unsigned int flags;
    int value_04;
    int kind;
    int seen;
    int value_10;
    int shown;
    Params_000BAC60 placement;
    char unknown_40[0x10];
    float tilt;
    float gravity;
    char unknown_58[4];
    unsigned int flags_5c;
    Vector3 offset;
    char unknown_6c[4];
    int key;
    float floor;
    char unknown_78[4];
    Vector3 position;
    int angles[3];
    float scale[3];
    Vector3 first;
    Vector3 second;
    Vector3 velocity;
    char unknown_c4[4];
    int bounces;
    int spin;
    float spinSpeed;
    int effect;
    Vector3 effectDirection;
    char unknown_e4[0xc];
    int alpha;
    char unknown_f4[0x40];
    int value_134;
    int value_138;
    int id;
    Item_00016260 segment;
    char unknown_184[0x10];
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

// One of 17 direct children of Node that share slots 4, 5, 6, 12 and 15 (table 0x1CD6A0).
struct Object_000AB670 : Node {
    virtual void func_00011C90();

    char unknown_040[4];
    Entry_000AB670 *entries;
    unsigned int count;
};

// Slot 1: steps each entry by its kind. Kind 0 takes the placement (angles kept unless flag 0x20000000), places
// the mesh and the item, finds the key and floor and goes on as kind 1 (or 5 for flag 0x10000000 entries); kind 1
// queues a seen, shown entry; kind 3 falls (gravity at 0x54, no faster than 1.5), moves its effect, and when back
// at its first point after a tip settles (kind 1, or 8 to slide off with a random spin); it tips by 0x88 up to the
// limit at 0x50; kind 8 slides and spins to rest; kinds 3 and 8 then move the segment, mesh and item; kind 5 with
// flag 0x8000000 finds its key and floor and falls.
void Object_000AB670::func_00011C90()
{
    Vector3 direction;
    direction.x = 1.0f;
    direction.y = 0.0f;
    direction.z = 0.0f;
    for (unsigned int i = 0; i < count; i++) {
        switch (entries[i].kind) {
        case 0:
            entries[i].kind = ((entries[i].flags_5c & 0x10000000) | 0x4000000) >> 26;
            for (unsigned int j = 0; j < 3; j++) {
                if (!(entries[i].flags_5c & 0x20000000)) {
                    entries[i].angles[j] = entries[i].placement.angles[j];
                } else {
                    entries[i].angles[j] = 0;
                }
                entries[i].scale[j] = entries[i].placement.scale[j];
            }
            entries[i].position.x = entries[i].placement.position.x;
            entries[i].position.y = entries[i].placement.position.y;
            entries[i].position.z = entries[i].placement.position.z;
            entries[i].effectDirection.x = 0;
            entries[i].effectDirection.y = 0;
            entries[i].effectDirection.z = 0;
            entries[i].spin = 0;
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
            entries[i].value_04 = 0;
            entries[i].value_134 = 0;
            entries[i].segment.unknown_00 = 0xf;
            entries[i].value_138 = 0;
            if (entries[i].mesh.parts) {
                entries[i].mesh.parts->center.x = entries[i].first.x;
                entries[i].mesh.parts->center.y = entries[i].first.y;
                entries[i].mesh.parts->center.z = entries[i].first.z;
                entries[i].mesh.parts->extent = entries[i].velocity;
                entries[i].item.value = 1;
                entries[i].item.kind = 0x800;
                entries[i].item.mesh = &entries[i].mesh;
            }
            entries[i].key = data_0020C6C0.func_0006AAA0(&entries[i].position, entries[i].key);
            entries[i].floor = data_0020C6C0.func_0006AC40(&entries[i].position, entries[i].key);
        case 1:
            if (entries[i].seen && entries[i].shown && entries[i].mesh.parts) {
                data_0022FCE8.func_00017F60(&entries[i].mesh);
                data_0022FCE8.func_000162A0(&entries[i].item);
            }
            break;
        case 3:
            entries[i].velocity.y -= entries[i].gravity;
            if (entries[i].velocity.y < -1.5f) {
                entries[i].velocity.y = -1.5f;
            }
            entries[i].position.x += entries[i].velocity.x;
            entries[i].position.y += entries[i].velocity.y;
            entries[i].position.z += entries[i].velocity.z;
            if (entries[i].effect != -1) {
                Object_000607B0 *effects = (Object_000607B0 *)data_0022FCE0->func_000128C0(0xe8);
                if (effects) {
                    Vector3 point;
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
            if (func_0014C7F0(entries[i].first.x - entries[i].position.x) <= 0.1f
                && func_0014C7F0(entries[i].first.y - entries[i].position.y) <= 0.005f
                && func_0014C7F0(entries[i].first.z - entries[i].position.z) <= 0.1f
                && entries[i].flags & 0x40000000) {
                entries[i].velocity.x = 0;
                entries[i].velocity.y = 0;
                entries[i].velocity.z = 0;
                if (entries[i].flags_5c & 0x20000000 || entries[i].flags_5c & 0x40000000) {
                    entries[i].kind = 1;
                } else {
                    entries[i].kind = 8;
                }
                entries[i].flags &= ~0x40000000;
                if (data_00257C80.func_00066950() > 0.5f) {
                    direction.x = -1.0f;
                    entries[i].spinSpeed = -5.0f;
                } else {
                    entries[i].spinSpeed = 5.0f;
                }
                func_001BA9C0();
                func_001BAC50(entries[i].angles, 0);
                func_001BAB20(&direction, &direction);
                func_001BAA50();
                entries[i].velocity.x = direction.x * 0.1f;
                entries[i].velocity.z = direction.z * 0.1f;
                if (entries[i].effect != -1) {
                    Object_000607B0 *effects = (Object_000607B0 *)data_0022FCE0->func_000128C0(0xe8);
                    if (effects) {
                        effects->func_000607B0(entries[i].effect);
                        entries[i].effect = -1;
                    }
                }
            }
            if (entries[i].bounces > 1) {
                entries[i].angles[0] = func_000B99D0(entries[i].angles[0], 0x1c71);
            } else {
                entries[i].angles[0] = func_000B99D0(entries[i].angles[0], 0xe38);
            }
            if (entries[i].angles[0] >= (int)(entries[i].tilt * 182.04445f)) {
                entries[i].bounces--;
                if (entries[i].bounces <= 0) {
                    entries[i].flags |= 0x40000000;
                    entries[i].angles[0] = (int)(entries[i].tilt * 182.04445f);
                }
            }
            entries[i].first.x = entries[i].position.x;
            entries[i].first.y = entries[i].position.y;
            entries[i].first.z = entries[i].position.z;
            data_0022FCE8.func_00017D90(&entries[i].segment.box, &entries[i].first, 1,
                entries[i].mesh.parts->radius);
            data_0022FCE8.func_00017F60(&entries[i].mesh);
            entries[i].mesh.parts->center.x = entries[i].first.x;
            entries[i].mesh.parts->center.y = entries[i].first.y;
            entries[i].mesh.parts->center.z = entries[i].first.z;
            entries[i].mesh.parts->extent = entries[i].velocity;
            data_0022FCE8.func_000162A0(&entries[i].item);
            data_0022FCE8.func_00016260(&entries[i].segment, -1);
            break;
        case 8:
            entries[i].position.x += entries[i].velocity.x;
            entries[i].position.z += entries[i].velocity.z;
            entries[i].spin += (int)(entries[i].spinSpeed * 182.04445f);
            entries[i].velocity.x -= entries[i].velocity.x * 0.01f;
            entries[i].velocity.z -= entries[i].velocity.z * 0.01f;
            entries[i].spinSpeed -= entries[i].spinSpeed * 0.01f;
            if (func_0014C7F0(entries[i].velocity.x) <= 0.02f && func_0014C7F0(entries[i].velocity.z) <= 0.02f) {
                entries[i].velocity.x = 0;
                entries[i].velocity.y = 0;
                entries[i].velocity.z = 0;
                entries[i].kind = 1;
            }
            entries[i].first.x = entries[i].position.x;
            entries[i].first.y = entries[i].position.y;
            entries[i].first.z = entries[i].position.z;
            data_0022FCE8.func_00017D90(&entries[i].segment.box, &entries[i].first, 1,
                entries[i].mesh.parts->radius);
            data_0022FCE8.func_00017F60(&entries[i].mesh);
            entries[i].mesh.parts->center.x = entries[i].first.x;
            entries[i].mesh.parts->center.y = entries[i].first.y;
            entries[i].mesh.parts->center.z = entries[i].first.z;
            entries[i].mesh.parts->extent = entries[i].velocity;
            data_0022FCE8.func_000162A0(&entries[i].item);
            data_0022FCE8.func_00016260(&entries[i].segment, -1);
            break;
        case 5:
            if (entries[i].flags & 0x8000000) {
                entries[i].key = data_0020C6C0.func_0006AAA0(&entries[i].position, entries[i].key);
                entries[i].floor = data_0020C6C0.func_0006AC40(&entries[i].position, entries[i].key);
                entries[i].kind = 3;
            }
            break;
        }
    }
}
