struct Vector3 {
    float x;
    float y;
    float z;
};

// An axis-aligned box (what func_00017A50 fills in and func_00016360 compares).
struct Box_00017A50 {
    Vector3 low;
    Vector3 high;
    int overlaps(const Box_00017A50 *b) const {
        if (low.x > b->high.x) return 0;
        if (high.x < b->low.x) return 0;
        if (low.z > b->high.z) return 0;
        if (high.z < b->low.z) return 0;
        if (low.y > b->high.y) return 0;
        if (high.y < b->low.y) return 0;
        return 1;
    }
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
int __fastcall func_0014C100(Vector3 *out, const Segment_0006F8C0 *segment, const Triangle_0006F8C0 *triangle);
int __fastcall func_0014B800(const Segment_0006F8C0 *segment, const Vector3 *point);
int __fastcall func_0014BCB0(const Triangle_0006F8C0 *triangle, const Vector3 *point);
float __fastcall func_0014C800(const Vector3 *a, const Vector3 *b);
float __fastcall func_0014C530(const Vector3 *a, const Vector3 *b);
void __fastcall func_0014C4C0(Vector3 *out, const Vector3 *a, const Vector3 *b);
float __fastcall func_0014B860(Vector3 *closest, const Vector3 *point, const Segment_0006F8C0 *segment);
float func_0014BE90(Vector3 *a, Vector3 *b, const Segment_0006F8C0 *first, const Segment_0006F8C0 *second);
float func_0014C850(float a, float b);
float __fastcall func_0014BD00(Vector3 *out, const Vector3 *point, const Plane_0007F030 *plane);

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

struct Model_00018260 {
    Face_00018260 *faces;
    unsigned int count;
    char unknown_08[8];
    Quad_00018260 *quads;
    unsigned int quadCount;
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
    float start;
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
    float start;
    int extra;
    int unknown_80;
};

// The hits of one test: the first hit and count of each list.
struct Hit_00018260 {
    FaceHit_00018260 *faces;
    unsigned int faceCount;
    QuadHit_00018260 *quads;
    unsigned int quadCount;
};

// A plane with its padding (0x20 bytes), copied whole from a triangle.
struct Plane_0001BE50 : Plane_0007F030 {
    float unknown_1c;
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
    void func_00017AF0(Box_00017A50 *box, const Vector3 *a, const Vector3 *b, float margin);
    float func_00018870(const Vector3 *point, const Vector3 *center, const Vector3 *direction, float radius);
    int func_0001BE50(Model_00018260 *model, Vector3 *from, Vector3 *to, float radius, Hit_00018260 *hit, int mask,
                      int argument, int skip);
};

// Whether a distance is less than the radius.
inline int Within(float a, float b)
{
    return a < b;
}

// Whether a corner of the face is within the radius of the segment, with its foot (out) on the segment.
inline int Near(Vector3 *out, const Vector3 *corner, const Segment_0006F8C0 *segment, float radius)
{
    if (!(func_0014B860(out, corner, segment) < radius))
        return 0;
    return func_0014B800(segment, out);
}

// The capsule version of func_00018260 / func_0001B5C0: tests the segment from -> to with `radius` against the
// model's faces whose flags meet the mask. `argument` is really a Vector3 * (all callers pass 0): when set, it replaces
// `from` as the origin whose foot decides the front side. A face whose triangle the segment crosses inside is hit with
// depth radius plus the distance of `to` (behind) or `from`; otherwise, and for faces only near the segment, the
// deepest of func_00018870 over the edges, corners and the segment, as retail orders the tests. Each hit goes to the
// world's tables (+0x70 / +0x78) with the foot of `from`, its distance (+0x54 / +0x78) and the normal scaled by the
// depth; `hit` gets the first hit and count of each list. Faces of the second list with id `skip` are left out; those
// flagged 0x1000 become floor (2) or wall (4) by their normal. Returns 1 when anything was hit.
// Retail passes the address of the `to` parameter itself to func_0014C4C0 (0x1C0E9 / 0x1CC57: `lea edx, [esp+0x154]`
// after one push), kept here as `(Vector3 *)&to`; the second list's near test skips the distance checks the first
// list makes (0x1D037 / 0x1D05D). Written with nested ifs, not with a row of `continue`: that gives retail's
// registers in both loops.
int Object_00016200::func_0001BE50(Model_00018260 *model, Vector3 *from, Vector3 *to, float radius, Hit_00018260 *hit,
                                   int mask, int argument, int skip)
{
    Vector3 up = { 0.0f, 1.0f, 0.0f };
    if (!hit)
        return 0;
    Vector3 origin;
    if (argument)
        origin = *(Vector3 *)argument;
    else
        origin = *from;
    Box_00017CC0 box;
    func_00017AF0(&box, from, to, radius);
    Segment_0006F8C0 segment;
    hit->faces = 0;
    hit->faceCount = 0;
    hit->quads = 0;
    hit->quadCount = 0;
    int result = 0;
    func_0014B910(&segment, from, to);
    Vector3 *corners[3];
    Vector3 fromFoot;
    Vector3 originFoot;
    Vector3 offset;
    Vector3 cross;
    Vector3 toFoot;
    Vector3 onEdge;
    Vector3 nearSegment;
    float distance;
    float depth;
    unsigned int k;
    float toDistance;
    float fromDistance;
    int found;
    unsigned int i;
    for (i = 0; i < model->count; i++) {
        if (model->faces[i].flags & mask) {
            Face_00018260 *face = &model->faces[i];
            if (func_00016360(&box, &face->box)) {
                found = 0;
                if (face->ready == 0) {
                    func_0014BE70(&face->triangle, &face->corners[0], &face->corners[1], &face->corners[2]);
                    func_0014B910(&model->faces[i].edges[0], &model->faces[i].corners[0], &model->faces[i].corners[1]);
                    func_0014B910(&model->faces[i].edges[1], &model->faces[i].corners[1], &model->faces[i].corners[2]);
                    func_0014B910(&model->faces[i].edges[2], &model->faces[i].corners[2], &model->faces[i].corners[0]);
                }
                corners[0] = &model->faces[i].corners[0];
                corners[1] = &model->faces[i].corners[1];
                corners[2] = &model->faces[i].corners[2];
                Triangle_0006F8C0 *triangle = &model->faces[i].triangle;
                fromDistance = func_0014BD00(&fromFoot, from, triangle);
                toDistance = func_0014BD00(&toFoot, to, triangle);
                func_0014BD00(&originFoot, &origin, triangle);
                offset.x = origin.x - originFoot.x;
                offset.y = origin.y - originFoot.y;
                offset.z = origin.z - originFoot.z;
                if (func_0014C800(&triangle->normal, &offset) >= 0.0f) {
                    if (func_0014C100(&cross, &segment, triangle) && func_0014B800(&segment, &cross)) {
                        if (func_0014BCB0(triangle, &cross)) {
                            Vector3 side;
                            func_0014C4C0(&side, (Vector3 *)&to, &cross);
                            if (func_0014C800(&side, &triangle->normal) < 0.0f)
                                distance = toDistance + radius;
                            else
                                distance = fromDistance + radius;
                            found = 1;
                        } else {
                            for (k = 0; k < 3; k++) {
                                Segment_0006F8C0 *edge = &model->faces[i].edges[k];
                                if (func_0014BE90(&onEdge, &nearSegment, edge, &segment) < radius &&
                                    func_0014B800(edge, &onEdge) &&
                                    func_0014B800(&segment, &nearSegment)) {
                                    Plane_0001BE50 plane = *(Plane_0001BE50 *)triangle;
                                    plane.point.x = to->x;
                                    plane.point.y = to->y;
                                    plane.point.z = to->z;
                                    plane.distance = func_0014C800(&plane.point, &plane.normal);
                                    float base = func_0014BD00(0, &nearSegment, &plane);
                                    depth = func_00018870(&onEdge, &nearSegment, &triangle->normal, radius) + base;
                                    if (found) {
                                        distance = func_0014C850(distance, depth);
                                    } else {
                                        distance = depth;
                                        found = 1;
                                    }
                                }
                                if (func_0014B860(&onEdge, from, edge) < radius && func_0014B800(edge, &onEdge)) {
                                    depth = func_00018870(&onEdge, from, &triangle->normal, radius);
                                    if (found) {
                                        distance = func_0014C850(distance, depth);
                                    } else {
                                        distance = depth;
                                        found = 1;
                                    }
                                }
                                if (func_0014B860(&onEdge, to, edge) < radius && func_0014B800(edge, &onEdge)) {
                                    depth = func_00018870(&onEdge, to, &triangle->normal, radius);
                                    if (found) {
                                        distance = func_0014C850(distance, depth);
                                    } else {
                                        distance = depth;
                                        found = 1;
                                    }
                                }
                                if (Near(&onEdge, corners[k], &segment, radius)) {
                                    Plane_0001BE50 plane = *(Plane_0001BE50 *)triangle;
                                    plane.point.x = to->x;
                                    plane.point.y = to->y;
                                    plane.point.z = to->z;
                                    plane.distance = func_0014C800(&plane.point, &plane.normal);
                                    float base = func_0014BD00(0, &nearSegment, &plane);
                                    depth = func_00018870(corners[k], &onEdge, &triangle->normal, radius) + base;
                                    if (found) {
                                        distance = func_0014C850(distance, depth);
                                    } else {
                                        distance = depth;
                                        found = 1;
                                    }
                                }
                            }
                        }
                    } else {
                        if (!Within(fromDistance, radius) && !Within(toDistance, radius))
                            continue;
                        if (func_0014BCB0(triangle, &toFoot) && Within(toDistance, radius)) {
                            found = 1;
                            distance = radius - toDistance;
                        }
                        if (func_0014BCB0(triangle, &fromFoot) && Within(fromDistance, radius)) {
                            depth = radius - fromDistance;
                            if (found) {
                                distance = func_0014C850(distance, depth);
                            } else {
                                distance = depth;
                                found = 1;
                            }
                        }
                        if (!found) {
                            for (k = 0; k < 3; k++) {
                                Segment_0006F8C0 *edge = &model->faces[i].edges[k];
                                if (func_0014B860(&onEdge, from, edge) < radius && func_0014B800(edge, &onEdge)) {
                                    depth = func_00018870(&onEdge, from, &triangle->normal, radius);
                                    if (found) {
                                        distance = func_0014C850(distance, depth);
                                    } else {
                                        distance = depth;
                                        found = 1;
                                    }
                                }
                                if (func_0014B860(&nearSegment, to, edge) < radius &&
                                    func_0014B800(edge, &nearSegment)) {
                                    depth = func_00018870(&nearSegment, to, &triangle->normal, radius);
                                    if (found) {
                                        distance = func_0014C850(distance, depth);
                                    } else {
                                        distance = depth;
                                        found = 1;
                                    }
                                }
                                if (func_0014C530(from, corners[k]) < radius) {
                                    depth = func_00018870(corners[k], from, &triangle->normal, radius);
                                    if (found) {
                                        distance = func_0014C850(distance, depth);
                                    } else {
                                        distance = depth;
                                        found = 1;
                                    }
                                }
                                if (func_0014C530(to, corners[k]) < radius) {
                                    depth = func_00018870(corners[k], to, &triangle->normal, radius);
                                    if (found) {
                                        distance = func_0014C850(distance, depth);
                                    } else {
                                        distance = depth;
                                        found = 1;
                                    }
                                }
                                if (Near(&onEdge, corners[k], &segment, radius)) {
                                    depth = func_00018870(corners[k], &onEdge, &triangle->normal, radius);
                                    if (found) {
                                        distance = func_0014C850(distance, depth);
                                    } else {
                                        distance = depth;
                                        found = 1;
                                    }
                                }
                                if (func_0014BE90(&onEdge, &nearSegment, edge, &segment) < radius &&
                                    func_0014B800(edge, &onEdge) &&
                                    func_0014B800(&segment, &nearSegment)) {
                                    depth = func_00018870(&onEdge, &nearSegment, &triangle->normal, radius);
                                    if (found) {
                                        distance = func_0014C850(distance, depth);
                                    } else {
                                        distance = depth;
                                        found = 1;
                                    }
                                }
                            }
                        }
                    }
                    if (found) {
                        FaceHit_00018260 *item = &faceHits[faceHitCount];
                        result = 1;
                        if (!hit->faces)
                            hit->faces = item;
                        item->corners[0] = model->faces[i].corners[0];
                        // FAKEMATCH: both arms are the same copy, so the test leaves no code. With it the model is
                        // reloaded (0x1BFE4) before i's offset (0x1BFEB), as in retail; without it the two change
                        // places (probably the weight of the offset, inferred).
                        if (i * sizeof(Face_00018260)) {
                            item->corners[1] = model->faces[i].corners[1];
                        } else {
                            item->corners[1] = model->faces[i].corners[1];
                        }
                        item->corners[2] = model->faces[i].corners[2];
                        item->flags = model->faces[i].flags;
                        item->value = model->faces[i].value;
                        item->distance = distance;
                        item->point = fromFoot;
                        item->normal.x = triangle->normal.x;
                        item->normal.y = triangle->normal.y;
                        item->normal.z = triangle->normal.z;
                        item->start = fromDistance;
                        item->offset.x = (distance * triangle->normal.x);
                        item->offset.y = (distance * triangle->normal.y);
                        item->offset.z = (distance * triangle->normal.z);
                        hit->faceCount++;
                        faceHitCount++;
                    }
                }
            }
        }
    }
    for (i = 0; i < model->quadCount; i++) {
        if (skip >= 0 && model->quads[i].id >= 0 && skip == model->quads[i].id)
            continue;
        if (model->quads[i].flags & mask) {
            if (box.overlaps(&model->quads[i].box)) {
                // FAKEMATCH: both arms are the same store, so the test leaves no code. With it i is reloaded
                // (0x1D544) before the model (0x1D548), as in retail; without it the two change places (probably the
                // weight of the model, inferred).
                if (model->quadCount)
                    found = 0;
                else
                    found = 0;
                if (model->quads[i].ready == 0) {
                    func_0014BE70(&model->quads[i].triangle, &model->quads[i].points[3], &model->quads[i].points[4],
                                  &model->quads[i].points[5]);
                    func_0014B910(&model->quads[i].edges[0], &model->quads[i].points[3], &model->quads[i].points[4]);
                    func_0014B910(&model->quads[i].edges[1], &model->quads[i].points[4], &model->quads[i].points[5]);
                    func_0014B910(&model->quads[i].edges[2], &model->quads[i].points[5], &model->quads[i].points[3]);
                    if (model->quads[i].flags & 0x1000) {
                        if (func_0014C800(&model->quads[i].triangle.normal, &up) > 0.7071)
                            model->quads[i].flags = 2;
                        else
                            model->quads[i].flags = 4;
                        if (!(model->quads[i].flags & mask))
                            continue;
                    }
                }
                corners[0] = &model->quads[i].points[3];
                corners[1] = &model->quads[i].points[4];
                corners[2] = &model->quads[i].points[5];
                Triangle_0006F8C0 *triangle = &model->quads[i].triangle;
                fromDistance = func_0014BD00(&fromFoot, from, triangle);
                toDistance = func_0014BD00(&toFoot, to, triangle);
                func_0014BD00(&originFoot, &origin, triangle);
                offset.x = origin.x - originFoot.x;
                offset.y = origin.y - originFoot.y;
                offset.z = origin.z - originFoot.z;
                if (func_0014C800(&triangle->normal, &offset) >= 0.0f) {
                    if (func_0014C100(&cross, &segment, triangle) && func_0014B800(&segment, &cross)) {
                        if (func_0014BCB0(triangle, &cross)) {
                            Vector3 side;
                            func_0014C4C0(&side, (Vector3 *)&to, &cross);
                            if (func_0014C800(&side, &triangle->normal) < 0.0f)
                                distance = toDistance + radius;
                            else
                                distance = fromDistance + radius;
                            found = 1;
                        } else {
                            for (k = 0; k < 3; k++) {
                                Segment_0006F8C0 *edge = &model->quads[i].edges[k];
                                if (func_0014BE90(&onEdge, &nearSegment, edge, &segment) < radius &&
                                    func_0014B800(edge, &onEdge) &&
                                    func_0014B800(&segment, &nearSegment)) {
                                    Plane_0001BE50 plane = *(Plane_0001BE50 *)triangle;
                                    plane.point.x = to->x;
                                    plane.point.y = to->y;
                                    plane.point.z = to->z;
                                    plane.distance = func_0014C800(&plane.point, &plane.normal);
                                    float base = func_0014BD00(0, &nearSegment, &plane);
                                    depth = func_00018870(&onEdge, &nearSegment, &triangle->normal, radius) + base;
                                    if (found) {
                                        distance = func_0014C850(distance, depth);
                                    } else {
                                        distance = depth;
                                        found = 1;
                                    }
                                }
                                if (func_0014B860(&onEdge, from, edge) < radius && func_0014B800(edge, &onEdge)) {
                                    depth = func_00018870(&onEdge, from, &triangle->normal, radius);
                                    if (found) {
                                        distance = func_0014C850(distance, depth);
                                    } else {
                                        distance = depth;
                                        found = 1;
                                    }
                                }
                                if (func_0014B860(&onEdge, to, edge) < radius && func_0014B800(edge, &onEdge)) {
                                    depth = func_00018870(&onEdge, to, &triangle->normal, radius);
                                    if (found) {
                                        distance = func_0014C850(distance, depth);
                                    } else {
                                        distance = depth;
                                        found = 1;
                                    }
                                }
                                if (Near(&onEdge, corners[k], &segment, radius)) {
                                    Plane_0001BE50 plane = *(Plane_0001BE50 *)triangle;
                                    plane.point.x = to->x;
                                    plane.point.y = to->y;
                                    plane.point.z = to->z;
                                    plane.distance = func_0014C800(&plane.point, &plane.normal);
                                    float base = func_0014BD00(0, &nearSegment, &plane);
                                    depth = func_00018870(corners[k], &onEdge, &triangle->normal, radius) + base;
                                    if (found) {
                                        distance = func_0014C850(distance, depth);
                                    } else {
                                        distance = depth;
                                        found = 1;
                                    }
                                }
                            }
                        }
                    } else {
                        if (!Within(fromDistance, radius) && !Within(toDistance, radius))
                            continue;
                        if (func_0014BCB0(triangle, &toFoot)) {
                            found = 1;
                            distance = radius - toDistance;
                        }
                        if (func_0014BCB0(triangle, &fromFoot)) {
                            depth = radius - fromDistance;
                            if (found) {
                                distance = func_0014C850(distance, depth);
                            } else {
                                distance = depth;
                                found = 1;
                            }
                        }
                        if (!found) {
                            for (k = 0; k < 3; k++) {
                                Segment_0006F8C0 *edge = &model->quads[i].edges[k];
                                if (func_0014B860(&onEdge, from, edge) < radius && func_0014B800(edge, &onEdge)) {
                                    depth = func_00018870(&onEdge, from, &triangle->normal, radius);
                                    if (found) {
                                        distance = func_0014C850(distance, depth);
                                    } else {
                                        distance = depth;
                                        found = 1;
                                    }
                                }
                                if (func_0014B860(&nearSegment, to, edge) < radius &&
                                    func_0014B800(edge, &nearSegment)) {
                                    depth = func_00018870(&nearSegment, to, &triangle->normal, radius);
                                    if (found) {
                                        distance = func_0014C850(distance, depth);
                                    } else {
                                        distance = depth;
                                        found = 1;
                                    }
                                }
                                if (func_0014C530(from, corners[k]) < radius) {
                                    depth = func_00018870(corners[k], from, &triangle->normal, radius);
                                    if (found) {
                                        distance = func_0014C850(distance, depth);
                                    } else {
                                        distance = depth;
                                        found = 1;
                                    }
                                }
                                if (func_0014C530(to, corners[k]) < radius) {
                                    depth = func_00018870(corners[k], to, &triangle->normal, radius);
                                    if (found) {
                                        distance = func_0014C850(distance, depth);
                                    } else {
                                        distance = depth;
                                        found = 1;
                                    }
                                }
                                if (Near(&onEdge, corners[k], &segment, radius)) {
                                    depth = func_00018870(corners[k], &onEdge, &triangle->normal, radius);
                                    if (found) {
                                        distance = func_0014C850(distance, depth);
                                    } else {
                                        distance = depth;
                                        found = 1;
                                    }
                                }
                                if (func_0014BE90(&onEdge, &nearSegment, edge, &segment) < radius &&
                                    func_0014B800(edge, &onEdge) &&
                                    func_0014B800(&segment, &nearSegment)) {
                                    depth = func_00018870(&onEdge, &nearSegment, &triangle->normal, radius);
                                    if (found) {
                                        distance = func_0014C850(distance, depth);
                                    } else {
                                        distance = depth;
                                        found = 1;
                                    }
                                }
                            }
                        }
                    }
                    if (found) {
                        QuadHit_00018260 *item = &quadHits[quadHitCount];
                        result = 1;
                        if (!hit->quads)
                            hit->quads = item;
                        item->points[0] = model->quads[i].points[0];
                        item->points[1] = model->quads[i].points[1];
                        item->points[2] = model->quads[i].points[2];
                        item->points[3] = model->quads[i].points[3];
                        item->points[4] = model->quads[i].points[4];
                        item->points[5] = model->quads[i].points[5];
                        item->flags = model->quads[i].flags;
                        item->value = model->quads[i].value;
                        item->distance = distance;
                        item->point = fromFoot;
                        item->normal.x = triangle->normal.x;
                        item->normal.y = triangle->normal.y;
                        item->normal.z = triangle->normal.z;
                        item->start = fromDistance;
                        item->offset.x = (distance * triangle->normal.x);
                        item->offset.y = (distance * triangle->normal.y);
                        item->offset.z = (distance * triangle->normal.z);
                        hit->quadCount++;
                        quadHitCount++;
                    }
                }
            }
        }
    }
    return result;
}
