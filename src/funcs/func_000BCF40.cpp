/* sym: ?func_00011C90@Object_000BC0C0@@UAEXXZ = 0x000BCF40 */
/* const: 0x100000 */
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

unsigned int func_0014C690(float value);
float func_0014C7F0(float value);
int func_000B99D0(int angle, int delta);

// Degrees to angle units (65536 a turn).
static inline int Angle(float degrees)
{
    return (int)(degrees * 182.04445f);
}

// Where the entry is placed: position, angles, scale and a model code.
struct Params_000BAC60 {
    Vector3 position;
    int angles[3];
    float scale[3];
    unsigned int model;
};

// One of the node's entries (0x1d0 bytes).
struct Entry_000BCF40 {
    int used;
    int value_04;
    int kind;
    int key;
    float floor;
    int seen;
    char unknown_18[4];
    int shown;
    Params_000BAC60 placement;
    unsigned int flags;
    char unknown_4c[0xc];
    float gravity;
    char unknown_5c[4];
    float rollLimit;
    float pitchLimit;
    float roll;
    float yaw;
    float pitch;
    char unknown_74[0x20];
    unsigned int state;
    Vector3 position;
    float turn;
    int angles[3];
    float scale[3];
    Vector3 first;
    Vector3 second;
    Vector3 velocity;
    int spin[3];
    float base;
    int alpha;
    char unknown_f8[0x40];
    int value_138;
    int value_13c;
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

// One of 17 direct children of Node that share slots 4, 5, 6, 12 and 15 (table 0x1CDAA0).
struct Object_000BC0C0 : Node {
    virtual void func_00011C90();

    char unknown_040[4];
    Entry_000BCF40 *entries;
    unsigned int count;

    void func_000BCC00(int index);
};

// Slot 1: steps each entry in use by its kind. Kind 0 takes the placement (angles only with flag 0x20000000 of
// 0x48), places the mesh and item and, with a mesh, finds the key and floor and goes on as kind 1 (or 5 for flag
// 0x400000); kind 1 queues a seen, shown entry; kind 3 falls (gravity at 0x58, no faster than the base at 0xf0),
// rolls and pitches toward the speed past the limits at 0x60 / 0x64 (or eases back to 0x68 / 0x70 in 0x38e steps),
// eases the yaw to 0x6c and, still and back at its first point under flag 0x20000000 of 0x94, rests as kind 1; it
// then moves the segment, mesh and item and sets the turn (func_000BCC00); kind 5 with flag 0x8000000 finds its key
// and floor, moves them and falls. The turn is kept below the base less 0.5.
void Object_000BC0C0::func_00011C90()
{
    int still = 1;
    for (unsigned int i = 0; i < count; i++) {
        if (!entries[i].used) {
            continue;
        }
        switch (entries[i].kind) {
        case 0:
            for (unsigned int j = 0; j < 3; j++) {
                if (entries[i].flags & 0x20000000) {
                    entries[i].angles[j] = entries[i].placement.angles[j];
                } else {
                    entries[i].angles[j] = 0;
                }
                entries[i].scale[j] = entries[i].placement.scale[j];
                entries[i].spin[j] = 0;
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
            entries[i].value_04 = 0;
            entries[i].value_138 = 0;
            entries[i].segment.unknown_00 = 3;
            entries[i].value_13c = 0;
            if (!entries[i].mesh.parts) {
                break;
            }
            entries[i].mesh.parts->center.x = entries[i].first.x;
            entries[i].mesh.parts->center.y = entries[i].first.y;
            entries[i].mesh.parts->center.z = entries[i].first.z;
            entries[i].mesh.parts->extent = entries[i].velocity;
            entries[i].item.value = 1;
            entries[i].item.kind = 0x800;
            entries[i].item.mesh = &entries[i].mesh;
            entries[i].kind = ((entries[i].flags & 0x400000) | 0x100000) >> 20;
            entries[i].key = data_0020C6C0.func_0006AAA0(&entries[i].position, entries[i].key);
            entries[i].floor = data_0020C6C0.func_0006AC40(&entries[i].position, entries[i].key);
        case 1:
            if (entries[i].seen && entries[i].shown) {
                data_0022FCE8.func_00017F60(&entries[i].mesh);
                data_0022FCE8.func_000162A0(&entries[i].item);
            }
            break;
        case 3: {
            entries[i].velocity.y -= entries[i].gravity;
            float floor = -entries[i].base;
            if (entries[i].velocity.y < floor) {
                entries[i].velocity.y = floor;
            }
            float y = entries[i].position.y;
            entries[i].position.x += entries[i].velocity.x;
            entries[i].position.y += entries[i].velocity.y;
            entries[i].position.z += entries[i].velocity.z;
            if (func_0014C7F0(entries[i].velocity.z) >= entries[i].rollLimit) {
                entries[i].angles[0] = func_000B99D0(entries[i].angles[0],
                    Angle((int)func_0014C690(entries[i].velocity.z) * 5.0f));
            } else {
                int diff = -entries[i].angles[0] - Angle(-entries[i].roll);
                if (diff > 0x38e) {
                    entries[i].angles[0] = func_000B99D0(entries[i].angles[0], 0x38e);
                    still = 0;
                } else if (diff < -0x38e) {
                    entries[i].angles[0] = func_000B99D0(entries[i].angles[0], -0x38e);
                    still = 0;
                } else {
                    entries[i].angles[0] = Angle(entries[i].roll);
                }
            }
            if (func_0014C7F0(entries[i].velocity.x) >= entries[i].pitchLimit) {
                entries[i].angles[2] = func_000B99D0(entries[i].angles[2],
                    Angle((int)func_0014C690(entries[i].velocity.x) * -5.0f));
            } else {
                int diff = -entries[i].angles[2] - Angle(-entries[i].pitch);
                if (diff > 0x38e) {
                    entries[i].angles[2] = func_000B99D0(entries[i].angles[2], 0x38e);
                    still = 0;
                } else if (diff < -0x38e) {
                    entries[i].angles[2] = func_000B99D0(entries[i].angles[2], -0x38e);
                    still = 0;
                } else {
                    entries[i].angles[2] = Angle(entries[i].pitch);
                }
            }
            int diff = -entries[i].angles[1] - Angle(-entries[i].yaw);
            if (diff > 0x38e) {
                entries[i].angles[1] += 0x38e;
                still = 0;
            } else if (diff < -0x38e) {
                entries[i].angles[1] -= 0x38e;
                still = 0;
            } else {
                entries[i].angles[1] = Angle(entries[i].yaw);
            }
            if ((entries[i].state & 0x20000000) && still == 1
                && func_0014C7F0(entries[i].first.x - entries[i].position.x) <= 0.01f
                && func_0014C7F0(entries[i].first.y - entries[i].position.y) <= 0.01f
                && func_0014C7F0(entries[i].first.z - entries[i].position.z) <= 0.01f) {
                entries[i].velocity.x = 0;
                entries[i].velocity.y = 0;
                entries[i].velocity.z = 0;
                entries[i].position.y = y;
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
            func_000BCC00(i);
            break;
        }
        case 5:
            if (entries[i].state & 0x8000000) {
                entries[i].key = data_0020C6C0.func_0006AAA0(&entries[i].position, entries[i].key);
                entries[i].floor = data_0020C6C0.func_0006AC40(&entries[i].position, entries[i].key);
                data_0022FCE8.func_00017D90(&entries[i].segment.box, &entries[i].first, 1,
                    entries[i].mesh.parts->radius);
                data_0022FCE8.func_00017F60(&entries[i].mesh);
                entries[i].mesh.parts->center.x = entries[i].first.x;
                entries[i].mesh.parts->center.y = entries[i].first.y;
                entries[i].mesh.parts->center.z = entries[i].first.z;
                entries[i].mesh.parts->extent = entries[i].velocity;
                data_0022FCE8.func_000162A0(&entries[i].item);
                data_0022FCE8.func_00016260(&entries[i].segment, -1);
                entries[i].kind = 3;
            }
            break;
        }
        if (entries[i].base - 0.5f <= entries[i].turn) {
            entries[i].turn = entries[i].base - 0.5f;
        }
        entries[i].state &= ~0x20000000;
    }
}
