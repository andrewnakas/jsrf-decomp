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

struct Object_00157F10 {
    void func_000C1300(Angles_000C1300 *angles, Vector3 *direction);
    void func_000C1530(Vector3 *direction, Angles_000C1300 *angles, int flag);
    void func_000C1F20(Angles_000C1300 *angles, Vector3 *direction, int step);
};

extern Object_00157F10 *data_00257CE8;

// The owner at 0x4: angles at 0x50, speed at 0x5c, rise at 0x60, flags at 0xa4 and the next point at 0xa8.
struct Object_000C5B50 {
    char unknown_00[0x44];
    Vector3 position;
    Angles_000C1300 angles;
    float speed;
    float rise;
    int box;
    char unknown_68[0x3c];
    unsigned int flags;
    Vector3 *next;
    char unknown_ac[0x34];
    Object_000C5B50 *leader;
};

struct Limits_000CC020 {
    char unknown_00[4];
    float limit;
    float maximum;
    char unknown_0c[8];
    float brake;
    char unknown_18[8];
    float leaderDistance;
    float playerDistance;
    float farHold;
    float nearHold;
    char unknown_30[0x1c];
    int step;
};

// The base with a pure slot 0 (table 0x1CE304, destructor func_000E7EB0).
struct Object_000CC600 {
    virtual void func_000CD1E0() = 0;
    virtual void func_00011C90();
    virtual void func_00011C80(int argument);
    virtual void func_00011C80_1(int argument);
    virtual ~Object_000CC600();
};

// The class whose table is at 0x1CE320 (constructor func_000CC620, destructor func_000CC680).
struct Object_000CCE00 : Object_000CC600 {
    virtual void func_000CD1E0();
    virtual void func_00011C90();
    virtual ~Object_000CCE00();
    virtual void func_000CBCD0();
    virtual void func_000CBD90();
    virtual void func_000CBE60();
    virtual void func_000CBF20();
    virtual void func_000CC910();
    virtual void func_000CD060();
    virtual void func_000CD140();
    virtual void func_000CD1A0();
    virtual void func_000CBF90();
    virtual void func_000CBFC0();
    virtual void func_000CCA40();
    virtual void func_000CC020();

    void func_000CC4B0(float value);
    float func_000CCAE0();

    Object_000C5B50 *owner;
    char unknown_08[0xc];
    Vector3 position;
    char unknown_20[0x10];
    Limits_000CC020 *limits;
    Vector3 target;
    char unknown_40[0x10];
    Vector3 direction;
    float hold;
    Vector3 previous;
};

struct Object_000C1270 { char unknown_00[0xb4]; float speed; };
extern Object_000C1270 *data_00257CE4;
struct Object_000BFF60 { int func_000BFF80(Vector3 *); };
extern Object_000BFF60 *data_00257CE0;
float func_0014C820(float);
float func_0014C7F0(float);

// Advances toward the target with a distance-dependent speed and heading.
float Object_000CCE00::func_000CCAE0()
{
    Vector3 *next = owner->next;
    float *speed = &owner->speed;
    Vector3 delta;
    delta.x = next->x - position.x;
    delta.y = 0.0f;
    delta.z = next->z - position.z;
    float squared = delta.z * delta.z + delta.x * delta.x;
    float distance = func_0014C820(squared);
    float desired, threshold;
    if (owner->leader) {
        desired = owner->leader->speed;
        threshold = limits->leaderDistance;
    } else {
        desired = func_0014C7F0(data_00257CE4->speed);
        threshold = limits->playerDistance;
    }
    if (distance < threshold) {
        if (distance < hold) {
            hold = limits->nearHold;
            if (desired > limits->maximum) *speed = limits->maximum;
            else *speed = desired;
            if (distance < *speed) *speed = distance;
        } else {
            hold = limits->farHold;
            if (desired < *speed) {
                *speed -= limits->brake;
                if (*speed < desired) *speed = desired;
            }
        }
    } else {
        hold = limits->farHold;
        if (owner->flags & 2) func_000CC4B0(limits->maximum);
        else func_000CC4B0(limits->limit);
    }
    if (*speed < 0.0f) *speed = 0.0f;
    if (owner->flags & 0x200) {
        data_00257CE8->func_000C1530(&target, &owner->angles, 1);
    } else {
        data_00257CE8->func_000C1F20(&owner->angles, &delta, limits->step);
    }
    data_00257CE8->func_000C1300(&owner->angles, &delta);
    Vector3 moved;
    moved.x = delta.x * *speed + position.x;
    moved.y = owner->rise + position.y;
    moved.z = delta.z * *speed + position.z;
    int box = data_00257CE0->func_000BFF80(&moved);
    if (box < 0) return -1.0f;
    previous = owner->position;
    owner->box = box;
    position = moved;
    direction = delta;
    return distance - *speed;
}
