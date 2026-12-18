struct Vector3 {
    float x;
    float y;
    float z;
};

struct Object_000ACFB0 {
    char unknown_000[0x1a4];
    float speed;
    char unknown_1a8[8];
    unsigned int flags;
    char unknown_1b4[4];
    int lane;
    float distance;
    float wheelbase;
    float span;
    char unknown_1c8[0xc];
    float blendFront;
    float blendBack;
    char unknown_1dc[4];
    Vector3 pos;
    int pitch;
    int yaw;
    char unknown_1f4[0x14];
    int steer;
    char unknown_20c[0xc];
    int roll;
};

struct Object_000B45A0 {
    char unknown_00[0x48];
    Vector3 offset;

    void func_000B45A0(int lane, float distance, Vector3 *out);
    void func_000B4A70(Object_000ACFB0 *object);
};

float __fastcall func_0014C6B0(const Vector3 *vector);
float func_0014C7F0(float value);
int func_0014C7D0(float first, float second);

// Samples back and front axle positions interpolated between the object's current lane and the opposite lane,
// adjusts the parametric span toward the object's wheelbase, updates midpoint position, yaw, pitch, roll lean,
// and look-ahead steer angle, and adds the path's world offset.
// `1.0f - t` written in the helper (the compiler keeps it once per blend) and the bracketed first product give
// retail's x87 order: blend value first in each product, the b product first in each sum.
static __forceinline void lerpVec2(float t, Vector3 &out, const Vector3 &b, const Vector3 &a)
{
    out.x = (b.x * t) + (1.0f - t) * a.x;
    out.y = (b.y * t) + (1.0f - t) * a.y;
    out.z = (b.z * t) + (1.0f - t) * a.z;
}

static __forceinline void midVec(Vector3 &out, const Vector3 &a, const Vector3 &b)
{
    out.x = (a.x + b.x) * 0.5f;
    out.y = (a.y + b.y) * 0.5f;
    out.z = (a.z + b.z) * 0.5f;
}

void Object_000B45A0::func_000B4A70(Object_000ACFB0 *object)
{
    Vector3 back;
    Vector3 sample[2];
    Vector3 delta;
    Vector3 front;

    int lane = object->lane;
    int otherLane = lane == 0 ? 1 : 0;
    float tb = object->blendBack;
    if (tb >= 1.0f) {
        tb = 1.0f;
    }

    func_000B45A0(lane, object->distance, &sample[0]);
    func_000B45A0(otherLane, object->distance, &sample[1]);
    lerpVec2(tb, back, sample[1], sample[0]);

    float t = object->blendFront;
    if (t >= 1.0f) {
        t = 1.0f;
    }

    func_000B45A0(lane, object->span + object->distance, &sample[0]);
    func_000B45A0(otherLane, object->span + object->distance, &sample[1]);
    lerpVec2(t, front, sample[1], sample[0]);

    delta.x = front.x - back.x;
    float dy = front.y - back.y;
    delta.y = dy;
    delta.z = front.z - back.z;

    float dist = func_0014C6B0(&delta);
    if (dist < object->wheelbase) {
        object->span += 0.2f;
        func_000B45A0(lane, object->span + object->distance, &sample[0]);
        func_000B45A0(otherLane, object->span + object->distance, &sample[1]);
        lerpVec2(t, front, sample[1], sample[0]);
        delta.x = front.x - back.x;
        dy = front.y - back.y;
        delta.y = dy;
        delta.z = front.z - back.z;
    } else if (func_0014C7F0(dist - object->wheelbase) >= 1.0f && dist > object->wheelbase) {
        object->span -= 0.2f;
        if (object->span < 0.0f) {
            object->span = 0.0f;
        }
        func_000B45A0(lane, object->span + object->distance, &sample[0]);
        func_000B45A0(otherLane, object->span + object->distance, &sample[1]);
        lerpVec2(t, front, sample[1], sample[0]);
        delta.x = front.x - back.x;
        dy = front.y - back.y;
        delta.y = dy;
        delta.z = front.z - back.z;
        func_0014C6B0(&delta);
    }

    int oldYaw = object->yaw;
    midVec(object->pos, back, front);
    object->yaw = func_0014C7D0((delta.x * -1.0f), delta.z * -1.0f);
    if (front.y != back.y) {
        object->pitch = func_0014C7D0(dy, object->wheelbase);
    }

    if (object->flags & 0x4000000) {
        oldYaw = object->yaw;
    }
    if (oldYaw == object->yaw) {
        if (object->roll > 0) {
            object->roll -= (int)(object->speed * (65536.0f / 360.0f));
            if (object->roll <= 0) {
                object->roll = 0;
            }
        } else if (object->roll < 0) {
            object->roll -= (int)(object->speed * (-65536.0f / 360.0f));
            if (object->roll >= 0) {
                object->roll = 0;
            }
        }
    } else {
        float turnDeg = (oldYaw - object->yaw) * (360.0f / 65536.0f);
        object->roll += (int)((turnDeg * (1.0f / 120.0f)) * (object->speed * 0.75f) * (65536.0f / 360.0f));
    }

    func_000B45A0(object->lane, object->span * 3.0f + object->distance, &front);
    delta.x = front.x - object->pos.x;
    delta.y = front.y - object->pos.y;
    delta.z = front.z - object->pos.z;
    object->steer = func_0014C7D0(delta.x * -1.0f, delta.z * -1.0f) - object->yaw;
    object->pos.x = offset.x + object->pos.x;
    object->pos.y = offset.y + object->pos.y;
    object->pos.z = offset.z + object->pos.z;
}
