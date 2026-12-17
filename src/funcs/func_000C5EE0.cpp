struct Vector3 {
    float x;
    float y;
    float z;
};

// A segment on the ground: its two ends (only x and z are read).
struct Segment_000C5EE0 {
    Vector3 from;
    Vector3 to;
};

float func_0014C7F0(float value);

// The owner at 0x4 of the Object_000CC600 family; func_000C5EE0 is called only by func_000C62B0 and func_000C6460,
// both of which keep `this` in ecx across the call (member function that does not read `this`).
struct Object_000C5B50 {
    int func_000C5EE0(Vector3 *out, Segment_000C5EE0 *a, Segment_000C5EE0 *b);
};

// Where the lines through two segments cross, seen from above (x, z). Each line is z = slope * x + offset; an
// upright line (no x travel) has slope 0 and fixes the crossing's x at its start. 0 when the slopes match
// (func_0014C7F0 of both equal), otherwise 1 with the crossing in out->x and out->z.
int Object_000C5B50::func_000C5EE0(Vector3 *out, Segment_000C5EE0 *a, Segment_000C5EE0 *b)
{
    float slopeB;
    float slopeA;
    float runA = a->to.x - a->from.x;
    if (runA == 0.0f) {
        slopeA = 0.0f;
        out->x = a->from.x;
    } else {
        slopeA = (a->to.z - a->from.z) / runA;
    }
    float runB = b->to.x - b->from.x;
    if (runB == 0.0f) {
        slopeB = 0.0f;
        out->x = b->from.x;
    } else {
        slopeB = (b->to.z - b->from.z) / runB;
    }
    if (func_0014C7F0(slopeA) == func_0014C7F0(slopeB)) {
        return 0;
    }
    if (runA == 0.0f) {
        out->z = slopeB * out->x + (b->from.z - slopeB * b->from.x);
        return 1;
    }
    if (runB == 0.0f) {
        out->z = slopeA * out->x + (a->from.z - slopeA * a->from.x);
        return 1;
    }
    if (slopeA != 0.0f && slopeB != 0.0f) {
        float offsetA = a->from.z - slopeA * a->from.x;
        float offsetB = b->from.z - slopeB * b->from.x;
        out->x = (offsetB - offsetA) / (slopeA - slopeB);
        out->z = out->x * slopeA + offsetA;
    } else if (slopeA == 0.0f) {
        float offsetB = b->from.z - slopeB * b->from.x;
        out->z = a->from.z;
        out->x = (out->z - offsetB) / slopeB;
    } else {
        float offsetA = a->from.z - slopeA * a->from.x;
        out->z = b->from.z;
        out->x = (out->z - offsetA) / slopeA;
    }
    return 1;
}
