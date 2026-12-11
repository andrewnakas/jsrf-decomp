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

struct Motion_0005F060;

int func_0005E030(Motion_0005F060 *motion, float *time, float speed, int loop);

struct Game {
    void *func_000128C0(int id);
};

extern Game *data_0022FCE0;

struct Object_000607B0 {
    int func_000651E0(int kind, void *position, Vector3 *direction);
};

struct Object_000C1270 {
    char unknown_00[0x7c];
    Vector3 position;
    char unknown_88[0x18];
    Vector3 point_a0;
};

extern Object_000C1270 *data_00257CE4;

struct Object_00157F10 {
    void func_000C1300(Angles_000C1300 *angles, Vector3 *direction);
};

extern Object_00157F10 *data_00257CE8;

struct Object_00047470 {
    virtual ~Object_00047470();

    void func_00047970(void *data, int argument);
    void func_000480C0(unsigned int index);
};

struct Holder_000EDC30 {
    char unknown_00[4];
    Object_00047470 *model;
};

struct Limit_000F02F0 {
    int count;
    int unknown_04;
    float range;
    int unknown_0c;
    int interval;
};

struct Object_000C5B50 {
    char unknown_00[0x44];
    Vector3 position;
    char unknown_50[0x54];
    unsigned int flags;

    void func_000C5B50(int *handle);
    int func_000C5B70(int handle);
};

void func_000C5670(void *parent, Vector3 *position, Vector3 *direction, int kind);
float __fastcall func_0014C460(Vector3 *out, const Vector3 *in);
void __fastcall func_0014C4C0(Vector3 *out, const Vector3 *from, const Vector3 *to);
void __fastcall func_0014C500(Vector3 *vector, const Vector3 *other);
float __fastcall func_0014C800(const Vector3 *a, const Vector3 *b);
void __fastcall func_001BA9C0();
void __fastcall func_001BAA50();
void __fastcall func_001BAAA0(float *position);
void __fastcall func_001BAB20(Vector3 *out, const Vector3 *in);
void __fastcall func_001BB2E0(int angle);
void __fastcall func_001BB330(int angle);
void __fastcall func_001BB380(int angle);

extern Vector3 data_0021A8B8;
extern Vector3 data_0021A8C4;

// The class of func_000EDC30; this is a handler of its table at 0x21A900.
struct Object_000EDC30 {
    char unknown_000[4];
    Object_000C5B50 *owner;
    char unknown_008[0xcc];
    Limit_000F02F0 *limit;
    int shots;
    int state;
    char unknown_0e0[0x10];
    int count;
    Holder_000EDC30 *holder;
    char unknown_0f8[0x284];
    Vector3 point;
    Angles_000C1300 angles;
    Motion_0005F060 *motion;
    float time;
    char unknown_39c[0x24];
    int handles[2];

    void func_000EF7C0(int shown);
    void func_000F0310();
};

// A handler of the table at 0x21A900: while the target at data_00257CE4 is within range and in front (cosine > 0.7),
// counts down and fires from part 0xf of the posed model (func_000C5670 and effect 0x1d on node 0xe8).
void Object_000EDC30::func_000F0310()
{
    if (owner->flags & 0x1000000) {
        func_0005E030(motion, &time, 0.5f, 1);
        func_000EF7C0(1);
    } else {
        if (owner->func_000C5B70(handles[0])) {
            owner->func_000C5B50(&handles[0]);
        }
        if (owner->func_000C5B70(handles[1])) {
            owner->func_000C5B50(&handles[1]);
        }
    }

    if (!(owner->flags & 0x2000)) {
        Vector3 offset;
        func_0014C4C0(&offset, &data_00257CE4->position, &owner->position);
        float dist = func_0014C460(&offset, &offset);
        if (dist < limit->range) {
            Vector3 facing;
            Angles_000C1300 dirAngles;
            dirAngles.x = 0;
            dirAngles.y = angles.y;
            dirAngles.z = 0;
            data_00257CE8->func_000C1300(&dirAngles, &facing);
            if (func_0014C800(&offset, &facing) > 0.7f) {
                if (--count <= 0) {
                    count = limit->interval;
                    owner->flags |= 0x1000000;
                    Vector3 target = data_00257CE4->point_a0;
                    func_001BA9C0();
                    func_001BAAA0(&point.x);
                    func_001BB330(angles.y + 0x8000);
                    func_001BB2E0(angles.x);
                    func_001BB380(angles.z);
                    holder->model->func_00047970(motion, *(int *)&time);
                    holder->model->func_000480C0(0xf);
                    Vector3 muzzle;
                    func_001BAB20(&muzzle, &data_0021A8B8);
                    func_001BAA50();
                    target.y += 5.0f;
                    func_0014C500(&target, &muzzle);
                    func_000C5670(0, &muzzle, &target, 0);
                    Object_000607B0 *effects = (Object_000607B0 *)data_0022FCE0->func_000128C0(0xe8);
                    if (effects) {
                        func_001BAB20(&target, &data_0021A8C4);
                        func_0014C500(&target, &muzzle);
                        effects->func_000651E0(0x1d, &muzzle, &target);
                    }
                    if (--shots == 0) {
                        state = 8;
                        count = limit->count;
                    }
                }
            }
        } else {
            state = 8;
            count = limit->count;
        }
    } else {
        state = 8;
        count = 0x7fffffff;
    }
}
