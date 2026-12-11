/* fuzzy: 97.8 */
struct Vector3 {
    float x;
    float y;
    float z;
};

struct Box_00017A50 {
    Vector3 low;
    Vector3 high;
};

struct Box_00017CC0 : Box_00017A50 {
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
};

// A triangle (0x30 bytes, func_0014BE70): its plane, then the rest.
struct Triangle_0014BE70 : Plane_0007F030 {
    char unknown_1c[0x14];
};

struct Triangle_0006F8C0 : Triangle_0014BE70 {
};

void func_0014B910(Segment_0014B910 *segment, const Vector3 *start, const Vector3 *end);
void func_0014BE70(Triangle_0014BE70 *triangle, const Vector3 *first, const Vector3 *second, const Vector3 *third);
int __fastcall func_0014B800(const Segment_0006F8C0 *segment, const Vector3 *point);
int __fastcall func_0014BCB0(const Triangle_0006F8C0 *triangle, const Vector3 *point);
float __fastcall func_0014C800(const Vector3 *a, const Vector3 *b);
float __fastcall func_0014C530(const Vector3 *a, const Vector3 *b);
float __fastcall func_0014BD00(Vector3 *out, const Vector3 *point, const Plane_0007F030 *plane);
float __fastcall func_0014B860(Vector3 *closest, const Vector3 *point, const Segment_0006F8C0 *segment);
float func_0014C850(float a, float b);

// A face of the first list (0x108 bytes): three corners, its flags and value, its box, then (built once, when
// +0x44 is 0) its triangle and edges.
struct Face_00018260 {
    Vector3 corners[3];
    unsigned int flags;
    int value;
    Box_00017CC0 box;
    int ready;
    Triangle_0006F8C0 triangle;
    Segment_0006F8C0 edges[3];
};

// A face of the second list (0x134 bytes): six points (the last three its triangle), flags, values, box and id.
struct Quad_00018260 {
    Vector3 points[6];
    unsigned int flags;
    int value;
    int extra;
    Box_00017CC0 box;
    int id;
    int ready;
    Triangle_0006F8C0 triangle;
    Segment_0006F8C0 edges[3];
};

// The collision shape func_0001B5C0 tests (the same layout as Model_00018260): the faces of the two lists.
struct Shape_000EC910 {
    Face_00018260 *faces;
    unsigned int count;
    char unknown_08[8];
    Quad_00018260 *quads;
    unsigned int quadCount;
};

struct Sphere_000EC910 {
    Vector3 center;
    float radius;
};

// A hit on a face of the first list (0x58 bytes).
struct FaceHit_00018260 {
    Vector3 corners[3];
    unsigned int flags;
    int value;
    Vector3 point;
    float distance;
    Vector3 offset;
    Vector3 normal;
    int unknown_54;
};

// A hit on a face of the second list (0x84 bytes).
struct QuadHit_00018260 {
    Vector3 points[6];
    unsigned int flags;
    int value;
    Vector3 point;
    float distance;
    Vector3 offset;
    Vector3 normal;
    int unknown_78;
    int extra;
    int unknown_80;
};

// The collision world (data_0022FCE8).
struct Object_00016200 {
    char unknown_00[0x60];
    unsigned int faceHitCount;
    char unknown_64[4];
    unsigned int quadHitCount;
    char unknown_6c[4];
    FaceHit_00018260 *faceHits;
    char unknown_74[4];
    QuadHit_00018260 *quadHits;

    int func_00016360(const Box_00017CC0 *a, const Box_00017CC0 *b);
    void func_00017D90(Box_00017CC0 *box, const Vector3 *points, unsigned int count, float radius);
    float func_00018870(const Vector3 *point, const Vector3 *center, const Vector3 *direction, float radius);
    int func_0001B5C0(Shape_000EC910 *shape, Sphere_000EC910 *sphere, int radius, int *hit, int mask, int limit);
};

// The sphere version of func_00018260: tests the sphere (centre, and `radius` passed as the bits of a float) against
// the shape's faces whose flags meet the mask. A face whose box meets the sphere's box, whose plane is nearer than the
// radius with the centre on its front, is hit with depth radius - distance when the nearest point lies inside the
// triangle, else with the deepest of func_00018870 over the edges and corners the sphere reaches. Each hit goes to the
// world's tables (+0x70 / +0x78) with the point, the depth and the normal scaled by it; `hit` gets the first hit and
// count of each list. Faces of the second list with id `limit` are left out; those flagged 0x1000 become floor (2) or
// wall (4) by their normal. Returns 1 when anything was hit.
int Object_00016200::func_0001B5C0(Shape_000EC910 *shape, Sphere_000EC910 *sphere, int radius, int *hit, int mask,
                                   int limit)
{
    Vector3 up = { 0.0f, 1.0f, 0.0f };
    if (!hit)
        return 0;
    hit[0] = 0;
    hit[1] = 0;
    hit[2] = 0;
    hit[3] = 0;
    int result = 0;
    Box_00017CC0 box;
    func_00017D90(&box, &sphere->center, 1, *(float *)&radius);
    Vector3 point;
    Vector3 offset;
    unsigned int i;
    float distance;
    int found;
    Segment_0006F8C0 *edge;
    float depth;
    for (i = 0; i < shape->count; i++) {
        if (!(shape->faces[i].flags & mask))
            continue;
        Face_00018260 *face = &shape->faces[i];
        if (!func_00016360(&box, &face->box))
            continue;
        if (face->ready == 0) {
            func_0014BE70(&face->triangle, &face->corners[0], &face->corners[1], &face->corners[2]);
            func_0014B910(&shape->faces[i].edges[0], &shape->faces[i].corners[0], &shape->faces[i].corners[1]);
            func_0014B910(&shape->faces[i].edges[1], &shape->faces[i].corners[1], &shape->faces[i].corners[2]);
            func_0014B910(&shape->faces[i].edges[2], &shape->faces[i].corners[2], &shape->faces[i].corners[0]);
        }
        Triangle_0006F8C0 *triangle = &shape->faces[i].triangle;
        distance = func_0014BD00(&point, &sphere->center, triangle);
        if (!(distance < *(float *)&radius))
            continue;
        offset.x = sphere->center.x - point.x;
        offset.y = sphere->center.y - point.y;
        offset.z = sphere->center.z - point.z;
        if (!(func_0014C800(&triangle->normal, &offset) >= 0.0f))
            continue;
        found = 0;
        if (func_0014BCB0(triangle, &point)) {
            distance = *(float *)&radius - distance;
        } else {
            for (int k = 0; k < 3; k++) {
                edge = &shape->faces[i].edges[k];
                if (func_0014B860(&point, &sphere->center, edge) < *(float *)&radius) {
                    if (func_0014B800(edge, &point)) {
                        depth = func_00018870(&point, &sphere->center, &triangle->normal, *(float *)&radius);
                        if (found) {
                            distance = func_0014C850(distance, depth);
                        } else {
                            distance = depth;
                            found = 1;
                        }
                    }
                }
                if (func_0014C530(&shape->faces[i].corners[k], &sphere->center) < *(float *)&radius) {
                    depth = func_00018870(&shape->faces[i].corners[k], &sphere->center, &triangle->normal,
                                                *(float *)&radius);
                    if (found) {
                        distance = func_0014C850(distance, depth);
                    } else {
                        distance = depth;
                        found = 1;
                    }
                }
            }
            if (!found)
                continue;
        }
        FaceHit_00018260 *item = &faceHits[faceHitCount];
        result = 1;
        if (!hit[0])
            hit[0] = (int)item;
        item->corners[0] = shape->faces[i].corners[0];
        item->corners[1] = shape->faces[i].corners[1];
        item->corners[2] = shape->faces[i].corners[2];
        item->flags = shape->faces[i].flags;
        item->value = shape->faces[i].value;
        item->distance = distance;
        item->point = point;
        item->normal.x = triangle->normal.x;
        item->normal.y = triangle->normal.y;
        item->normal.z = triangle->normal.z;
        item->offset.x = distance * triangle->normal.x;
        item->offset.y = distance * triangle->normal.y;
        item->offset.z = distance * triangle->normal.z;
        hit[1]++;
        faceHitCount++;
    }
    Triangle_0006F8C0 *triangle;
    for (i = 0; i < shape->quadCount; i++) {
        if (limit >= 0 && shape->quads[i].id >= 0 && limit == shape->quads[i].id)
            continue;
        if (!(shape->quads[i].flags & mask))
            continue;
        if (box.low.x > shape->quads[i].box.high.x)
            continue;
        if (box.high.x < shape->quads[i].box.low.x)
            continue;
        if (box.low.z > shape->quads[i].box.high.z)
            continue;
        if (box.high.z < shape->quads[i].box.low.z)
            continue;
        if (box.low.y > shape->quads[i].box.high.y)
            continue;
        if (box.high.y < shape->quads[i].box.low.y)
            continue;
        if (shape->quads[i].ready == 0) {
            func_0014BE70(&shape->quads[i].triangle, &shape->quads[i].points[3], &shape->quads[i].points[4],
                          &shape->quads[i].points[5]);
            func_0014B910(&shape->quads[i].edges[0], &shape->quads[i].points[3], &shape->quads[i].points[4]);
            func_0014B910(&shape->quads[i].edges[1], &shape->quads[i].points[4], &shape->quads[i].points[5]);
            func_0014B910(&shape->quads[i].edges[2], &shape->quads[i].points[5], &shape->quads[i].points[3]);
            if (shape->quads[i].flags & 0x1000) {
                if (func_0014C800(&shape->quads[i].triangle.normal, &up) > 0.7071)
                    shape->quads[i].flags = 2;
                else
                    shape->quads[i].flags = 4;
                if (!(shape->quads[i].flags & mask))
                    continue;
            }
        }
        triangle = &shape->quads[i].triangle;
        distance = func_0014BD00(&point, &sphere->center, triangle);
        if (!(distance < *(float *)&radius))
            continue;
        offset.x = sphere->center.x - point.x;
        offset.y = sphere->center.y - point.y;
        offset.z = sphere->center.z - point.z;
        if (!(func_0014C800(&triangle->normal, &offset) >= 0.0f))
            continue;
        found = 0;
        if (func_0014BCB0(triangle, &point)) {
            distance = *(float *)&radius - distance;
        } else {
            for (int k = 0; k < 3; k++) {
                edge = &shape->quads[i].edges[k];
                if (func_0014B860(&point, &sphere->center, edge) < *(float *)&radius) {
                    if (func_0014B800(edge, &point)) {
                        depth = func_00018870(&point, &sphere->center, &triangle->normal, *(float *)&radius);
                        if (found) {
                            distance = func_0014C850(distance, depth);
                        } else {
                            distance = depth;
                            found = 1;
                        }
                    }
                }
                if (func_0014C530(&shape->quads[i].points[3 + k], &sphere->center) < *(float *)&radius) {
                    depth = func_00018870(&shape->quads[i].points[3 + k], &sphere->center,
                                                &triangle->normal, *(float *)&radius);
                    if (found) {
                        distance = func_0014C850(distance, depth);
                    } else {
                        distance = depth;
                        found = 1;
                    }
                }
            }
            if (!found)
                continue;
        }
        QuadHit_00018260 *item = &quadHits[quadHitCount];
        result = 1;
        if (!hit[2])
            hit[2] = (int)item;
        item->points[0] = shape->quads[i].points[0];
        item->points[1] = shape->quads[i].points[1];
        item->points[2] = shape->quads[i].points[2];
        item->points[3] = shape->quads[i].points[3];
        item->points[4] = shape->quads[i].points[4];
        item->points[5] = shape->quads[i].points[5];
        item->flags = shape->quads[i].flags;
        item->value = shape->quads[i].value;
        item->distance = distance;
        item->point = point;
        item->normal.x = triangle->normal.x;
        item->normal.y = triangle->normal.y;
        item->normal.z = triangle->normal.z;
        item->offset.x = distance * triangle->normal.x;
        item->offset.y = distance * triangle->normal.y;
        item->offset.z = distance * triangle->normal.z;
        hit[3]++;
        quadHitCount++;
    }
    return result;
}
