/* fuzzy: 97.2 */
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

// The owner at 0x4 of the Object_000CC600 family.
struct Object_000C5B50 {
    char unknown_00[0xcc];
    Box_000C62B0 *box;

    int func_000C62B0(Vector3 *point);
};

// Kind 2's test (data_0021621C): true when the way from data_00257CE4's point at 0x88 to the point crosses the box
// at 0xcc (func_000C5EE0) at a place that lies within the box and within the way, on x and on z (either order).
int Object_000C5B50::func_000C62B0(Vector3 *point)
{
    Vector3 crossing;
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
    return 1;
}
