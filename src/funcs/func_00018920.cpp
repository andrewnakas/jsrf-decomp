struct Vector3 {
    float x;
    float y;
    float z;
};

// An axis-aligned box.
struct Box_00017A50 {
    Vector3 low;
    Vector3 high;
};

// A segment (0x30 bytes, func_0014B910): its direction at +0x10.
struct Segment_0014B910 {
    Vector3 start;
    float unknown_0c;
    Vector3 direction;
    float unknown_1c;
    Vector3 end;
    float unknown_2c;
};

struct Segment_0006F8C0 : Segment_0014B910 {
};

// A plane: a point, its distance along the normal, the normal.
struct Plane_0007F030 {
    Vector3 point;
    float distance;
    Vector3 normal;
    float unknown_1c;
};

// A triangle (0x30 bytes, func_0014BE70): its plane, then the rest.
struct Triangle_0014BE70 : Plane_0007F030 {
    char unknown_20[0x10];
};

struct Triangle_0006F8C0 : Triangle_0014BE70 {
};

void func_0014B910(Segment_0014B910 *segment, const Vector3 *start, const Vector3 *end);
void __fastcall func_0014C410(Vector3 *out, const Vector3 *in);
float __fastcall func_0014C800(const Vector3 *a, const Vector3 *b);
float __fastcall func_0014C530(const Vector3 *a, const Vector3 *b);
float __fastcall func_0014BD00(Vector3 *out, const Vector3 *point, const Plane_0007F030 *plane);
int __fastcall func_0014C100(Vector3 *out, const Segment_0006F8C0 *segment, const Triangle_0006F8C0 *triangle);
float __fastcall func_0014B860(Vector3 *closest, const Vector3 *point, const Segment_0006F8C0 *segment);
int __fastcall func_0014B800(const Segment_0006F8C0 *segment, const Vector3 *point);
float func_0014C7F0(float value);

// A point of a path (0x18 bytes): its position and the offset of its edge.
struct Point_00018920 {
    Vector3 position;
    Vector3 offset;
};

// A path of the first list: its points, their count and its flags.
struct Path_00018920 {
    Point_00018920 *points;
    unsigned int count;
    unsigned int flags;
};

// An object of the second list, found by id in the world's table (+0x890): the current set of points (+0xc) of those at
// +0x4, their count (+0x28), its flags (+0x2c), whether it is active (+0x34), its id (+0x38), the next in its bucket.
struct Object_00018920 {
    int unknown_00;
    Point_00018920 *sets[2];
    unsigned int set;
    char unknown_10[0x18];
    unsigned int count;
    unsigned int flags;
    int unknown_30;
    int active;
    unsigned int id;
    char unknown_3c[0x58];
    Object_00018920 *next;
};

// An entry of the second list: the object's id and a key compared with the last argument.
struct Link_00018920 {
    unsigned int id;
    int key;
};

// The shape tested: the paths (+0x8, +0xc) and the links (+0x18, +0x1c).
struct Shape_00018920 {
    char unknown_00[8];
    Path_00018920 **paths;
    unsigned int pathCount;
    char unknown_10[8];
    Link_00018920 *links;
    unsigned int linkCount;
};

// A hit on a path (0x20 bytes): the path, the point, the edge, how far along it, the side, the distance.
struct Hit_000F4390 {
    void *path;
    Vector3 point;
    int segment;
    float distOnSeg;
    int reverse;
    float distance;
};

// A hit on an object (0x28 bytes): as a path hit, then the link's id.
struct Hit2_000879D0 {
    void *path;
    Vector3 point;
    int segment;
    float distOnSeg;
    int reverse;
    float distance;
    int extra;
    int unknown_24;
};

struct Hits_000F4390 {
    Hit_000F4390 *items;
    unsigned int count;
    Hit2_000879D0 *otherItems;
    unsigned int otherCount;
};

// 1 when the two path pointers are the same, compared word by word.
inline int same(Path_00018920 *const *a, Path_00018920 *const *b)
{
    for (unsigned int k = 0; k < sizeof(*a) / 4; k++) {
        if (((const int *)a)[k] != ((const int *)b)[k])
            return 0;
    }
    return 1;
}

// 1 when the two boxes meet.
inline int meet(const Box_00017A50 &a, const Box_00017A50 &b)
{
    if (a.low.x > b.high.x)
        return 0;
    if (a.high.x < b.low.x)
        return 0;
    if (a.low.z > b.high.z)
        return 0;
    if (a.high.z < b.low.z)
        return 0;
    if (a.low.y > b.high.y)
        return 0;
    if (a.high.y < b.low.y)
        return 0;
    return 1;
}

// The collision world (data_0022FCE8).
struct Object_00016200 {
    char unknown_00[0x64];
    unsigned int pathHitCount;
    char unknown_68[4];
    unsigned int objectHitCount;
    char unknown_70[4];
    Hit_000F4390 *pathHits;
    char unknown_78[4];
    Hit2_000879D0 *objectHits;
    char unknown_80[0x810];
    Object_00018920 *buckets[0x100];

    // As func_000179B0: the object with this id.
    Object_00018920 *find(int key)
    {
        int hash = key;
        hash &= 0xff;
        for (Object_00018920 *object = buckets[hash]; object; object = object->next)
            if (object->id == key)
                return object;
        return 0;
    }

    void func_00017A50(Box_00017A50 *box, const Vector3 *a, const Vector3 *b);
    void func_00017AF0(Box_00017A50 *box, const Vector3 *a, const Vector3 *b, float margin);
    int func_00018920(void *shape, const Vector3 *from, const Vector3 *to, float radius,
                      Hits_000F4390 *hits, int first, int second, int mask, int last);
};

extern Object_00016200 data_0022FCE8;

// Sweeps a sphere of the radius from -> to against the shape's paths (mask 1) and the objects of its links (mask 2;
// links whose key is `last` are left out). Flag 0x10 / 0x20 of the mask takes paths and objects flagged 2, and mask
// 8 / 4 lets them be hit from behind. Each edge whose box meets the sweep's is turned into a strip across the edge;
// where the sweep crosses one of its two sides within the radius of the edge, the closest point is appended to the
// world's hit tables (+0x74 / +0x7c) with the edge, how far along it, the side (by `first`, or `second` for
// steep edges) and its distance from `from`. Returns 1 when anything was hit.
int Object_00016200::func_00018920(void *target, const Vector3 *from, const Vector3 *to, float radius,
                                   Hits_000F4390 *hits, int first, int second, int mask, int last)
{
    Shape_00018920 *shape = (Shape_00018920 *)target;
    if (!hits)
        return 0;
    hits->items = 0;
    hits->count = 0;
    int result = 0;
    Segment_0006F8C0 segment;
    func_0014B910(&segment, from, to);
    Box_00017A50 box;
    func_00017AF0(&box, from, to, radius);
    Vector3 up = { 0.0f, 1.0f, 0.0f };
    Vector3 direction;
    if (!first) {
        direction = segment.direction;
        first = (int)&direction;
    }
    Vector3 copy;
    if (!second) {
        copy = direction;
        second = (int)&copy;
    }
    Box_00017A50 edgeBox;
    Segment_0006F8C0 edge;
    Vector3 corners[2];
    Vector3 sides[2];
    Vector3 point;
    Vector3 closest;
    unsigned int i;
    unsigned int n;
    if (mask & 1) {
        for (i = 0; i < shape->pathCount; i++) {
            if (!((mask & 0x10) && !(shape->paths[i]->flags & 2)) && !((mask & 0x20) && (shape->paths[i]->flags & 2)))
                continue;
            int behind;
            if (shape->paths[i]->flags & 2) {
                if ((unsigned int)mask & 8)
                    behind = 1;
                else
                    behind = 0;
            } else {
                if ((unsigned int)mask & 4)
                    behind = 1;
                else
                    behind = 0;
            }
            for (n = 0; n < i; n++) {
                if (same(&shape->paths[i], &shape->paths[n]))
                    break;
            }
            if (n != i)
                continue;
            Path_00018920 *path = shape->paths[i];
            for (n = 1; n < path->count; n++) {
                func_00017A50(&edgeBox, &path->points[n - 1].position, &path->points[n].position);
                if (meet(box, edgeBox)) {
                    Plane_0007F030 plane;
                    func_0014B910(&edge, &path->points[n - 1].position, &path->points[n].position);
                    plane.point.x = path->points[n - 1].position.x;
                    plane.point.y = path->points[n - 1].position.y;
                    plane.point.z = path->points[n - 1].position.z;
                    plane.normal.x = edge.direction.x;
                    plane.normal.y = edge.direction.y;
                    plane.normal.z = edge.direction.z;
                    func_0014C410(&plane.normal, &plane.normal);
                    plane.distance = func_0014C800(&plane.point, &plane.normal);
                    {
                        const Point_00018920 &p0 = path->points[n - 1];
                        const Point_00018920 &p1 = path->points[n];
                        corners[0].x = plane.point.x + p0.offset.x;
                        corners[0].y = plane.point.y + p0.offset.y;
                        corners[0].z = plane.point.z + p0.offset.z;
                        corners[1].x = plane.point.x + p1.offset.x;
                        corners[1].y = plane.point.y + p1.offset.y;
                        corners[1].z = plane.point.z + p1.offset.z;
                    }
                    func_0014BD00(&corners[0], &corners[0], &plane);
                    func_0014BD00(&corners[1], &corners[1], &plane);
                    sides[0].x = corners[0].x - plane.point.x;
                    sides[0].y = corners[0].y - plane.point.y;
                    sides[0].z = corners[0].z - plane.point.z;
                    sides[1].x = corners[1].x - plane.point.x;
                    sides[1].y = corners[1].y - plane.point.y;
                    sides[1].z = corners[1].z - plane.point.z;
                    func_0014C410(&sides[0], &sides[0]);
                    func_0014C410(&sides[1], &sides[1]);
                    for (unsigned int k = 0; k < 2; k++) {
                        const Vector3 &side = sides[k];
                        if (side.y < 0.0f)
                            continue;
                        if (!(func_0014C800(&segment.direction, &side) <= 0.0f) && !behind)
                            continue;
                        plane.normal.x = side.x;
                        plane.normal.y = side.y;
                        plane.normal.z = side.z;
                        plane.distance = func_0014C800(&plane.point, &plane.normal);
                        if (!func_0014C100(&point, &segment, (const Triangle_0006F8C0 *)&plane))
                            continue;
                        if (!(func_0014B860(&closest, &point, &edge) < radius))
                            continue;
                        if (!func_0014B800(&segment, &point))
                            continue;
                        if (!func_0014B800(&edge, &closest))
                            continue;
                        Hit_000F4390 *item = &pathHits[pathHitCount];
                        result = 1;
                        if (!hits->items)
                            hits->items = item;
                        item->point = closest;
                        item->segment = n;
                        item->path = path;
                        item->distOnSeg = func_0014C530(&closest, &path->points[n - 1].position) /
                                          func_0014C530(&path->points[n - 1].position, &path->points[n].position);
                        if (func_0014C7F0(func_0014C800(&edge.direction, &up)) > 0.9848f) {
                            if (func_0014C800(&edge.direction, (const Vector3 *)second) < 0.0f)
                                item->reverse = 1;
                            else
                                item->reverse = 0;
                        } else {
                            if (func_0014C800(&edge.direction, (const Vector3 *)first) < 0.0f)
                                item->reverse = 1;
                            else
                                item->reverse = 0;
                        }
                        item->distance = func_0014C530(from, &closest);
                        pathHitCount++;
                        hits->count++;
                        break;
                    }
                }
            }
        }
    }
    hits->otherItems = 0;
    hits->otherCount = 0;
    if (mask & 2) {
        for (i = 0; i < shape->linkCount; i++) {
            if (last >= 0 && shape->links[i].key >= 0 && last == shape->links[i].key)
                continue;
            Object_00018920 *object = data_0022FCE8.find(shape->links[i].id);
            if (!object)
                continue;
            if (!object->active)
                continue;
            if (!((mask & 0x10) && !(object->flags & 2)) && !((mask & 0x20) && (object->flags & 2)))
                continue;
            int behind;
            if (object->flags & 2) {
                if ((unsigned int)mask & 8)
                    behind = 1;
                else
                    behind = 0;
            } else {
                if ((unsigned int)mask & 4)
                    behind = 1;
                else
                    behind = 0;
            }
            for (n = 1; n < object->count; n++) {
                Point_00018920 *pts = object->sets[object->set];
                func_00017A50(&edgeBox, &pts[n - 1].position, &pts[n].position);
                if (meet(box, edgeBox)) {
                    Plane_0007F030 plane;
                    func_0014B910(&edge, &pts[n - 1].position, &pts[n].position);
                    plane.point.x = pts[n - 1].position.x;
                    plane.point.y = pts[n - 1].position.y;
                    plane.point.z = pts[n - 1].position.z;
                    plane.normal.x = edge.direction.x;
                    plane.normal.y = edge.direction.y;
                    plane.normal.z = edge.direction.z;
                    func_0014C410(&plane.normal, &plane.normal);
                    plane.distance = func_0014C800(&plane.point, &plane.normal);
                    corners[0].x = plane.point.x + pts[n - 1].offset.x;
                    corners[0].y = plane.point.y + pts[n - 1].offset.y;
                    corners[0].z = plane.point.z + pts[n - 1].offset.z;
                    corners[1].x = plane.point.x + pts[n].offset.x;
                    corners[1].y = plane.point.y + pts[n].offset.y;
                    corners[1].z = plane.point.z + pts[n].offset.z;
                    func_0014BD00(&corners[0], &corners[0], &plane);
                    func_0014BD00(&corners[1], &corners[1], &plane);
                    sides[0].x = corners[0].x - plane.point.x;
                    sides[0].y = corners[0].y - plane.point.y;
                    sides[0].z = corners[0].z - plane.point.z;
                    sides[1].x = corners[1].x - plane.point.x;
                    sides[1].y = corners[1].y - plane.point.y;
                    sides[1].z = corners[1].z - plane.point.z;
                    func_0014C410(&sides[0], &sides[0]);
                    func_0014C410(&sides[1], &sides[1]);
                    for (unsigned int k = 0; k < 2; k++) {
                        const Vector3 &side = sides[k];
                        if (side.y < 0.0f)
                            continue;
                        if (!(func_0014C800(&segment.direction, &side) <= 0.0f) && !behind)
                            continue;
                        plane.normal.x = side.x;
                        plane.normal.y = side.y;
                        plane.normal.z = side.z;
                        plane.distance = func_0014C800(&plane.point, &plane.normal);
                        if (!func_0014C100(&point, &segment, (const Triangle_0006F8C0 *)&plane))
                            continue;
                        if (!(func_0014B860(&closest, &point, &edge) < radius))
                            continue;
                        if (!func_0014B800(&segment, &point))
                            continue;
                        if (!func_0014B800(&edge, &closest))
                            continue;
                        Hit2_000879D0 *item = &objectHits[objectHitCount];
                        result = 1;
                        if (!hits->otherItems)
                            hits->otherItems = item;
                        item->point = closest;
                        item->segment = n;
                        item->path = object;
                        item->extra = shape->links[i].id;
                        item->distOnSeg = func_0014C530(&closest, &pts[n - 1].position) /
                                          func_0014C530(&pts[n - 1].position, &pts[n].position);
                        if (func_0014C7F0(func_0014C800(&edge.direction, &up)) > 0.9848f) {
                            if (func_0014C800(&edge.direction, (const Vector3 *)second) < 0.0f)
                                item->reverse = 1;
                            else
                                item->reverse = 0;
                        } else {
                            if (func_0014C800(&edge.direction, (const Vector3 *)first) < 0.0f)
                                item->reverse = 1;
                            else
                                item->reverse = 0;
                        }
                        item->distance = func_0014C530(from, &closest);
                        objectHitCount++;
                        hits->otherCount++;
                        break;
                    }
                }
            }
        }
    }
    return result;
}
