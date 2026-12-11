struct Vector3 {
    float x;
    float y;
    float z;
};

void __fastcall func_001BA9C0();
void func_001BAA00();
void __fastcall func_001BAA50();
void __fastcall func_001BAAA0(float *position);
void __fastcall func_001BAB20(Vector3 *out, const Vector3 *in);
void __fastcall func_001BAC00(Vector3 *out, const Vector3 *in);
void func_001BB2B0(float scale);
void __fastcall func_001BB330(int angle);
void __fastcall func_0014CD50(Vector3 *out, const Vector3 *in);
float __fastcall func_0014C800(const Vector3 *a, const Vector3 *b);
void __fastcall func_0014C3B0(Vector3 *out, const Vector3 *a, const Vector3 *b);

// The object in data_00257CE4: its point at 0xb8.
struct Object_000C1270 {
    char unknown_00[0xb8];
    Vector3 point_b8;
};

// The object in data_00257CE8.
struct Object_00157F10 {
    void func_000C1DF0(const Vector3 *target, Vector3 *direction);
};

extern Object_000C1270 *data_00257CE4;
extern Object_00157F10 *data_00257CE8;
extern Vector3 data_002165D4;

struct Object_000607B0 {
    int func_000651E0(int kind, void *data, Vector3 *direction);
    void func_00060810(int key);
};

struct Game {
    void *func_000128C0(int id);
};

extern Game *data_0022FCE0;

// What func_000128C0(0x2c) returns.
struct Player_000D4860 {
    char unknown_000[0xe60];
    unsigned int count;
};

// The owner at 0x4: position at 0x44, angles at 0x50, the two values at 0x5c and 0x60 and the flags at 0xa4.
struct Object_000C5B50 {
    char unknown_00[0x44];
    Vector3 position;
    int angles_x;
    int angles_y;
    int angles_z;
    float value_5c;
    float value_60;
    char unknown_64[0x40];
    unsigned int flags;

    int func_000C5B10(int message, void *data);
};

struct Object_00047470 {
    virtual ~Object_00047470();
    void func_00047970(void *data, int argument);
    void func_000480C0(unsigned int index);
};

// The body at 0x58: its model first.
struct Body_000CF6D0 {
    Object_00047470 *model;
};

// A hit's place: its point at 0x2c.
struct Hit_000CE2D0 {
    char unknown_00[0x2c];
    Vector3 point;
};

// The state handlers of the table at 0x2165F4 (owner at 4).
struct Object_000CE220 {
    int unknown_00;
    Object_000C5B50 *owner;
    int state;
    char unknown_0c[0x38];
    int hits;
    char unknown_48[4];
    Vector3 direction;
    Body_000CF6D0 *body;
    char unknown_5c[0x1c];
    void *pose;
    char unknown_7c[0x18];
    int value_94;
    char unknown_98[0x18];
    Hit_000CE2D0 *hit;
    char unknown_b4[0x80];
    int key;

    int func_000CE2D0();
};

// 0 unless a hit is pending at 0xb0 and the player (func_000128C0(0x2c)) has its count at 0xe60. Then counts the
// hit at 0x44, sets flag 0x4000000 on the owner, takes the way to the hit (func_0014CD50) and hands it to
// data_00257CE8 (func_000C1DF0) with the point at 0xb8 of data_00257CE4. The owner's forward direction (0, 0, 1
// turned by its angle) against that way picks the state and 0x94: in front 0x11/0xd, behind 0x14/0xf, else by
// side 0x17/0x11 or 0x19/0x13. The owner gets 2.3148 and 0.9259 at 0x5c and 0x60, the model is posed under the
// owner's transform and node 0xe8 gets effect 0x7f at the point data_002165D4; on the first hit effect 0x57 and
// owner message 0x45, on the second 0x58 and 0x46 (the effect's key at 0x134, the old one dropped first). Then 1.
int Object_000CE220::func_000CE2D0()
{
    Vector3 forward;
    Vector3 point;
    if (hit == 0) {
        return 0;
    }
    Player_000D4860 *player = (Player_000D4860 *)data_0022FCE0->func_000128C0(0x2c);
    if (player == 0 || player->count <= 0) {
        return 0;
    }
    hits++;
    owner->flags |= 0x4000000;
    func_0014CD50(&direction, &hit->point);
    data_00257CE8->func_000C1DF0(&data_00257CE4->point_b8, &direction);
    Vector3 *way = &hit->point;
    forward.x = 0.0f;
    forward.y = 0.0f;
    forward.z = 1.0f;
    func_001BAA00();
    func_001BB330(owner->angles_y);
    func_001BAC00(&forward, &forward);
    func_001BAA50();
    float dot = func_0014C800(&forward, way);
    if (dot >= 0.707f) {
        state = 0x11;
        value_94 = 0xd;
    } else if (dot <= -0.707f) {
        state = 0x14;
        value_94 = 0xf;
    } else {
        func_0014C3B0(&forward, way, &forward);
        if (forward.y >= 0.0f) {
            state = 0x17;
            value_94 = 0x11;
        } else {
            state = 0x19;
            value_94 = 0x13;
        }
    }
    owner->value_5c = 2.3148148f;
    owner->value_60 = 0.9259259f;
    func_001BA9C0();
    func_001BAAA0(&owner->position.x);
    func_001BB2B0(2.0f);
    body->model->func_00047970(pose, 0);
    body->model->func_000480C0(8);
    func_001BAB20(&point, &data_002165D4);
    func_001BAA50();
    Object_000607B0 *node = (Object_000607B0 *)data_0022FCE0->func_000128C0(0xe8);
    if (node) {
        node->func_000651E0(0x7f, &point, 0);
    }
    if (hits == 1) {
        if (key >= 0) {
            node = (Object_000607B0 *)data_0022FCE0->func_000128C0(0xe8);
            if (node) {
                node->func_00060810(key);
            }
        }
        node = (Object_000607B0 *)data_0022FCE0->func_000128C0(0xe8);
        if (node) {
            key = node->func_000651E0(0x57, &point, 0);
        }
        owner->func_000C5B10(0x45, &point);
    } else if (hits == 2) {
        if (key >= 0) {
            node = (Object_000607B0 *)data_0022FCE0->func_000128C0(0xe8);
            if (node) {
                node->func_00060810(key);
            }
        }
        node = (Object_000607B0 *)data_0022FCE0->func_000128C0(0xe8);
        if (node) {
            key = node->func_000651E0(0x58, &point, 0);
        }
        owner->func_000C5B10(0x46, &point);
    }
    return 1;
}
