struct Node {
    virtual ~Node();

    char unknown_04[0x40];
};

struct Desc_000E5380;

// The second base (table 0x1CE1B8), two slots.
struct Object_000C60C0 {
    virtual void func_000C6090(Object_000C60C0 *previous, Desc_000E5380 *owner, int index);
    virtual void func_000C60C0();
};

struct Vector3 {
    float x;
    float y;
    float z;
};

struct Angles_000C1300 {
    int x;
    int y;
    int z;
};

// An entry of the list at 0x39c: its kind, a second direction at 0x8, the first at 0x1c, the speed at 0x28, the
// normal at 0x2c and the next entry at 0x38.
struct Frame_000C1490 {
    int kind;
    char unknown_04[4];
    Vector3 second;
    char unknown_14[8];
    Vector3 first;
    float speed;
    Vector3 normal;
    Frame_000C1490 *next;
};

struct Object_000C1440 {
};

// The object at data_00257CE8 (func_00157F10 is the engine's).
struct Object_00157F10 : Object_000C1440 {
    void func_000C1300(Angles_000C1300 *angles, Vector3 *direction);
    void func_000C1490(Vector3 *out, Frame_000C1490 *frame, float first, float second);
    void func_000C1DF0(const Vector3 *target, Vector3 *direction);
};

extern Object_00157F10 *data_00257CE8;

// The object in data_00257CE4: a speed at 0xb4 and a direction at 0xb8.
struct Object_000C1270 {
    char unknown_00[0xb4];
    float speed;
    Vector3 direction;
};

extern Object_000C1270 *data_00257CE4;

struct Object_000607B0 {
    int func_000651E0(int kind, void *position, Vector3 *direction);
};

struct Game {
    void *func_000128C0(int id);
};

extern Game *data_0022FCE0;

// The object the behaviour serves: its flags at 0xa4.
struct Object_000C5B50 {
    char unknown_00[0xa4];
    unsigned int flags;

    int func_000C5B10(int kind, void *data);
};

struct Object_00047470 {
    void func_00047970(void *data, int argument);
    void func_000480C0(unsigned int index);
};

void func_001BAA00();
void __fastcall func_001BAA50();
void __fastcall func_001BAAA0(float *vector);
void __fastcall func_001BAB20(Vector3 *out, const Vector3 *in);
void __fastcall func_0014C370(Vector3 *out, const Vector3 *in, float scale);
void __fastcall func_0014C410(Vector3 *out, const Vector3 *in);
float __fastcall func_0014C460(Vector3 *out, const Vector3 *in);
float __fastcall func_0014C800(const Vector3 *a, const Vector3 *b);
void __fastcall func_0014C3B0(Vector3 *out, const Vector3 *a, const Vector3 *b);

// The class whose tables are at 0x1CE1C8 (Node) and 0x1CE1C0 (Object_000C60C0 at +0x44).
struct Object_000C7910 : Node, Object_000C60C0 {
    Vector3 position;
    Angles_000C1300 angles;
    float speed;
    char unknown_064[0x2c];
    unsigned int flags;
    char unknown_094[0x1c];
    Object_000C5B50 *effects;
    char unknown_0b4[0x1c];
    Vector3 point;
    char unknown_0dc[0x50];
    Vector3 push;
    char unknown_138[0x4c];
    Object_00047470 *model;
    char unknown_188[0x14];
    void *pose;
    char unknown_1a0[0x9c];
    unsigned int flags2;
    char unknown_240[0x15c];
    Frame_000C1490 *entries;

    void func_000C83A0();
    void func_000C8400();
    void func_000C8460();
    void func_000C84B0();
    int func_000C8500();
    virtual void func_000C8F30();
};

// Walks the list at 0x39c. Kind 1 moves the point at 0xd0 by half its speed against its normal. Kind 0 (sets
// effect flag 0x800 when 1 is set) and kind 2 take the bounce of the entry (func_000C1490, scales 0.1/1 and
// 0.5/0.5) as the push at 0x12c: kind 0 lands when the flat push is long enough (the speed of data_00257CE4 above
// 1.39), else it moves back by its speed unless func_000C8500 holds (flag 0x80); kind 2 always lands, at the
// push's length. Landing turns by the facing like func_000C8D30 (speed clamped to 2.31), turns the direction of
// data_00257CE4 towards the push, updates the flags and tells node 0xe8 (kind 0x24) and the effects (0x10) where
// the model's parts 8 and 11 are. Without landing, flag 0x800000 is cleared.
void Object_000C7910::func_000C8F30()
{
    float reach = 0.0f;
    Vector3 at;
    Frame_000C1490 *entry;
    int land = 0;
    for (entry = entries; entry; entry = entry->next) {
        if (entry->kind == 0) {
            if (effects->flags & 1) {
                effects->flags |= 0x800;
            }
            data_00257CE8->func_000C1490(&push, entry, 0.1f, 1.0f);
            if (push.x != 0.0f || push.z != 0.0f) {
                push.y = 0.0f;
                func_0014C410(&push, &push);
                reach = data_00257CE4->speed;
                if (reach > 1.3888888f) {
                    land = 1;
                    break;
                }
            }
            if (!func_000C8500()) {
                func_0014C370(&push, &entry->normal, -entry->speed);
                point.x += push.x;
                flags |= 0x80;
                point.z += push.z;
            }
            break;
        }
        if (entry->kind == 1) {
            func_0014C370(&push, &entry->normal, entry->speed * -0.5f);
            point.x += push.x;
            point.z += push.z;
        } else if (entry->kind == 2) {
            data_00257CE8->func_000C1490(&push, entry, 0.5f, 0.5f);
            if (push.x != 0.0f || push.y != 0.0f || push.z != 0.0f) {
                reach = func_0014C460(&push, &push);
            }
            land = 1;
            break;
        }
    }
    if (!land) {
        flags &= ~0x800000;
        return;
    }
    data_00257CE8->func_000C1300(&angles, &at);
    float dot = func_0014C800(&push, &at);
    speed = reach;
    if (dot > 0.7f) {
        func_000C83A0();
    } else if (dot < -0.7f) {
        func_000C8400();
    } else {
        Vector3 side;
        func_0014C3B0(&side, &at, &push);
        if (side.y >= 0.0f) {
            func_000C8460();
        } else {
            func_000C84B0();
        }
    }
    if (speed > 2.3148148f) {
        speed = 2.3148148f;
    }
    data_00257CE8->func_000C1DF0(&data_00257CE4->direction, &push);
    flags = (flags & ~0x5008040) | 0xa00000;
    flags2 &= ~0x41b;
    func_001BAA00();
    func_001BAAA0(&position.x);
    model->func_00047970(pose, 0);
    model->func_000480C0(8);
    func_001BAB20(&at, 0);
    Object_000607B0 *node = (Object_000607B0 *)data_0022FCE0->func_000128C0(0xe8);
    if (node) {
        node->func_000651E0(0x24, &at, 0);
    }
    model->func_000480C0(0xb);
    func_001BAB20(&at, 0);
    effects->func_000C5B10(0x10, &at);
    func_001BAA50();
}
