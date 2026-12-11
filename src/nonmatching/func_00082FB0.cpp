/* fuzzy: 62.3 */
struct Vector3 {
    float x;
    float y;
    float z;
};

// A plane: a point, its distance along the normal, the normal.
struct Plane_0007F030 {
    Vector3 point;
    float distance;
    Vector3 normal;
};

// A plane as func_0014C100 tests a segment against it (0x20 bytes).
struct Triangle_0006F8C0 {
    Vector3 point;
    float distance;
    Vector3 normal;
    float unknown_1c;
};

// A line: a point and a direction (0x20 bytes).
struct Line_00019800 {
    Vector3 point;
    float unknown_0c;
    Vector3 direction;
    float unknown_1c;
};

struct Segment_0006F8C0 {
    Vector3 point;
    float unknown_0c;
    Vector3 direction;
    float unknown_1c;
};

// One wall the move touches (0x124 bytes): its plane and how deep the move went into it.
struct Wall_00082FB0 {
    Triangle_0006F8C0 plane;
    float depth;
    char unknown_24[0x100];
};

// What func_00089950 hands its helpers: up to three walls.
struct Move_0007F110 {
    Wall_00082FB0 walls[3];
};

float func_00019800(Line_00019800 *out, const Plane_0007F030 *a, const Plane_0007F030 *b);
float func_0014BE90(Vector3 *a, Vector3 *b, const Segment_0006F8C0 *first, const Segment_0006F8C0 *second);
int __fastcall func_0014C100(Vector3 *out, const Segment_0006F8C0 *segment, const Triangle_0006F8C0 *triangle);
void __fastcall func_0014C3B0(Vector3 *out, const Vector3 *a, const Vector3 *b);
void __fastcall func_0014C410(Vector3 *out, const Vector3 *in);
float __fastcall func_0014C6B0(const Vector3 *vector);
float func_0014C7F0(float value);
float __fastcall func_0014C800(const Vector3 *a, const Vector3 *b);

struct Object_000A1C50 {
    void func_0007F140(Vector3 *out, const Move_0007F110 *move);
    void func_0007F340(Vector3 *out, const Move_0007F110 *move, int kind);
    void func_00082FB0(Vector3 *out, Move_0007F110 *move);
};

// The plane between two walls: from the deeper one, back along its normal by the difference of the depths.
static __forceinline float Between_00082FB0(Triangle_0006F8C0 *out, const Wall_00082FB0 *a, const Wall_00082FB0 *b)
{
    if (a->depth > b->depth) {
        float depth = a->depth - b->depth;
        out->normal.x = a->plane.normal.x * depth;
        out->normal.y = a->plane.normal.y * depth;
        out->normal.z = a->plane.normal.z * depth;
        out->point.x = out->normal.x + a->plane.point.x;
        out->point.y = out->normal.y + a->plane.point.y;
        out->point.z = out->normal.z + a->plane.point.z;
    } else {
        float depth = b->depth - a->depth;
        out->normal.x = b->plane.normal.x * depth;
        out->normal.y = b->plane.normal.y * depth;
        out->normal.z = b->plane.normal.z * depth;
        out->point.x = out->normal.x + b->plane.point.x;
        out->point.y = out->normal.y + b->plane.point.y;
        out->point.z = out->normal.z + b->plane.point.z;
    }
    float length = func_0014C6B0(&out->normal);
    func_0014C410(&out->normal, &out->normal);
    out->distance = func_0014C800(&out->point, &out->normal);
    return length;
}

// A wall's plane moved back out of the wall by its depth.
static __forceinline void Surface_00082FB0(Triangle_0006F8C0 *out, const Wall_00082FB0 *wall)
{
    *out = wall->plane;
    out->point.x -= out->normal.x * wall->depth;
    out->point.y -= out->normal.y * wall->depth;
    out->point.z -= out->normal.z * wall->depth;
    out->distance = func_0014C800(&out->point, &out->normal);
}

// The step for a move against up to three walls (kind 3): with two walls nearly parallel (normals within 10 degrees)
// the last replaces the second and func_0007F140 slides along them; where two walls meet along a line the second is
// replaced by the plane between them and func_0007F140 slides; with the three normals nearly in one plane
// func_0007F340 (kind 3) decides; else the step is the difference of where the walls' corner lines cross.
void Object_000A1C50::func_00082FB0(Vector3 *out, Move_0007F110 *move)
{
    Wall_00082FB0 *walls = move->walls;
    Line_00019800 edge;
    Line_00019800 other;
    Triangle_0006F8C0 plane;

    if (func_0014C800(&walls[0].plane.normal, &walls[1].plane.normal) > 0.9848) {
        walls[1] = walls[2];
        func_0007F140(out, move);
        return;
    }
    if (func_0014C800(&walls[0].plane.normal, &walls[2].plane.normal) > 0.9848) {
        func_0007F140(out, move);
        return;
    }
    if (!(func_0014C800(&walls[1].plane.normal, &walls[2].plane.normal) > 0.9848)) {
        if (func_00019800(&edge, (Plane_0007F030 *)&walls[0], (Plane_0007F030 *)&walls[1]) > 0.0f) {
            float length = Between_00082FB0(&plane, &walls[0], &walls[1]);
            walls[1].plane = plane;
            walls[1].depth = length;
            func_0007F140(out, move);
            return;
        }
        if (func_00019800(&other, (Plane_0007F030 *)&walls[0], (Plane_0007F030 *)&walls[2]) > 0.0f) {
            float length = Between_00082FB0(&plane, &walls[0], &walls[2]);
            walls[1].plane = plane;
            walls[1].depth = length;
            func_0007F140(out, move);
            return;
        }
        if (!(func_00019800(&other, (Plane_0007F030 *)&walls[1], (Plane_0007F030 *)&walls[2]) > 0.0f)) {
            Vector3 cross;
            func_0014C3B0(&cross, &walls[0].plane.normal, &walls[1].plane.normal);
            if (func_0014C7F0(func_0014C800(&cross, &walls[2].plane.normal)) < 0.17365f) {
                func_0007F340(out, move, 3);
                return;
            }
            func_0014C3B0(&cross, &walls[0].plane.normal, &walls[2].plane.normal);
            if (func_0014C7F0(func_0014C800(&cross, &walls[1].plane.normal)) < 0.17365f) {
                func_0007F340(out, move, 3);
                return;
            }
            func_0014C3B0(&cross, &walls[1].plane.normal, &walls[2].plane.normal);
            if (func_0014C7F0(func_0014C800(&cross, &walls[0].plane.normal)) < 0.17365f) {
                func_0007F340(out, move, 3);
                return;
            }
            Triangle_0006F8C0 first;
            Triangle_0006F8C0 second;
            Triangle_0006F8C0 third;
            Line_00019800 cut;
            Vector3 a;
            Vector3 b;
            Surface_00082FB0(&first, &walls[0]);
            Surface_00082FB0(&second, &walls[1]);
            func_00019800(&cut, (Plane_0007F030 *)&first, (Plane_0007F030 *)&second);
            Surface_00082FB0(&third, &walls[2]);
            if (!func_0014C100(&a, (Segment_0006F8C0 *)&edge, &walls[2].plane) ||
                !func_0014C100(&b, (Segment_0006F8C0 *)&cut, &third)) {
                func_0014BE90(&a, &b, (Segment_0006F8C0 *)&edge, (Segment_0006F8C0 *)&cut);
            }
            out->x = a.x - b.x;
            out->y = a.y - b.y;
            out->z = a.z - b.z;
            return;
        }
        float length = Between_00082FB0(&plane, &walls[1], &walls[2]);
        walls[1].plane = plane;
        walls[1].depth = length;
    }
    func_0007F140(out, move);
}
