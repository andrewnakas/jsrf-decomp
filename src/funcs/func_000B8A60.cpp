struct Node {
    virtual ~Node();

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

// Where func_000BAC60 places the object: position, angles, scale and a model code (bank << 10 | index).
struct Params_000BAC60 {
    Vector3 position;
    int angles[3];
    Vector3 scale;
    unsigned int model;
};

// An entry of table 5 (0xf0 bytes, copied to 0x228): ids in tables 2, 3 and 7 (-1 = none) and the 16 children.
struct Entry_000B8230 {
    unsigned int flags;
    int model;
    int shadow;
    int first;
    int second;
    int extra;
    float gravity;
    char unknown_1c[4];
    float rollLimit;
    float pitchLimit;
    char unknown_28[0xc];
    float roll;
    float yaw;
    float pitch;
    float depth;
    float width;
    char unknown_48[0x58];
    int children[16];
    Vector3 position;
    char unknown_ec[4];
};

struct Sphere_00017EC0 {
    Vector3 center;
    float radius;
};

// The one part of the sphere mesh at 0x1a8 (0x24 bytes).
struct Part_00017F60 {
    Sphere_00017EC0 sphere;
    Vector3 offset;
    char unknown_1c[8];
};

// The one part of the box mesh at 0x1e8 (0x74 bytes): the eight corners, then an offset.
struct Part_000181F0 {
    Vector3 corners[8];
    Vector3 offset;
    char unknown_6c[8];
};

struct Mesh_00017F60 {
    Part_00017F60 *parts;
    unsigned int count;
    Sphere_00017EC0 bounds;
};

struct Mesh_000181F0 {
    Part_000181F0 *parts;
    unsigned int count;
    Sphere_00017EC0 bounds;
};

// What func_000162A0 and func_00016320 take (0x24 bytes): flags, kind and the mesh it stands for.
struct Item_000162A0 {
    unsigned int flags;
    int kind;
    void *mesh;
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
    void func_00017D90(Box_00017CC0 *box, const Vector3 *points, unsigned int count, float radius);
    void func_00017F60(Mesh_00017F60 *mesh);
    void func_000162A0(Item_000162A0 *item);
    void func_000181F0(Mesh_000181F0 *mesh);
    void func_00016320(Item_000162A0 *item);
};

extern Object_00016200 data_0022FCE8;

struct Object_0006A960 {
    int func_0006AAA0(Vector3 *position, int hint);
    float func_0006AC40(Vector3 *position, int hint);
};

extern Object_0006A960 data_0020C6C0;

struct Motion_0005F060 {
    short unknown_00;
    short frames;
};

// A posed model: what func_0005EC20 poses is at +8.
struct Pose_000B8A60 {
    char unknown_00[8];
    void *target;
};

int func_0005EC20(void *target, int first, int second, int third, int fourth, Motion_0005F060 *blend,
                   float blendTime, float weight);
float __fastcall func_0014C640(int angle);
float __fastcall func_0014C620(int angle);
unsigned int func_0014C690(float value);
float func_0014C7F0(float value);
int func_000B99D0(int angle, int delta);

void __fastcall func_001BA9C0();
void __fastcall func_001BAA50();
void __fastcall func_001BAAA0(float *matrix);
void __fastcall func_001BAC50(int *angles, int order);
void __fastcall func_001BB270(float *scale);
void __fastcall func_001BAB20(Vector3 *out, const Vector3 *in);

// Degrees to angle units (65536 a turn).
static inline int Angle(float degrees)
{
    return (int)(degrees * 182.04445f);
}

// The child of Node whose table is at 0x1CD998 (destructor func_000B8610).
struct Object_000B9960 : Node {
    char unknown_040[4];
    int value_44;
    int state;
    int value_4c;
    int value_50;
    int value_54;
    int value_58;
    float value_5c;
    char unknown_060[8];
    Pose_000B8A60 *model;
    void *shadow;
    Pose_000B8A60 *current;
    char unknown_074[8];
    Motion_0005F060 *motion_7c;
    Motion_0005F060 *motion_80;
    Motion_0005F060 *motion_84;
    Motion_0005F060 *motion_88;
    float time;
    float frame;
    float weight;
    char unknown_098[0x44];
    float height;
    int alpha;
    char unknown_0e4[0x40];
    int value_124;
    int value_128;
    char unknown_12c[4];
    Item_00016260 shape;
    char unknown_174[0x10];
    Item_000162A0 item;
    Mesh_00017F60 mesh;
    Vector3 *points;
    Item_000162A0 item2;
    Mesh_000181F0 mesh2;
    Params_000BAC60 record;
    Entry_000B8230 entry;
    unsigned int flags_318;
    Vector3 direction;
    float value_328;
    int spin[3];
    int angles[3];
    Vector3 scale;
    Vector3 value_350;
    Vector3 value_35c;
    Vector3 velocity;

    void func_000B8A60();
};

// Slot 1's routine for objects with the top bit of 0x228 clear... states: 0 sets up as func_000B9270 does (sphere
// item kind 1) and goes on to 1, which hands the sphere or box mesh to data_0022FCE8. 3 falls: gravity (entry 0x18)
// down to -0xdc, the direction moved by the velocity, the spins at 0x32c / 0x334 rolled toward the speed (or eased
// back to the entry's angles 0x34 / 0x3c in 0x38e steps) and 0x330 eased to 0x38; once the spins are still and the
// position settles it stops and blends the motions at 0x80 / 0x84 (state 4), waits (5) or fades (6, then 7 with
// flag 0x10000000). Flag 0x20000000 of 0x318 lasts one call.
void Object_000B9960::func_000B8A60()
{
    float extent[2];
    int still = 1;
    switch (state)
    {
    case 0:
        value_350.x = direction.x;
        value_350.y = direction.y;
        value_350.z = direction.z;
        value_35c.x = direction.x;
        value_35c.y = direction.y;
        value_35c.z = direction.z;
        state = 1;
        velocity.x = 0;
        velocity.z = 0;
        velocity.y = 0;
        velocity.z = 0;
        current = model;
        spin[0] = 0;
        spin[1] = 0;
        spin[2] = 0;
        value_44 = 0;
        value_124 = 0;
        value_128 = 0;
        alpha = 0xff;
        shape.unknown_00 = 0xf;
        mesh.parts->sphere.center.x = value_350.x;
        mesh.parts->sphere.center.y = value_350.y;
        mesh.parts->sphere.center.z = value_350.z;
        mesh.parts->offset = velocity;
        item.mesh = &mesh;
        item.kind = 1;
        item.flags = 0x800;
        if (entry.extra != -1)
        {
            func_001BA9C0();
            func_001BAAA0(&direction.x);
            func_001BAC50(angles, 0);
            func_001BAC50(spin, 0);
            func_001BB270(&scale.x);
            for (int i = 0; i < 8; i++)
            {
                func_001BAB20(&mesh2.parts->corners[i], &points[i]);
            }
            func_001BAA50();
            mesh2.parts->offset = velocity;
            item2.kind = 1;
            item2.flags = 8;
            item2.mesh = &mesh2;
        }
        value_58 = data_0020C6C0.func_0006AAA0(&direction, value_58);
        value_5c = data_0020C6C0.func_0006AC40(&direction, value_58);
    case 1:
        if (value_4c && value_54)
        {
            if (entry.extra == -1)
            {
                data_0022FCE8.func_00017F60(&mesh);
                data_0022FCE8.func_000162A0(&item);
            }
            else
            {
                data_0022FCE8.func_000181F0(&mesh2);
                data_0022FCE8.func_00016320(&item2);
            }
        }
        break;
    case 3: {
        velocity.y -= entry.gravity;
        float floor = -height;
        if (velocity.y < floor)
        {
            velocity.y = floor;
        }
        direction.x += velocity.x;
        direction.y += velocity.y;
        direction.z += velocity.z;
        if (!(entry.flags & 0x1000000))
        {
            if (func_0014C7F0(velocity.z) >= entry.rollLimit)
            {
                spin[0] = func_000B99D0(spin[0], Angle((int)func_0014C690(velocity.z) * 5.0f));
            }
            else
            {
                int diff = -spin[0] - Angle(-entry.roll);
                if (diff > 0x38e)
                {
                    spin[0] = func_000B99D0(spin[0], 0x38e);
                    still = 0;
                }
                else if (diff < -0x38e)
                {
                    spin[0] = func_000B99D0(spin[0], -0x38e);
                    still = 0;
                }
                else
                {
                    spin[0] = Angle(entry.roll);
                }
            }
            if (func_0014C7F0(velocity.x) >= entry.pitchLimit)
            {
                spin[2] = func_000B99D0(spin[2], Angle((int)func_0014C690(velocity.x) * -5.0f));
            }
            else
            {
                int diff = -spin[2] - Angle(-entry.pitch);
                if (diff > 0x38e)
                {
                    spin[2] = func_000B99D0(spin[2], 0x38e);
                    still = 0;
                }
                else if (diff < -0x38e)
                {
                    spin[2] = func_000B99D0(spin[2], -0x38e);
                    still = 0;
                }
                else
                {
                    // FAKEMATCH: the two equal arms steer which registers `still` and the constants get; the test itself
                    // leaves no code. Retail keeps `still` in edi from the entry (`mov edi, 1` at 0xB8A6D); with one plain
                    // store it goes to ebx.
                    if (still)
                    {
                        spin[2] = Angle(entry.pitch);
                    }
                    else
                    {
                        spin[2] = Angle(entry.pitch);
                    }
                }
            }
            int diff = -spin[1] - Angle(-entry.yaw);
            if (diff > 0x38e)
            {
                spin[1] += 0x38e;
                still = 0;
            }
            else if (diff < -0x38e)
            {
                spin[1] -= 0x38e;
                still = 0;
            }
            else
            {
                spin[1] = Angle(entry.yaw);
            }
        }
        else
        {
            flags_318 |= 0x20000000;
        }
        if ((flags_318 & 0x20000000) && still == 1 && func_0014C7F0(value_350.x - direction.x) <= 0.001f &&
            func_0014C7F0(value_350.y - direction.y) <= 0.002f && func_0014C7F0(value_350.z - direction.z) <= 0.001f)
            {
            velocity.x = 0;
            velocity.y = 0;
            velocity.z = 0;
            if (!motion_84)
            {
                state = 6;
            }
            else if (!motion_80)
            {
                motion_7c = 0;
                state = 5;
            }
            else
            {
                frame = time;
                motion_7c = motion_88;
                time = 0;
                weight = 0;
                func_0005EC20(current->target, (int)motion_88, 0, (int)motion_80, *(int *)&frame, motion_84, 0.0f, 0.0f);
                state = 4;
            }
            break;
        }
        if (motion_80)
        {
            time += 1.0f;
            if (time >= motion_80->frames - 1.0f)
            {
                time = 0;
            }
        }
        value_350.x = direction.x;
        value_350.y = direction.y;
        value_350.z = direction.z;
        if (!(entry.flags & 0x400000))
        {
            data_0022FCE8.func_00017D90(&shape.box, &value_350, 1, mesh.parts->sphere.radius);
            data_0022FCE8.func_00016260(&shape, -1);
        }
        if (!(entry.flags & 0x4000000))
        {
            extent[0] = func_0014C7F0(func_0014C640(spin[0]) * entry.width * 1.4f);
            extent[1] = func_0014C7F0(func_0014C620(spin[2]) * entry.depth * 1.4f);
            if (extent[0] > extent[1])
            {
                value_328 = extent[0];
            }
            else
            {
                value_328 = extent[1];
            }
            value_328 = height - func_0014C7F0(value_328);
        }
        break;
    }
    case 4:
        func_0005EC20(current->target, (int)motion_88, 0, (int)motion_80, *(int *)&frame, motion_84, 0.0f, weight);
        weight += 0.2f;
        if (weight >= 1.0f)
        {
            motion_7c = motion_84;
            state = 5;
        }
        break;
    case 5: {
        time += 1.0f;
        float last = motion_84->frames - 1.0f;
        if (time >= last)
        {
            time = last;
            state = 6;
        }
        break;
    }
    case 6:
        alpha -= 5;
        if (alpha < 0)
        {
            alpha = 0;
            state = 7;
            flags_318 |= 0x10000000;
        }
        break;
    }
    flags_318 &= ~0x20000000;
}
