extern "C" void *memset(void *destination, int value, unsigned int size);

struct Vector3 {
    float x;
    float y;
    float z;
};

struct Object_00066980 {
    float func_00066950();
};

extern Object_00066980 data_00251F28;

void __fastcall func_0014C410(Vector3 *out, const Vector3 *in);
float __fastcall func_0014C460(Vector3 *out, const Vector3 *in);
void __fastcall func_0014C5C0(Vector3 *out, const Vector3 *in, float scale);
void __fastcall func_0014C730(Vector3 *target, Vector3 *direction, float scale);
float func_0014C7F0(float value);
float __fastcall func_0014C800(const Vector3 *a, const Vector3 *b);

struct Motion_00085F80 {
    float speed;
    float lift;
    float fall;
    int unknown_0c;
    float bounce;
};

struct Hit_000856D0 {
    char unknown_00[0x24];
    unsigned int flags0;
    char unknown_28[4];
    Vector3 point0;
    char unknown_38[0x10];
    union {
        Vector3 normal0;
        struct {
            unsigned int flags1;
            char unknown_4c[4];
            Vector3 point1;
            char unknown_5c[0x10];
            Vector3 normal1;
        };
    };
};

struct Object_00086060 {
    char unknown_000[0x44];
    int state;
    Vector3 first;
    Vector3 second;
    char unknown_060[0xc];
    Vector3 direction;
    Vector3 velocity;
    float speed;
    float lift;
    float unknown_08c;
    int unknown_090;
    char unknown_094[4];
    int unknown_098;
    unsigned int flags;
    char unknown_0a0[4];
    Motion_00085F80 *motion;

    void func_000850C0(int newState, Vector3 *position, Vector3 *dir, Vector3 *start, int value);
    void func_000856D0(Hit_000856D0 *hit, int kind);
};

extern void (Object_00086060::*data_0020D9C8[])();

inline void Object_00086060::func_000850C0(int newState, Vector3 *position, Vector3 *dir, Vector3 *start, int value)
{
    this->state = newState;
    if (start) {
        first = *start;
    } else {
        first = *position;
    }
    second = *position;
    unknown_098 = value;
    unknown_090 = 0;
    flags |= 0x20;
    if (dir) {
        this->direction = *dir;
        this->direction.y = 0.0f;
        if (func_0014C460(&this->direction, &this->direction) <= 0.0f) {
            this->direction.z = 0.0f;
            this->direction.x = 0.0f;
            flags |= 2;
        }
    }
    memset(&velocity, 0, sizeof(velocity));
    unknown_08c = 0.0f;
    (this->*data_0020D9C8[this->state])();
}

// Handles a bounce/collision response for Object_00086060: offsets position (+0x54) along the hit normal by 3.6,
// reflects and damps velocity using motion->bounce (+0x10), zeroes small speeds, and transitions to state 0 when at rest.
void Object_00086060::func_000856D0(Hit_000856D0 *hit, int kind)
{
    int nonWall = 1;
    Vector3 up;
    up.x = 0.0f;
    up.y = 1.0f;
    up.z = 0.0f;
    Vector3 normal;
    if (kind) {
        second = hit->point0;
        func_0014C730(&second, &hit->normal0, 3.6f);
        normal = hit->normal0;
        if (hit->flags0 & 0x200) {
            nonWall = 0;
            if (func_0014C800(&up, &normal) >= 0.999f) {
                normal.x += data_00251F28.func_00066950() * 0.1f;
                normal.z += data_00251F28.func_00066950() * 0.1f;
                func_0014C410(&normal, &normal);
            }
        }
    } else {
        second = hit->point1;
        func_0014C730(&second, &hit->normal1, 3.6f);
        normal = hit->normal1;
        if (hit->flags1 & 0x200) {
            nonWall = 0;
            if (func_0014C800(&up, &normal) >= 0.999f) {
                normal.x += data_00251F28.func_00066950() * 0.1f;
                normal.z += data_00251F28.func_00066950() * 0.1f;
                func_0014C410(&normal, &normal);
            }
        }
    }

    Vector3 vel = direction;
    vel.x *= speed;
    vel.y = lift;
    vel.z *= speed;
    float newSpeed = func_0014C460(&vel, &vel) * motion->bounce;
    if (newSpeed < 0.46296296f) {
        if (!nonWall || func_0014C800(&up, &normal) < 0.7f) {
            newSpeed = 0.46296296f;
        }
    }

    velocity.x = vel.x;
    velocity.y = vel.y;
    velocity.z = vel.z;
    unknown_08c = motion->bounce * unknown_08c;
    func_0014C730(&vel, &normal, func_0014C800(&vel, &normal) * -2.0f);
    func_0014C5C0(&vel, &vel, newSpeed);
    lift = vel.y;
    vel.y = 0.0f;
    speed = func_0014C460(&direction, &vel);
    if (speed < 0.09259259f) {
        speed = 0.0f;
        memset(&direction, 0, sizeof(direction));
    }
    if (speed == 0.0f && func_0014C7F0(lift) < 0.18518518f) {
        lift = 0.0f;
    }
    if (speed == 0.0f && lift == 0.0f) {
        func_000850C0(0, &second, 0, 0, -1);
    }
}
