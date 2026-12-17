struct Vector3 {
    float x;
    float y;
    float z;
};

struct Segment_000C5EE0 {
    Vector3 from;
    Vector3 to;
};

struct Object_000C1270 {
    char unknown_00[0x88];
    Vector3 point_88;
};

extern Object_000C1270 *data_00257CE4;

float func_0014C7F0(float value);
void __fastcall func_0014C3B0(Vector3 *out, const Vector3 *a, const Vector3 *b);

struct Object_000C5B50 {
    char unknown_00[0xcc];
    Segment_000C5EE0 *box;

    int func_000C5EE0(Vector3 *out, Segment_000C5EE0 *a, Segment_000C5EE0 *b);
    int func_000C6460(Vector3 *point);
};

// Returns 1 if the 2D (x, z) segment from data_00257CE4->point_88 to *point crosses `box` with non-negative cross.y.
int Object_000C5B50::func_000C6460(Vector3 *point)
{
    Vector3 crossing;
    Vector3 way;
    Vector3 edge;
    Vector3 cross;
    Segment_000C5EE0 segment;
    segment.from = data_00257CE4->point_88;
    segment.to = *point;
    Segment_000C5EE0 *area = box;
    if (!func_000C5EE0(&crossing, &segment, area)) {
        return 0;
    }
    if (area->from.x < area->to.x) {
        if (crossing.x < area->from.x || area->to.x < crossing.x) {
            return 0;
        }
    } else {
        if (crossing.x < area->to.x || area->from.x < crossing.x) {
            return 0;
        }
    }
    if (area->from.z < area->to.z) {
        if (crossing.z < area->from.z || area->to.z < crossing.z) {
            return 0;
        }
    } else {
        if (crossing.z < area->to.z || area->from.z < crossing.z) {
            return 0;
        }
    }
    if (segment.from.x < segment.to.x) {
        if (crossing.x < segment.from.x || segment.to.x < crossing.x) {
            return 0;
        }
    } else {
        if (crossing.x < segment.to.x || segment.from.x < crossing.x) {
            return 0;
        }
    }
    if (segment.from.z < segment.to.z) {
        if (crossing.z < segment.from.z || segment.to.z < crossing.z) {
            return 0;
        }
    } else {
        if (crossing.z < segment.to.z || segment.from.z < crossing.z) {
            return 0;
        }
    }
    edge.x = area->to.x - area->from.x;
    edge.y = 0.0f;
    edge.z = area->to.z - area->from.z;
    way.x = segment.to.x - segment.from.x;
    way.y = 0.0f;
    way.z = segment.to.z - segment.from.z;
    func_0014C3B0(&cross, &edge, &way);
    if (cross.y >= 0.0f) {
        return 1;
    }
    return 0;
}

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
