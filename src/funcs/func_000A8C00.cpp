/* sym: ?func_00011C90_1@Object_000A8B50@@UAEXXZ = 0x000A8C00 */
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

struct Touch_000AC0B0 {
    int busy;
    char unknown_04[4];
    Vector3 motion;
    char unknown_14[0x18];
    union {
        Vector3 direction;
        unsigned int dirBits[3];
    };
    Touch_000AC0B0 *next;
};

struct Item_000162A0 {
    int kind;
    int value;
    Mesh_00017F60 *mesh;
    Touch_000AC0B0 *touches;
    char unknown_10[0x14];
};

struct Shape_000EC910 {
    int unknown_00;
    unsigned int first;
    char unknown_08[0xc];
    unsigned int second;
    char unknown_18[0xc];
};

struct Sphere_000EC910;

// A face func_0001B5C0 found: its corners, the point on it and how far to push out of it.
struct Contact_000B9D20 {
    Vector3 corners[3];
    unsigned int flags;
    char unknown_28[4];
    Vector3 point;
    float distance;
    Vector3 push;
    char unknown_48[0x10];
};

// The other kind of hit func_000B9D20 can pick: corners, then the point at 0x50 and the push at 0x60.
struct Other_000B9D20 {
    Vector3 corners[3];
    char unknown_24[0x2c];
    Vector3 point;
    float distance;
    Vector3 push;
};

struct Hits_000B9D20 {
    Contact_000B9D20 *contacts;
    unsigned int count;
    Other_000B9D20 *others;
    unsigned int otherCount;
};

struct Plane_0007F030 {
    Vector3 point;
    float distance;
    Vector3 normal;
};

// The local plane: Plane_0007F030 and a spare word.
struct Face_000AC0B0 {
    Plane_0007F030 plane;
    float spare;
};

struct Box_00017CC0 {
    Vector3 min;
    Vector3 max;
};

struct Item_00016260 {
    int unknown_00;
    int value;
    Box_00017CC0 box;
    Shape_000EC910 shape;
};

struct Object_00016200 {
    int func_0001B5C0(Shape_000EC910 *shape, Sphere_000EC910 *sphere, int radius, int *hit, int mask, int limit);
};

extern Object_00016200 data_0022FCE8;

float func_0014C7F0(float value);
float __fastcall func_0014C6B0(const Vector3 *vector);
float __fastcall func_0014C800(const Vector3 *a, const Vector3 *b);
float __fastcall func_0014BD00(Vector3 *out, const Vector3 *point, const Plane_0007F030 *plane);
void func_0014BD80(Plane_0007F030 *plane, const Vector3 *a, const Vector3 *b, const Vector3 *c);
int func_000B9D20(Hits_000B9D20 *hits, Contact_000B9D20 **nearest);
int func_000BA800(int bank, int kind, int sound, void *position, int handle);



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
    int bank;
    int soundHandle;
    Params_000BAC60 placement;
    char unknown_48[8];
    int handle;
    float gravity;
    float friction;
    float limitZ;
    float limitX;
    unsigned int flags_64;
    char unknown_68[0xc];
    int sound;
    char unknown_78[0x10];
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
    Hits_000B9D20 hits;
    Item_000162A0 item;
    Mesh_00017F60 mesh;
    char unknown_1bc[4];
    void **reference;
    int link[2];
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
    virtual void func_00011C90_1();

    int unknown_040;
    Entry_000A8B50 *entries;
    unsigned int count;
};

// Slot 2: entries with flag 0x8000000 only drop their seen flags (a falling entry no longer shown at 0x10 ends as
// kind 10). A falling entry (3) is pushed by the first touch of kind 0 or 1 (0.7 of its speed, twice along the
// touch's direction, capped at 1.7; y set to it unless flag 0x2000000, capped at 2), plays its sound and keeps
// falling, then collides its sphere with the world: on the nearest face a velocity going into it is reflected (x and
// z by 2, y by 2 less 0x54) and the position pushed out, and the friction at 0x58 applies. A resting entry (1) that
// is seen and shown is knocked by the first such touch (2.5 times its speed against the direction) and starts
// falling. The seen flags are then cleared.
void Object_000A8B50::func_00011C90_1()
{
    for (unsigned int i = 0; i < count; i++) {
        if (entries[i].flags_64 & 0x8000000) {
            if (entries[i].kind == 3 && !entries[i].value_10) {
                entries[i].kind = 10;
            }
            entries[i].value_10 = 0;
            entries[i].seen = 0;
            continue;
        }
        switch (entries[i].kind) {
        case 3:
            for (Touch_000AC0B0 *touch = entries[i].item.touches; touch; touch = touch->next) {
                if (touch->busy == 0 || touch->busy == 1) {
                    float speed = func_0014C6B0(&touch->motion) * 0.7f;
                    if (touch->dirBits[0] != 0xffc00000) {
                        entries[i].velocity.x -= speed * touch->direction.x * 2.0f;
                        if (entries[i].velocity.x >= 1.7f) {
                            entries[i].velocity.x = 1.7f;
                        }
                    }
                    if (!(entries[i].flags_64 & 0x2000000) && touch->dirBits[1] != 0xffc00000) {
                        entries[i].velocity.y = speed;
                        if (entries[i].velocity.y >= 2.0f) {
                            entries[i].velocity.y = 2.0f;
                        }
                    }
                    if (touch->dirBits[2] != 0xffc00000) {
                        entries[i].velocity.z -= speed * touch->direction.z * 2.0f;
                        if (entries[i].velocity.z >= 1.7f) {
                            entries[i].velocity.z = 1.7f;
                        }
                    }
                    if (entries[i].sound != -1) {
                        entries[i].soundHandle = func_000BA800(entries[i].bank, 0, entries[i].sound,
                            &entries[i].position, entries[i].soundHandle);
                    }
                    entries[i].kind = 3;
                    break;
                }
            }
            if (entries[i].segment.shape.first > 0 || entries[i].segment.shape.second > 0) {
                if (data_0022FCE8.func_0001B5C0(&entries[i].segment.shape, (Sphere_000EC910 *)&entries[i].first,
                        *(int *)&entries[i].mesh.parts->radius, (int *)&entries[i].hits, 0xffff, -1)) {
                    Contact_000B9D20 *nearest;
                    Face_000AC0B0 face;
                    Vector3 point;
                    Vector3 foot;
                    if (func_000B9D20(&entries[i].hits, &nearest)) {
                        Other_000B9D20 *other = (Other_000B9D20 *)nearest;
                        func_0014BD80(&face.plane, &other->corners[0], &other->corners[1], &other->corners[2]);
                        if (func_0014C800(&face.plane.normal, &entries[i].velocity) < 0.0f) {
                            point.x = entries[i].velocity.x + other->point.x;
                            point.y = entries[i].velocity.y + other->point.y;
                            point.z = entries[i].velocity.z + other->point.z;
                            func_0014BD00(&foot, &point, &face.plane);
                            entries[i].velocity.x = (foot.x - point.x) * 2.0f + point.x - other->point.x;
                            entries[i].velocity.y = (2.0f - entries[i].gravity) * (foot.y - point.y)
                                + point.y - other->point.y;
                            entries[i].velocity.z = (foot.z - point.z) * 2.0f + point.z - other->point.z;
                        }
                        entries[i].position.x += other->push.x;
                        entries[i].position.y += other->push.y;
                        entries[i].position.z += other->push.z;
                    } else {
                        Contact_000B9D20 *contact = nearest;
                        func_0014BD80(&face.plane, &contact->corners[0], &contact->corners[1],
                            &contact->corners[2]);
                        if (func_0014C800(&face.plane.normal, &entries[i].velocity) < 0.0f) {
                            point.x = entries[i].velocity.x + contact->point.x;
                            point.y = entries[i].velocity.y + contact->point.y;
                            point.z = entries[i].velocity.z + contact->point.z;
                            func_0014BD00(&foot, &point, &face.plane);
                            entries[i].velocity.x = (foot.x - point.x) * 2.0f + point.x - contact->point.x;
                            entries[i].velocity.y = (2.0f - entries[i].gravity) * (foot.y - point.y)
                                + point.y - contact->point.y;
                            entries[i].velocity.z = (foot.z - point.z) * 2.0f + point.z - contact->point.z;
                        }
                        entries[i].position.x += contact->push.x;
                        entries[i].position.y += contact->push.y;
                        entries[i].position.z += contact->push.z;
                    }
                    entries[i].velocity.x -= entries[i].velocity.x * entries[i].friction;
                    entries[i].velocity.z -= entries[i].velocity.z * entries[i].friction;
                }
            }
            entries[i].second = entries[i].first;
            break;
        case 1:
            if (entries[i].seen && entries[i].shown) {
                for (Touch_000AC0B0 *touch = entries[i].item.touches; touch; touch = touch->next) {
                    if (touch->busy == 0 || touch->busy == 1) {
                        float speed = func_0014C6B0(&touch->motion);
                        if (touch->dirBits[0] != 0xffc00000) {
                            entries[i].velocity.x = speed * touch->direction.x * -2.5f;
                            if (entries[i].velocity.x >= 1.7f) {
                                entries[i].velocity.x = 1.7f;
                            }
                        }
                        if (!(entries[i].flags_64 & 0x2000000) && touch->dirBits[1] != 0xffc00000) {
                            entries[i].velocity.y = speed;
                            if (entries[i].velocity.y >= 2.0f) {
                                entries[i].velocity.y = 2.0f;
                            }
                        }
                        if (touch->dirBits[2] != 0xffc00000) {
                            entries[i].velocity.z = speed * touch->direction.z * -2.5f;
                            if (entries[i].velocity.z >= 1.7f) {
                                entries[i].velocity.z = 1.7f;
                            }
                        }
                        entries[i].kind = 3;
                        if (entries[i].sound != -1) {
                            entries[i].soundHandle = func_000BA800(entries[i].bank, 0, entries[i].sound,
                                &entries[i].position, entries[i].soundHandle);
                        }
                        break;
                    }
                }
            }
            break;
        }
        entries[i].seen = 0;
        entries[i].value_10 = 0;
        entries[i].shown = 0;
    }
}
