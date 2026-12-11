/* const: 0x200000 */
struct Vector3 {
    float x;
    float y;
    float z;
};

struct Model_00018260 {
    int unknown_00;
    unsigned int faceCount;
    char unknown_08[0xc];
    unsigned int edgeCount;
};

struct Hit_00018260 {
    int faceCount;
    void *faces;
    int edgeCount;
    void *edges;
};

struct Hits_000C4C60 {
    int faceCount;
    void *faces;
    int edgeCount;
    void *edges;
};

struct Contact_000C4A90 {
    char unknown_00[0x2c];
    Vector3 facePoint;
    char unknown_38[0x18];
    Vector3 edgePoint;
};

struct Object_00016200 {
    int func_00018260(Model_00018260 *model, Vector3 *from, Vector3 *to, Hit_00018260 *hit, int mask, int flags);
    int func_000194B0(Hits_000C4C60 *hits, Contact_000C4A90 **nearest);
};

extern Object_00016200 data_0022FCE8;

void __fastcall func_0014C4C0(Vector3 *out, const Vector3 *from, const Vector3 *to);

struct Node {
    virtual ~Node();

    char unknown_04[0x40];
};

struct Desc_000E5380;

struct Object_000C60C0 {
    virtual void func_000C6090(Object_000C60C0 *previous, Desc_000E5380 *owner, int index);
    virtual void func_000C60C0();
};

struct Params_000F59B0 {
    char unknown_00[0x3c];
    float gravity;
    float maxFall;
};

// The child of Node whose table is at 0x1CF220 (constructor func_000F5E70, destructor func_000F60C0).
struct Object_000F55E0 : Node, Object_000C60C0 {
    Vector3 position;
    int value_54;
    char unknown_058[8];
    float speed_60;
    float velocityY;
    char unknown_068[0x28];
    unsigned int bits;
    char unknown_094[0x28];
    int state;
    Vector3 delta;
    Vector3 point;
    char unknown_0d8[0x2c];
    float fallStartY;
    char unknown_108[0x10];
    Params_000F59B0 *params;
    char unknown_11c[0x88];
    Model_00018260 shape;

    void func_000F59B0();
};

// Casts the object's ground ray through its collision shape (func_00018260 / func_000194B0): on a hit snaps the
// point at 0xcc to the contact and clears airborne flag 0x80; otherwise applies gravity from params at 0x118 and
// switches to state 0x10 after falling 30 units.
void Object_000F55E0::func_000F59B0()
{
    if (bits & 0x2000100) {
        return;
    }
    bits &= ~0x200;
    if (!(bits & 0x80) && speed_60 == 0.0f && velocityY == 0.0f) {
        return;
    }
    if (shape.faceCount > 0 || shape.edgeCount > 0) {
        Vector3 from = position;
        from.y += 3.0f;
        Vector3 to = point;
        if (!(bits & 0x200000)) {
            to.y -= 1.0f;
        }
        Hit_00018260 hits;
        if (data_0022FCE8.func_00018260(&shape, &from, &to, &hits, 0xffff, -1)) {
            Contact_000C4A90 *nearest;
            if (!data_0022FCE8.func_000194B0((Hits_000C4C60 *)&hits, &nearest)) {
                bits &= ~0x4000000;
                point = nearest->facePoint;
            } else {
                bits |= 0x4000000;
                point = nearest->edgePoint;
            }
            func_0014C4C0(&delta, &point, &position);
            if (!(bits & 0x200000)) {
                velocityY = delta.y;
            }
            bits &= ~0x80;
            return;
        }
    }
    if (!(bits & 0x200000) && velocityY > 0.0f) {
        velocityY = 0.0f;
    }
    velocityY -= params->gravity;
    float limit = -params->maxFall;
    if (velocityY < limit) {
        velocityY = limit;
    }
    value_54 = 0;
    if (bits & 0x80) {
        if (!(bits & 0x400000)) {
            if (fallStartY - point.y > 30.0f) {
                state = 0x10;
                bits |= 0x400000;
            }
        }
    } else {
        bits |= 0x80;
        fallStartY = point.y;
    }
}
