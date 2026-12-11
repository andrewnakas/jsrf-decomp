/* fuzzy: 96.4 */
struct Vector3 {
    float x;
    float y;
    float z;
};

struct Box_000C62B0 {
    Vector3 min;
    Vector3 max;
};

// A way from one point to another.
struct Segment_000C62B0 {
    Vector3 from;
    Vector3 to;
};

struct Object_000C1270 {
    char unknown_00[0x88];
    Vector3 point_88;
};

extern Object_000C1270 *data_00257CE4;

int __stdcall func_000C5EE0(Vector3 *crossing, Segment_000C62B0 *segment, Box_000C62B0 *box);
void __fastcall func_0014C3B0(Vector3 *out, const Vector3 *a, const Vector3 *b);

// The owner at 0x4 of the Object_000CC600 family.
struct Object_000C5B50 {
    char unknown_00[0xcc];
    Box_000C62B0 *box;

    int func_000C6460(Vector3 *point);
};

// Kind 3's test (data_00216220): kind 2's test (func_000C62B0), and the way must also cross the box's diagonal from
// the left: the cross product (func_0014C3B0) of the diagonal and the way, both flat (y = 0), must not point down.
int Object_000C5B50::func_000C6460(Vector3 *point)
{
    Vector3 crossing;
    Vector3 way;
    Vector3 edge;
    Vector3 cross;
    Segment_000C62B0 segment;
    segment.from = data_00257CE4->point_88;
    segment.to = *point;
    Box_000C62B0 *area = box;
    if (!func_000C5EE0(&crossing, &segment, area)) {
        return 0;
    }
    if (area->min.x < area->max.x) {
        if (crossing.x < area->min.x || area->max.x < crossing.x) {
            return 0;
        }
    } else {
        if (crossing.x < area->max.x || area->min.x < crossing.x) {
            return 0;
        }
    }
    if (area->min.z < area->max.z) {
        if (crossing.z < area->min.z || area->max.z < crossing.z) {
            return 0;
        }
    } else {
        if (crossing.z < area->max.z || area->min.z < crossing.z) {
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
    edge.x = area->max.x - area->min.x;
    edge.y = 0.0f;
    edge.z = area->max.z - area->min.z;
    way.x = segment.to.x - segment.from.x;
    way.y = 0.0f;
    way.z = segment.to.z - segment.from.z;
    func_0014C3B0(&cross, &edge, &way);
    if (cross.y >= 0.0f) {
        return 1;
    }
    return 0;
}
