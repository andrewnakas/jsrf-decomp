struct Vector3 {
    float x;
    float y;
    float z;
};

float __fastcall func_0014C6B0(const Vector3 *vector);
int func_0014C7D0(float x, float z);
float func_0014C7F0(float value);

struct Object_000ACFB0 {
    char unknown_000[0x1a4];
    float speedFactor;
    char unknown_1a8[8];
    unsigned int flags_1b0;
    int unknown_1b4;
    int segment;
    float time;
    float length;
    float span;
    char unknown_1c8[0x18];
    Vector3 position;
    int pitch;
    int yaw;
    char unknown_1f4[0x14];
    int steerAngle;
    char unknown_20c[0xc];
    int roll;
};

struct Object_000B45A0 {
    char unknown_00[0x48];
    Vector3 origin;

    void func_000B45A0(int index, float time, Vector3 *out);
    void func_000B46E0(Object_000ACFB0 *object);
};

// Positions and orients a follower Object_000ACFB0 along its spline segment: samples rear and front points
// (adjusting span at 0x1c4 by +/-0.2 toward length at 0x1c0), sets midpoint position + origin, computes yaw/pitch,
// updates banking roll (0x218) and lookahead steering angle (0x208) at 3*span ahead.
void Object_000B45A0::func_000B46E0(Object_000ACFB0 *object)
{
    Vector3 rear;
    Vector3 front;
    Vector3 delta;
    float dy;

    func_000B45A0(object->segment, object->time, &rear);
    if (object->span == 0.0f) {
        object->span = 1.0f;
    }
    // FAKEMATCH: the volatile read of time steers the fadd operand order: retail loads time and adds span
    // (fld [esi+0x1bc]; fadd [esi+0x1c4] at 0xB4723 and 0xB4813); the plain sum loads span first. The
    // +0.2 arm and the 3*span sum already match retail without it.
    func_000B45A0(object->segment, *(volatile float *)&object->time + object->span, &front);
    delta.x = front.x - rear.x;
    dy = front.y - rear.y;
    delta.y = dy;
    delta.z = front.z - rear.z;
    float dist = func_0014C6B0(&delta);
    if (dist < object->length) {
        object->span += 0.2f;
        func_000B45A0(object->segment, object->time + object->span, &front);
        delta.x = front.x - rear.x;
        dy = front.y - rear.y;
        delta.y = dy;
        delta.z = front.z - rear.z;
        func_0014C6B0(&delta);
    } else if (func_0014C7F0(dist - object->length) >= 1.0f && dist > object->length) {
        object->span -= 0.2f;
        if (object->span < 0.0f) {
            object->span = 0.0f;
        }
        // FAKEMATCH: same steer as above (retail fld time / fadd span at 0xB4813).
        func_000B45A0(object->segment, *(volatile float *)&object->time + object->span, &front);
        delta.x = front.x - rear.x;
        dy = front.y - rear.y;
        delta.y = dy;
        delta.z = front.z - rear.z;
        func_0014C6B0(&delta);
    }

    int prevYaw = object->yaw;
    object->position.x = (rear.x + front.x) * 0.5f;
    object->position.y = (rear.y + front.y) * 0.5f;
    object->position.z = (rear.z + front.z) * 0.5f;
    object->yaw = func_0014C7D0((delta.x * -1.0f), delta.z * -1.0f);
    if (front.y != rear.y) {
        object->pitch = func_0014C7D0(dy, object->length);
    }
    if (object->flags_1b0 & 0x4000000) {
        prevYaw = object->yaw;
    }
    if (prevYaw == object->yaw) {
        if (object->roll > 0) {
            object->roll -= (int)(object->speedFactor * (65536.0f / 360.0f));
            if (object->roll <= 0) {
                object->roll = 0;
            }
        } else if (object->roll < 0) {
            object->roll -= (int)(object->speedFactor * (-65536.0f / 360.0f));
            if (object->roll >= 0) {
                object->roll = 0;
            }
        }
    } else {
        float deg = (float)(prevYaw - object->yaw) * (360.0f / 65536.0f);
        object->roll += (int)((deg / 120.0f) * (object->speedFactor * 0.75f) * (65536.0f / 360.0f));
    }

    func_000B45A0(object->segment, object->time + object->span * 3.0f, &front);
    delta.x = front.x - object->position.x;
    delta.y = front.y - object->position.y;
    delta.z = front.z - object->position.z;
    object->steerAngle = func_0014C7D0(delta.x * -1.0f, delta.z * -1.0f) - object->yaw;
    object->position.x += origin.x;
    object->position.y += origin.y;
    object->position.z += origin.z;
}
