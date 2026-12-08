struct Data_000C2700;

struct Vector3 {
    float x;
    float y;
    float z;
};

// Three angles (x, y, z).
struct Angles_000C1300 {
    int x;
    int y;
    int z;
};

// The object at data_00257CE8 (func_00157F10 is the engine's).
struct Object_00157F10 {
    void func_000C1300(Angles_000C1300 *angles, Vector3 *point);
};

extern Object_00157F10 *data_00257CE8;

// A motion: its length in steps at 2.
struct Motion_000C31B0 {
    short unknown_00;
    short length;
};

// What 0x78 points at: a flag byte at 2.
struct Step_000C31B0 {
    char unknown_00[2];
    char last;
};

// The motion ids at 0xc4 and 0xc8 of data_00257CEC.
struct Motions_000C31B0 {
    Motion_000C31B0 *ids[0x27];
};

// The object at data_00257CEC.
struct Object_000C3BE0 {
    char unknown_00[0xc4];
    Motions_000C31B0 *extra;
    Motions_000C31B0 *motions;
};

extern Object_000C3BE0 *data_00257CEC;

// The base whose table is at 0x1CDCF8 (constructor func_000C2420, destructor func_000C2470); slot 9 is the
// destructor.
struct Object_000C2420 {
    Object_000C2420(Data_000C2700 *data);
    virtual void func_000C2630();
    virtual void func_000C2700();
    virtual void func_000C3800();
    virtual void func_000C30C0();
    virtual void func_000C3100();
    virtual void func_000C3140();
    virtual void func_000C31B0();
    virtual void func_000C3350();
    virtual void func_000C33C0();
    virtual ~Object_000C2420();
    virtual void func_000C2480();
    virtual void func_000C36F0();
    virtual void func_000C2FE0();
    virtual void func_000C2500();
    virtual void func_000C2560();
    virtual void func_000C25D0();
    virtual int func_000C2AA0();

    char unknown_04[0xc];
    Vector3 position;
    Angles_000C1300 angles;
    float speed;
    float lift;
    unsigned int flags;
    unsigned int state;
    char unknown_38[8];
    int heading;
    char unknown_44[0xc];
    Vector3 direction;
    char unknown_5c[4];
    unsigned int area;
    unsigned int kind;
    char unknown_68[0xc];
    float limit;
    Step_000C31B0 *step;
    Motion_000C31B0 *motion;
    float time;

    void func_000C2730();

    // The steps of func_000C2EF0, inlined: advances the time by half a frame and starts it over at the motion's
    // end.
    void Advance(Motion_000C31B0 *motion, float *time)
    {
        *time += 0.5f;
        if (*time >= motion->length) {
            *time = 0;
        }
    }
};

// Slot 6: without bit 0 of 0x30 the state is 0. Otherwise it moves along the angles' direction (func_000C1300) by
// the speed and rises by the lift, and the motion time runs on by a half step (back to 0 at the motion's length).
// Kind 3 at time 23, other kinds past the limit at 0x74, stop: the heading becomes the target, speed and time 0,
// and the next motion (with state 8, or 7 for a step whose flag at 2 is set) is taken; areas 0x28..0x2f stop at
// time 17 with their own motion. Then func_000C2730.
void Object_000C2420::func_000C31B0()
{
    if (!(flags & 1)) {
        state = 0;
        return;
    }
    data_00257CE8->func_000C1300(&angles, &direction);
    position.x += direction.x * speed;
    position.y += lift;
    position.z += direction.z * speed;
    Advance(motion, &time);
    if (kind == 3) {
        if (time >= 23.0f) {
            speed = 0;
            time = 0;
            angles.y = heading;
            motion = data_00257CEC->motions->ids[11];
            state = 8;
        }
    } else if (time >= limit) {
        angles.y = heading;
        speed = 0;
        time = 0;
        if (step->last != 0) {
            motion = data_00257CEC->motions->ids[0];
            state = 7;
        } else {
            motion = data_00257CEC->motions->ids[2];
            state = 8;
        }
    }
    if (area == 0x2c || area == 0x2d || area == 0x2e || area == 0x2f) {
        if (time >= 17.0f) {
            speed = 0;
            angles.y = heading;
            motion = data_00257CEC->extra->ids[0x26];
            time = 0;
            state = 8;
        }
    } else if (area == 0x28 || area == 0x29 || area == 0x2a || area == 0x2b) {
        if (time >= 17.0f) {
            speed = 0;
            angles.y = heading;
            motion = data_00257CEC->extra->ids[0x24];
            time = 0;
            state = 8;
        }
    }
    func_000C2730();
}
