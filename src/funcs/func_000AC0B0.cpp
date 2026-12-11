/* sym: ?func_00011C90_1@Object_000AB670@@UAEXXZ = 0x000AC0B0 */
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

void __fastcall func_001BA9C0();
void __fastcall func_001BAA50();
void __fastcall func_001BAAA0(float *vector);
void __fastcall func_001BAC50(int *angles, int order);
void __fastcall func_001BAB20(Vector3 *out, const Vector3 *in);
float func_0014C7F0(float value);
unsigned int func_0014C690(float value);
int func_0014C7D0(float x, float z);
float __fastcall func_0014C6B0(const Vector3 *vector);
float __fastcall func_0014C800(const Vector3 *a, const Vector3 *b);
float __fastcall func_0014BD00(Vector3 *out, const Vector3 *point, const Plane_0007F030 *plane);
void func_0014BD80(Plane_0007F030 *plane, const Vector3 *a, const Vector3 *b, const Vector3 *c);
int func_000B9D20(Hits_000B9D20 *hits, Contact_000B9D20 **nearest);
int func_000BA800(int bank, int kind, int sound, void *position, int handle);

struct Game {
    void *func_000128C0(int id);
};

extern Game *data_0022FCE0;

struct Object_000607B0 {
    int func_000651E0(int kind, void *data, Vector3 *direction);
};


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
    char unknown_40[8];
    int effectKind;
    int sound;
    float tilt;
    float gravity;
    float friction;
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
    float speed;
    int bounces;
    int spin;
    float spinSpeed;
    int effect;
    Vector3 effectDirection;
    int bank;
    int soundHandle;
    char unknown_ec[4];
    int alpha;
    char unknown_f4[0x40];
    int value_134;
    int value_138;
    int id;
    Item_00016260 segment;
    Hits_000B9D20 hits;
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
    virtual void func_00011C90_1();

    char unknown_040[4];
    Entry_000AB670 *entries;
    unsigned int count;
};

// Slot 2: entries with flag 0x10000000 only drop their seen flags (a falling entry no longer shown at 0x10 ends as
// kind 10). Otherwise a falling or sliding entry (3, 8) is knocked by the first touch of kind 0 or 1 moving faster
// than 0.01 (velocity from the touch's direction, capped at 1.7 / 1.5, tilt count, heading from the direction
// unless flag 0x20000000, sound), then collides its sphere with the world: on the nearest face a velocity going into
// it is reflected (x and z by 2, y by 2 - 5 * 0x54 while falling) and the position pushed out, and a falling entry
// takes the friction at 0x58. A resting entry (1) that is seen and not in state 2 or 3 at 0x134 is knocked the same
// way and starts falling, starting its effect once (flag 0x20000000). The seen flags are then cleared.
void Object_000AB670::func_00011C90_1()
{
    for (unsigned int i = 0; i < count; i++) {
        if (entries[i].flags_5c & 0x10000000) {
            if (entries[i].kind == 3 && !entries[i].value_10) {
                entries[i].kind = 10;
            }
            entries[i].value_10 = 0;
            entries[i].seen = 0;
            continue;
        }
        switch (entries[i].kind) {
        case 3:
        case 8:
            for (Touch_000AC0B0 *touch = entries[i].item.touches; touch; touch = touch->next) {
                if (touch->busy == 0 || touch->busy == 1) {
                    float speed = func_0014C6B0(&touch->motion);
                    if (speed > 0.01f) {
                        if (touch->dirBits[0] != 0xffc00000) {
                            entries[i].velocity.x = speed * touch->direction.x * -2.0f;
                            if (entries[i].velocity.x >= 1.7f) {
                                entries[i].velocity.x = 1.7f;
                            }
                        }
                        if (touch->dirBits[1] != 0xffc00000) {
                            if (!(entries[i].flags_5c & 0xc0000000)) {
                                entries[i].velocity.y = speed * 0.5f;
                                entries[i].bounces = 2;
                            } else {
                                entries[i].velocity.y = speed * 0.7f;
                                entries[i].bounces = func_0014C690(entries[i].velocity.y / entries[i].gravity * 0.25f);
                            }
                            if (entries[i].velocity.y >= 1.5f) {
                                entries[i].velocity.y = 1.5f;
                            }
                        }
                        if (touch->dirBits[2] != 0xffc00000) {
                            entries[i].velocity.z = speed * touch->direction.z * -2.0f;
                            if (entries[i].velocity.z >= 1.7f) {
                                entries[i].velocity.z = 1.7f;
                            }
                        }
                        entries[i].flags &= ~0x40000000;
                        entries[i].speed = speed * 0.7f;
                        if (!(entries[i].flags_5c & 0x20000000)) {
                            entries[i].angles[1] = func_0014C7D0(-touch->direction.x, -touch->direction.z);
                        }
                        entries[i].spin = 0;
                        entries[i].kind = 3;
                        entries[i].flags |= 0x10000000;
                        if (entries[i].sound != -1) {
                            entries[i].soundHandle = func_000BA800(entries[i].bank, 0, entries[i].sound,
                                &entries[i].position, entries[i].soundHandle);
                        }
                    }
                    break;
                }
            }
            entries[i].flags &= ~0x10000000;
            if (entries[i].segment.shape.first > 0 || entries[i].segment.shape.second > 0) {
                if (data_0022FCE8.func_0001B5C0(&entries[i].segment.shape, (Sphere_000EC910 *)&entries[i].first,
                        *(int *)&entries[i].mesh.parts->radius, (int *)&entries[i].hits, 0xffff, -1)) {
                    Contact_000B9D20 *nearest;
                    Face_000AC0B0 face;
                    if (func_000B9D20(&entries[i].hits, &nearest)) {
                        Other_000B9D20 *other = (Other_000B9D20 *)nearest;
                        func_0014BD80(&face.plane, &other->corners[0], &other->corners[1], &other->corners[2]);
                        if (func_0014C800(&face.plane.normal, &entries[i].velocity) < 0.0f) {
                            Vector3 point;
                            Vector3 foot;
                            point.x = entries[i].velocity.x + other->point.x;
                            point.y = entries[i].velocity.y + other->point.y;
                            point.z = entries[i].velocity.z + other->point.z;
                            func_0014BD00(&foot, &point, &face.plane);
                            entries[i].velocity.x = (foot.x - point.x) * 2.0f + point.x - other->point.x;
                            if (entries[i].kind == 3) {
                                entries[i].velocity.y = (2.0f - entries[i].gravity * 5.0f) * (foot.y - point.y)
                                    + point.y - other->point.y;
                            }
                            entries[i].velocity.z = (foot.z - point.z) * 2.0f + point.z - other->point.z;
                        }
                        entries[i].position.x += other->push.x;
                        if (entries[i].kind == 3) {
                            entries[i].position.y += other->push.y;
                        }
                        entries[i].position.z += other->push.z;
                    } else {
                        Contact_000B9D20 *contact = nearest;
                        func_0014BD80(&face.plane, &contact->corners[0], &contact->corners[1], &contact->corners[2]);
                        if (func_0014C800(&face.plane.normal, &entries[i].velocity) < 0.0f) {
                            Vector3 point;
                            Vector3 foot;
                            point.x = entries[i].velocity.x + contact->point.x;
                            point.y = entries[i].velocity.y + contact->point.y;
                            point.z = entries[i].velocity.z + contact->point.z;
                            func_0014BD00(&foot, &point, &face.plane);
                            entries[i].velocity.x = (foot.x - point.x) * 2.0f + point.x - contact->point.x;
                            if (entries[i].kind == 3) {
                                entries[i].velocity.y = (2.0f - entries[i].gravity * 5.0f) * (foot.y - point.y)
                                    + point.y - contact->point.y;
                            }
                            entries[i].velocity.z = (foot.z - point.z) * 2.0f + point.z - contact->point.z;
                        }
                        entries[i].position.x += contact->push.x;
                        if (entries[i].kind == 3) {
                            entries[i].position.y += contact->push.y;
                        }
                        entries[i].position.z += contact->push.z;
                    }
                    if (entries[i].kind == 3) {
                        entries[i].velocity.x -= entries[i].velocity.x * entries[i].friction;
                        entries[i].velocity.z -= entries[i].velocity.z * entries[i].friction;
                    }
                }
            }
            entries[i].second = entries[i].first;
            break;
        case 1:
            if (entries[i].seen && entries[i].value_134 != 2 && entries[i].value_134 != 3) {
                for (Touch_000AC0B0 *touch = entries[i].item.touches; touch; touch = touch->next) {
                    if (touch->busy == 0 || touch->busy == 1) {
                        float speed = func_0014C6B0(&touch->motion);
                        if (speed > 0.01f) {
                            if (touch->dirBits[0] != 0xffc00000) {
                                entries[i].velocity.x = speed * touch->direction.x * -2.0f;
                                if (entries[i].velocity.x >= 1.7f) {
                                    entries[i].velocity.x = 1.7f;
                                }
                            }
                            if (touch->dirBits[1] != 0xffc00000) {
                                if (!(entries[i].flags_5c & 0xc0000000)) {
                                    entries[i].velocity.y = speed * 0.5f;
                                    entries[i].bounces = 1;
                                } else {
                                    entries[i].velocity.y = speed;
                                    entries[i].bounces = func_0014C690(entries[i].velocity.y / entries[i].gravity
                                        * 0.25f);
                                }
                                if (entries[i].velocity.y >= 1.5f) {
                                    entries[i].velocity.y = 1.5f;
                                }
                            }
                            if (touch->dirBits[2] != 0xffc00000) {
                                entries[i].velocity.z = speed * touch->direction.z * -2.0f;
                                if (entries[i].velocity.z >= 1.7f) {
                                    entries[i].velocity.z = 1.7f;
                                }
                            }
                            entries[i].speed = speed * 0.7f;
                            if (!(entries[i].flags_5c & 0x20000000)) {
                                entries[i].angles[1] = func_0014C7D0(-touch->direction.x, -touch->direction.z);
                            }
                            entries[i].spin = 0;
                            entries[i].flags &= ~0x40000000;
                            entries[i].flags |= 0x10000000;
                            entries[i].kind = 3;
                            if (!(entries[i].flags & 0x20000000) && entries[i].effectKind != -1) {
                                Vector3 point;
                                func_001BA9C0();
                                func_001BAAA0(&entries[i].position.x);
                                func_001BAC50(entries[i].angles, 0);
                                func_001BAB20(&point, &entries[i].offset);
                                func_001BAA50();
                                Object_000607B0 *effects = (Object_000607B0 *)data_0022FCE0->func_000128C0(0xe8);
                                if (effects) {
                                    entries[i].effect = effects->func_000651E0(entries[i].effectKind, &point, 0);
                                }
                                entries[i].flags |= 0x20000000;
                            }
                            if (entries[i].sound != -1) {
                                entries[i].soundHandle = func_000BA800(entries[i].bank, 0, entries[i].sound,
                                    &entries[i].position, entries[i].soundHandle);
                            }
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
