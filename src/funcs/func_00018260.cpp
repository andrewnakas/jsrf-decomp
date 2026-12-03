struct Vector3 {
    float x;
    float y;
    float z;
};

// An axis-aligned box (what func_00017A50 fills in and func_00016360 compares).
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
int __fastcall func_0014C100(Vector3 *out, const Segment_0006F8C0 *segment, const Triangle_0006F8C0 *triangle);
int __fastcall func_0014B800(const Segment_0006F8C0 *segment, const Vector3 *point);
int __fastcall func_0014BCB0(const Triangle_0006F8C0 *triangle, const Vector3 *point);
float __fastcall func_0014C800(const Vector3 *a, const Vector3 *b);
float __fastcall func_0014C530(const Vector3 *a, const Vector3 *b);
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

// The hits of one test: the first hit and count of each list.
struct Hit_00018260 {
    FaceHit_00018260 *faces;
    unsigned int faceCount;
    QuadHit_00018260 *quads;
    unsigned int quadCount;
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
    void func_00017A50(Box_00017A50 *box, const Vector3 *a, const Vector3 *b);
    int func_00018260(Model_00018260 *model, Vector3 *from, Vector3 *to, Hit_00018260 *hit, int mask, int skip);
};

// Tests the segment from -> to against the model's faces whose flags meet the mask: each face whose box meets the
// segment's box and whose triangle (built on first use) the segment crosses from the front is appended to the
// world's hit tables (+0x70 / +0x78) with the point, its distance from `from` and its offset from the foot of `to`.
// Faces of the second list with id `skip` are left out; those flagged 0x1000 become floor (2) or wall (4) by their
// normal. Returns 1 when anything was hit.
int Object_00016200::func_00018260(Model_00018260 *model, Vector3 *from, Vector3 *to, Hit_00018260 *hit, int mask,
                                   int skip)
{
    Vector3 up = { 0.0f, 1.0f, 0.0f };
    if (!hit)
        return 0;
    Box_00017CC0 box;
    func_00017A50(&box, from, to);
    Segment_0006F8C0 segment;
    hit->faces = 0;
    hit->faceCount = 0;
    hit->quads = 0;
    hit->quadCount = 0;
    int result = 0;
    func_0014B910(&segment, from, to);
    Vector3 point;
    Vector3 foot;
    unsigned int i;
    for (i = 0; i < model->count; i++) {
        if (!(model->faces[i].flags & mask))
            continue;
        Face_00018260 *face = &model->faces[i];
        if (!func_00016360(&box, &face->box))
            continue;
        if (face->ready == 0) {
            func_0014BE70(&face->triangle, &face->corners[0], &face->corners[1], &face->corners[2]);
            func_0014B910(&model->faces[i].edges[0], &model->faces[i].corners[0], &model->faces[i].corners[1]);
            func_0014B910(&model->faces[i].edges[1], &model->faces[i].corners[1], &model->faces[i].corners[2]);
            func_0014B910(&model->faces[i].edges[2], &model->faces[i].corners[2], &model->faces[i].corners[0]);
        }
        Triangle_0006F8C0 *triangle = &model->faces[i].triangle;
        if (!func_0014C100(&point, &segment, triangle))
            continue;
        if (!func_0014B800(&segment, &point))
            continue;
        if (!func_0014BCB0(triangle, &point))
            continue;
        if (!(func_0014C800(&triangle->normal, &segment.direction) <= 0.0f))
            continue;
        FaceHit_00018260 *item = &faceHits[faceHitCount];
        result = 1;
        if (!hit->faces)
            hit->faces = item;
        item->corners[0] = model->faces[i].corners[0];
        item->corners[1] = model->faces[i].corners[1];
        item->corners[2] = model->faces[i].corners[2];
        item->flags = model->faces[i].flags;
        item->value = model->faces[i].value;
        item->distance = func_0014C530(from, &point);
        func_0014BD00(&foot, to, triangle);
        item->point.x = point.x;
        item->point.y = point.y;
        item->point.z = point.z;
        item->normal.x = triangle->normal.x;
        item->normal.y = triangle->normal.y;
        item->normal.z = triangle->normal.z;
        item->offset.x = foot.x - to->x;
        item->offset.y = foot.y - to->y;
        item->offset.z = foot.z - to->z;
        hit->faceCount++;
        faceHitCount++;
    }
    for (i = 0; i < model->quadCount; i++) {
        if (skip >= 0 && model->quads[i].id >= 0 && skip == model->quads[i].id)
            continue;
        if (!(model->quads[i].flags & mask))
            continue;
        if (box.low.x > model->quads[i].box.high.x)
            continue;
        if (box.high.x < model->quads[i].box.low.x)
            continue;
        if (box.low.z > model->quads[i].box.high.z)
            continue;
        if (box.high.z < model->quads[i].box.low.z)
            continue;
        if (box.low.y > model->quads[i].box.high.y)
            continue;
        if (box.high.y < model->quads[i].box.low.y)
            continue;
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
        Triangle_0006F8C0 *triangle = &model->quads[i].triangle;
        if (!func_0014C100(&point, &segment, triangle))
            continue;
        if (!func_0014B800(&segment, &point))
            continue;
        if (!func_0014BCB0(triangle, &point))
            continue;
        if (!(func_0014C800(&triangle->normal, &segment.direction) < 0.0f))
            continue;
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
        item->distance = func_0014C530(from, &point);
        func_0014BD00(&foot, to, triangle);
        item->point.x = point.x;
        item->point.y = point.y;
        item->point.z = point.z;
        item->normal.x = triangle->normal.x;
        item->normal.y = triangle->normal.y;
        item->normal.z = triangle->normal.z;
        item->offset.x = foot.x - to->x;
        item->offset.y = foot.y - to->y;
        item->offset.z = foot.z - to->z;
        item->extra = model->quads[i].extra;
        hit->quadCount++;
        quadHitCount++;
    }
    return result;
}
