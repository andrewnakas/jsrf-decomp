struct Vector3 { float x, y, z; };
struct Angles_000C1300 { int x, y, z; };
struct Object_000C1440 {
    int func_000C1440(int current, int target);
    int func_000C1450(int current, int target, int step);
};
struct Object_00157F10 : Object_000C1440 {
    void func_000C1300(Angles_000C1300 *, Vector3 *);
    void func_000C1530(Vector3 *, Angles_000C1300 *, int);
    void func_000C1F20(Angles_000C1300 *, Vector3 *, int);
};
extern Object_00157F10 *data_00257CE8;
struct Object_000C1270 { char unknown_00[0x7c]; Vector3 point; };
extern Object_000C1270 *data_00257CE4;
float func_0014C820(float);
float __fastcall func_0014C530(const Vector3 *, const Vector3 *);
unsigned int func_0014C690(float);
int func_0014C7D0(float, float);
int __fastcall func_0014C840(int, int);
struct Object_000C5B50 {
    char unknown_00[0x5c]; float speed;
    char unknown_60[0x44]; unsigned int flags;
};
struct Info_000C7910 {
    char unknown_00[4]; float top, alternate, extra, rise, fall;
    char unknown_18[4]; float nearDistance, distance;
    char unknown_24[4]; float wait, closeWait;
    char unknown_30[0x1c]; int turn, step;
};
struct Speed_000C7910 {
    char unknown_00[4]; Object_000C5B50 *owner;
    char unknown_08[0x28]; Info_000C7910 *info;
};
struct Object_000C7910 {
    char unknown_00[0x48]; Vector3 position; Angles_000C1300 angles;
    float speed, rise;
    char unknown_68[0x28]; unsigned int flags;
    char unknown_94[0x10]; Vector3 target;
    char unknown_b0[0x14]; Vector3 direction; Vector3 moved;
    char unknown_dc[0x20]; Vector3 surface;
    char unknown_108[0x44]; float wait; int turn, timer; Vector3 previous; int side;
    char unknown_168[0x24c]; Speed_000C7910 *params;
    float func_000CA2F0();
    void func_000C9E40(float);
};

inline void groundOffset(Vector3 *out, const Vector3 *to, const Vector3 *from)
{
    out->x = to->x - from->x;
    out->y = 0;
    out->z = to->z - from->z;
}

// Takes `by` off a value and stops at zero.
inline void drop(float &value, const float &by)
{
    value -= by;
    if (value < 0.0f)
        value = 0.0f;
}

// Moves a point along `way` by `speed` and up by `rise`.
inline void advance(Vector3 &at, const Vector3 &way, const float &speed, const float &rise)
{
    at.x = way.x * speed + at.x;
    at.y = rise + at.y;
    at.z = way.z * speed + at.z;
}

// Advances toward the target, choosing speed and steering from the behaviour's tuning.
float Object_000C7910::func_000CA2F0()
{
    float distance;
    Vector3 way;
    Angles_000C1300 turned;
    flags &= ~0x40;
    groundOffset(&way, &target, &moved);
    distance = way.x * way.x + way.z * way.z;
    distance = func_0014C820(distance);
    if (distance < params->info->distance) {
        float ownerSpeed = params->owner->speed;
        if (distance < wait) {
            float &timer = wait;
            timer = params->info->closeWait;
            speed = ownerSpeed;
            distance -= 1.0f;
            if (distance < 0.0f) distance = 0.0f;
            if (distance < ownerSpeed) speed = distance;
            groundOffset(&way, &data_00257CE4->point, &moved);
        } else {
            wait = params->info->wait;
            float &current = speed;
            if (ownerSpeed < current) {
                drop(current, params->info->fall);
            } else if (current == 0.0f) {
                groundOffset(&way, &data_00257CE4->point, &moved);
            }
        }
    } else if (!(flags & 0x80)) {
        wait = params->info->wait;
        float desired;
        if (params->owner->flags & 2) desired = params->info->alternate;
        else desired = params->info->top;
        float raised = desired + params->info->extra;
        if (raised < distance - params->info->nearDistance) desired = raised;
        func_000C9E40(desired);
    }
    if (distance < params->info->nearDistance) flags |= 0x40;
    if (timer <= 0) {
        if (flags & 0x200) {
            data_00257CE8->func_000C1F20(&turned, &direction, 0x8000);
            if (func_0014C530(&position, &previous) > 2.0f) {
                data_00257CE8->func_000C1530(&surface, &turned, 1);
            } else {
                data_00257CE8->func_000C1530(&surface, &turned, side);
                side = !side;
            }
            timer = func_0014C690(12.0f);
            previous = position;
        } else {
            turned = angles;
            int heading = func_0014C7D0(way.x, way.z);
            int difference = data_00257CE8->func_000C1440(turned.y, heading);
            int amount = func_0014C840(difference, -difference);
            if (turn > amount) turn = amount;
            else {
                turn = data_00257CE8->func_000C1450(turn, amount, params->info->step);
                if (turn > params->info->turn) turn = params->info->turn;
            }
            turned.y = data_00257CE8->func_000C1450(turned.y, heading, turn);
        }
    } else {
        turned = angles;
        --timer;
    }
    data_00257CE8->func_000C1300(&turned, &way);
    angles.y = turned.y;
    advance(moved, way, speed, rise);
    return distance - speed;
}
