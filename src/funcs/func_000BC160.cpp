/* sym: ?func_00011C90_1@Object_000BC0C0@@UAEXXZ = 0x000BC160 */
struct Node {
    virtual ~Node();
    virtual void func_00011C90();
    virtual void func_00011C90_1();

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

struct Plane_0007F030 {
    Vector3 point;
    float distance;
    Vector3 normal;
};

struct Touch_000B94B0 {
    int busy;
    char unknown_04[4];
    Vector3 motion;
    char unknown_14[0x18];
    Vector3 direction;
    Touch_000B94B0 *next;
    Vector3 shift;
};

// A plane with one spare float after it.
struct Face_000BC160 {
    Plane_0007F030 plane;
    float spare;
};

struct Face_000BFA20 {
    char unknown_00[0x24];
    unsigned char kind;
    char unknown_25[0xe3];
};

struct Shape_000EC910 {
    Face_000BFA20 *faces;
    unsigned int first;
    char unknown_08[0xc];
    unsigned int second;
    char unknown_18[0xc];
};

struct Sphere_000EC910;

struct Contact_000C4A90 {
    Vector3 corners[3];
    unsigned char kind;
    char unknown_25[7];
    Vector3 offset;
    char unknown_38[4];
    Vector3 push;
    char unknown_48[8];
    Vector3 edgeOffset;
    char unknown_5c[4];
    Vector3 edgePush;
};

struct Hits_000C4C60 {
    Contact_000C4A90 *contacts;
    unsigned int count;
    Contact_000C4A90 *others;
    unsigned int otherCount;
};

struct Object_00016200 {
    int func_0001B5C0(Shape_000EC910 *shape, Sphere_000EC910 *sphere, int radius, int *hit, int mask, int limit);
    int func_000194B0(Hits_000C4C60 *hits, Contact_000C4A90 **nearest);
};

extern Object_00016200 data_0022FCE8;

struct Params_000BC160 {
    char unknown_00[0xc];
    int radius;
};

float __fastcall func_0014C6B0(const Vector3 *vector);
float func_0014C7F0(float value);
float __fastcall func_0014C800(const Vector3 *a, const Vector3 *b);
void func_0014BD80(Plane_0007F030 *plane, const Vector3 *a, const Vector3 *b, const Vector3 *c);
float __fastcall func_0014BD00(Vector3 *out, const Vector3 *point, const Plane_0007F030 *plane);
int func_000BA800(int bank, int kind, int sound, void *position, int handle);

// An entry of the table at 0x44 (0x1d0 bytes; only the fields used here).
struct Entry_000BC0C0 {
    int used;
    char unknown_004[4];
    int state;
    char unknown_00c[8];
    int seen;
    int posed;
    int shown;
    char unknown_020[0x28];
    unsigned int flags;
    char unknown_04c[0xc];
    float bounce;
    float friction;
    char unknown_060[0x20];
    int sound;
    char unknown_084[8];
    int bank;
    int soundHandle;
    unsigned int flags_94;
    Vector3 position;
    char unknown_0a4[0x1c];
    Vector3 center;
    Vector3 previous;
    Vector3 velocity;
    char unknown_0e4[0x7c];
    Shape_000EC910 shape;
    Hits_000C4C60 hits;
    char unknown_194[0xc];
    Touch_000B94B0 *touches;
    char unknown_1a4[0x14];
    Params_000BC160 *params;
    char unknown_1bc[0x14];
};

// One of 17 direct children of Node that share slots 4, 5, 6, 12 and 15 (table 0x1CDAA0).
struct Object_000BC0C0 : Node {
    virtual void func_00011C90_1();

    char unknown_040[4];
    Entry_000BC0C0 *entries;
    unsigned int count;
};

// Slot 2 (the move) over the entries at 0x44 in use. State 1 (resting, seen and shown): the first touch of kind 0
// or 1 moving faster than 0.01 kicks it away (velocity against the touch's direction, each component at most 2,
// flag 0x80000000, state 3, sound). State 3 (flying): the same kick adds to the velocity, then against the world
// (func_0001B5C0/func_000194B0) the velocity is reflected off the nearest contact's plane (by 1.5, or by 2 for a
// plain contact, y by 1.5 less the bounce at 0x58) and a plain contact pushes the entry out; friction (0x5c) damps x
// and z and flag 0x20000000 is set; each component is kept at most 2 and the centre is kept as the previous one.
// An entry in state 3 (or 1 with flag 0x400000) that was not posed goes to state 10; the seen/posed/shown marks
// are cleared.
void Object_000BC0C0::func_00011C90_1()
{
    for (unsigned int i = 0; i < count; i++) {
        if (!entries[i].used) {
            continue;
        }
        switch (entries[i].state) {
        case 3: {
            Touch_000B94B0 *touch;
            for (touch = entries[i].touches; touch;) {
                if (touch->busy == 0 || touch->busy == 1) {
                    break;
                }
            }
            if (touch) {
                float speed = func_0014C6B0(&touch->motion);
                if (speed > 0.01f) {
                    float kick = -(speed * touch->direction.x);
                    entries[i].velocity.x += kick;
                    entries[i].velocity.y = func_0014C7F0(-(speed * touch->direction.y));
                    if (entries[i].velocity.y > 2.0f) {
                        entries[i].velocity.y = 2.0f;
                    }
                    kick = -(speed * touch->direction.z);
                    entries[i].velocity.z += kick;
                    if (entries[i].sound != -1) {
                        entries[i].soundHandle = func_000BA800(entries[i].bank, 0, entries[i].sound,
                                                               &entries[i].position, entries[i].soundHandle);
                    }
                }
            }
            if ((entries[i].shape.first > 0 || entries[i].shape.second > 0) &&
                data_0022FCE8.func_0001B5C0(&entries[i].shape, (Sphere_000EC910 *)&entries[i].center,
                                            entries[i].params->radius, (int *)&entries[i].hits, 0xffff, -1)) {
                Contact_000C4A90 *nearest;
                Face_000BC160 face;
                if (data_0022FCE8.func_000194B0(&entries[i].hits, &nearest)) {
                    Contact_000C4A90 *contact = nearest;
                    func_0014BD80(&face.plane, &contact->corners[0], &contact->corners[1], &contact->corners[2]);
                    if (func_0014C800(&face.plane.normal, &entries[i].velocity) < 0.0f) {
                        Vector3 moved;
                        Vector3 reflected;
                        moved.x = entries[i].velocity.x + contact->edgeOffset.x;
                        moved.y = entries[i].velocity.y + contact->edgeOffset.y;
                        moved.z = entries[i].velocity.z + contact->edgeOffset.z;
                        func_0014BD00(&reflected, &moved, &face.plane);
                        entries[i].velocity.x = (reflected.x - moved.x) * 1.5f + moved.x - contact->edgeOffset.x;
                        entries[i].velocity.y = func_0014C7F0((1.5f - entries[i].bounce) * (reflected.y - moved.y) +
                                                              moved.y - contact->edgeOffset.y);
                        entries[i].velocity.z = (reflected.z - moved.z) * 1.5f + moved.z - contact->edgeOffset.z;
                    }
                } else {
                    Contact_000C4A90 *contact = nearest;
                    func_0014BD80(&face.plane, &contact->corners[0], &contact->corners[1], &contact->corners[2]);
                    if (func_0014C800(&face.plane.normal, &entries[i].velocity) < 0.0f) {
                        Vector3 moved;
                        Vector3 reflected;
                        moved.x = entries[i].velocity.x + contact->offset.x;
                        moved.y = entries[i].velocity.y + contact->offset.y;
                        moved.z = entries[i].velocity.z + contact->offset.z;
                        func_0014BD00(&reflected, &moved, &face.plane);
                        entries[i].velocity.x = (reflected.x - moved.x) * 2.0f + moved.x - contact->offset.x;
                        entries[i].velocity.y = func_0014C7F0((1.5f - entries[i].bounce) * (reflected.y - moved.y) +
                                                              moved.y - contact->offset.y);
                        entries[i].velocity.z = (reflected.z - moved.z) * 2.0f + moved.z - contact->offset.z;
                    }
                    entries[i].position.x += contact->push.x;
                    if (contact->push.y > 0.0f) {
                        entries[i].position.y += func_0014C7F0(contact->push.y);
                    }
                    entries[i].position.z += contact->push.z;
                }
                entries[i].velocity.x -= entries[i].friction * entries[i].velocity.x;
                entries[i].velocity.z -= entries[i].friction * entries[i].velocity.z;
                entries[i].flags_94 |= 0x20000000;
            }
            if (entries[i].velocity.x >= 2.0f) {
                entries[i].velocity.x = 2.0f;
            }
            if (entries[i].velocity.y >= 2.0f) {
                entries[i].velocity.y = 2.0f;
            }
            if (entries[i].velocity.z >= 2.0f) {
                entries[i].velocity.z = 2.0f;
            }
            entries[i].previous = entries[i].center;
            break;
        }
        case 1:
            if (entries[i].seen && entries[i].shown) {
                Touch_000B94B0 *touch;
                for (touch = entries[i].touches; touch; touch = touch->next) {
                    if (touch->busy == 0 || touch->busy == 1) {
                        break;
                    }
                }
                if (touch) {
                    float speed = func_0014C6B0(&touch->motion);
                    if (speed > 0.01f) {
                        entries[i].velocity.x = -(speed * touch->direction.x);
                        if (entries[i].velocity.x >= 2.0f) {
                            entries[i].velocity.x = 2.0f;
                        }
                        entries[i].velocity.y = func_0014C7F0(speed * touch->direction.y);
                        if (entries[i].velocity.y >= 2.0f) {
                            entries[i].velocity.y = 2.0f;
                        }
                        entries[i].velocity.z = -(speed * touch->direction.z);
                        if (entries[i].velocity.z >= 2.0f) {
                            entries[i].velocity.z = 2.0f;
                        }
                        entries[i].flags_94 |= 0x80000000;
                        entries[i].state = 3;
                        if (entries[i].sound != -1) {
                            entries[i].soundHandle = func_000BA800(entries[i].bank, 0, entries[i].sound,
                                                                   &entries[i].position, entries[i].soundHandle);
                        }
                    }
                }
            }
            break;
        }
        if (entries[i].flags & 0x400000) {
            if ((entries[i].state == 1 || entries[i].state == 3) && !entries[i].posed) {
                entries[i].state = 10;
            }
        } else {
            if (entries[i].state == 3 && !entries[i].posed) {
                entries[i].state = 10;
            }
        }
        entries[i].seen = 0;
        entries[i].posed = 0;
        entries[i].shown = 0;
    }
}
