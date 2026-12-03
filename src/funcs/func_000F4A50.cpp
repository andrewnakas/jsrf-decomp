/* sym: ??0Object_000CCE00@@QAE@XZ = 0x000CC620 */
/* sym: ??0Object_000C3D90@@QAE@XZ = 0x000C4090 */
/* sym: ??0Object_000F4A30@@QAE@PAUNode@@HI@Z = 0x000F4820 */
struct Vector3 {
    float x;
    float y;
    float z;
};

struct Rotation_000D4F40 {
    int x;
    int y;
    int z;
};

struct Game {
    int func_000128E0(int first, int last);
};

extern Game *data_0022FCE0;

void func_001BAA00();
void __fastcall func_001BAA50();
void __fastcall func_001BAAA0(float *position);
void __fastcall func_001BB2E0(int angle);
void __fastcall func_001BB330(int angle);
void __fastcall func_001BB380(int angle);
void __fastcall func_001BAB20(Vector3 *result, const Vector3 *point);

struct Node {
    virtual ~Node();

    char unknown_04[0x40];
};

struct Limits_000D4F40 {
    char unknown_00[0x48];
    int value_48;
    char unknown_4c[0x10];
};

struct States_000D4F40 {
    char unknown_00[0x100];
};

struct Object_000CCE00 {
    Object_000CCE00();

    int unknown_00;
    void *owner;
    char unknown_08[0x28];
    Limits_000D4F40 *limits;
    char unknown_34[0xd4];
};

struct Object_000C3D90 {
    Object_000C3D90();

    int unknown_00;
    void *owner;
    char unknown_08[0xc];
    States_000D4F40 *states;
};

struct Desc_000E5380 : Node {
    Vector3 position;
    Rotation_000D4F40 rotation;
    char unknown_5c[0x3c];
    unsigned int count;
    char unknown_9c[0x2c];
    Vector3 *points;
    char unknown_cc[4];
    int chain;
    Object_000CCE00 *behaviour;
    Object_000C3D90 *part;
    char unknown_dc[0xc];
    int (*handler)(int event, Vector3 *position);
};

struct Object_000C60C0 {
    virtual void func_000C6090(Object_000C60C0 *previous, Desc_000E5380 *owner, int index);

    Vector3 position;
    Rotation_000D4F40 rotation;
    char unknown_1c[0x44];
    Vector3 position_60;
};

// The 0x3cc-byte Node child func_000F4820 builds, a link of the chain at 0x44: a third position at 0xd0, the
// behaviour at 0x3b4.
struct Object_000F4A30 : Node, Object_000C60C0 {
    Object_000F4A30(Node *owner, int id, unsigned int flags);

    char unknown_0b0[0x20];
    Vector3 position_d0;
    char unknown_0dc[0x2d8];
    Object_000CCE00 *behaviour;
    char unknown_3b8[0x14];
};

extern Limits_000D4F40 data_0021B450;
extern States_000D4F40 data_0021B4AC;
extern int *data_0021B4BC;
extern Vector3 *data_0021B5AC[];

int func_000F46B0(int event, Vector3 *position);

// Factory of the table at 0x215D68: attaches an Object_000CCE00 behaviour (limits at 0x21B450), an Object_000C3D90
// part (states at 0x21B4AC), the point list for its count and func_000F46B0 as its event handler, then spawns and
// chains one Object_000F4A30 per point in the object's frame.
void func_000F4A50(Desc_000E5380 *desc)
{
    Object_000CCE00 *behaviour = new Object_000CCE00;
    Object_000C3D90 *part = new Object_000C3D90;
    behaviour->limits = &data_0021B450;
    behaviour->owner = desc;
    part->owner = desc;
    part->states = &data_0021B4AC;
    data_0021B4BC = &behaviour->limits->value_48;
    desc->behaviour = behaviour;
    desc->part = part;
    desc->points = data_0021B5AC[desc->count];
    desc->chain = 0;
    desc->handler = func_000F46B0;
    func_001BAA00();
    func_001BAAA0(&desc->position.x);
    func_001BB380(desc->rotation.z);
    func_001BB330(desc->rotation.y + 0x8000);
    func_001BB2E0(desc->rotation.x);
    Object_000C60C0 *previous = 0;
    for (unsigned int i = 0; i < desc->count; i++) {
        Object_000F4A30 *child = new Object_000F4A30(desc, data_0022FCE0->func_000128E0(0x12b2, 0x13b2), 0);
        child->behaviour = behaviour;
        child->func_000C6090(previous, desc, i);
        previous = child;
        func_001BAB20(&previous->position, &desc->points[i]);
        child->position_d0 = previous->position;
        previous->position_60 = previous->position;
        previous->rotation = desc->rotation;
    }
    func_001BAA50();
}
