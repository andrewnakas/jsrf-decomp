struct Vector3 {
    float x;
    float y;
    float z;
};

struct Motion_0005F060;

int func_0005E030(Motion_0005F060 *motion, float *time, float speed, int loop);

struct Object_000C5B50 {
    char unknown_00[0x44];
    Vector3 position;
    char unknown_50[0xc];
    float speed;
    char unknown_60[0x10];
    float distance;
    char unknown_74[0x30];
    unsigned int flags;

    int func_000C5B10(int message, void *data);
    void func_000C5B40(int id, void *position);
    void func_000C5B50(int *handle);
    int func_000C5B70(int handle);
};

// The state machine whose table is at 0x1CF02C (constructor func_000F1820).
struct Object_000F1820 {
    void *vtable;
    Object_000C5B50 *owner;
    char unknown_008[0x7c];
    Motion_0005F060 **motions;
    char unknown_088[0x28];
    float motionTime;
    char unknown_0b4[0xec];
    int soundRun;
    int soundStart;
    int soundIdle;

    void func_000F1480();
};

// Adjusts the owner's speed toward a target chosen from its flags and distance at 0x70, keeps the run/start/idle
// sound handles (0x1a0-0x1a8) updated, and steps motion 0 at 0.36 * speed.
void Object_000F1820::func_000F1480()
{
    float target;
    float accel;
    int running = 1;
    if (owner->flags & 0x1000000) {
        if (owner->distance < 250.0f) {
            target = 3.2407408f;
            accel = 0.008333334f;
        } else {
            owner->flags &= ~0x1000000;
            target = 2.2685184f;
            accel = 0.013888889f;
        }
    } else if (owner->distance > 300.0f) {
        target = 0.0f;
        accel = 0.013888889f;
        running = 0;
    } else {
        if (owner->flags & 0x2000000) {
            target = 1.8518518f;
        } else {
            target = 2.2685184f;
        }
        accel = 0.013888889f;
    }

    if (running) {
        owner->func_000C5B50(&soundIdle);
        if (owner->speed > 0.46296296f) {
            owner->func_000C5B50(&soundStart);
            if (owner->func_000C5B70(soundRun)) {
                owner->func_000C5B40(soundRun, &owner->position);
            } else {
                soundRun = owner->func_000C5B10(0x37, &owner->position);
            }
        } else if (owner->speed == 0.0f) {
            soundStart = owner->func_000C5B10(0x38, &owner->position);
        } else if (owner->func_000C5B70(soundStart)) {
            owner->func_000C5B40(soundStart, &owner->position);
        } else if (owner->func_000C5B70(soundRun)) {
            owner->func_000C5B40(soundRun, &owner->position);
        } else {
            soundRun = owner->func_000C5B10(0x37, &owner->position);
        }
    } else {
        owner->func_000C5B50(&soundStart);
        if (owner->func_000C5B70(soundIdle)) {
            owner->func_000C5B40(soundIdle, &owner->position);
        } else {
            soundIdle = owner->func_000C5B10(0x39, &owner->position);
        }
    }

    if (owner->speed < target) {
        owner->speed += accel;
        if (owner->speed > target) {
            owner->speed = target;
        }
    } else if (owner->speed > target) {
        owner->speed -= 0.027777778f;
        if (owner->speed < target) {
            owner->speed = target;
        }
    }
    func_0005E030(motions[0], &motionTime, owner->speed * 0.36f, 0);
}
