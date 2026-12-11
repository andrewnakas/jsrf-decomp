/* fuzzy: 74.2 */
struct Vector3 {
    float x;
    float y;
    float z;
};

// A sphere: centre and radius.
struct Sphere_000169D0 {
    Vector3 centre;
    float radius;
};

struct Segment_0014B910 {
    char unknown_00[0x30];
};

struct Segment_0006F8C0 {
    Vector3 start;
    float unknown_0c;
    Vector3 direction;
    float unknown_1c;
    Vector3 end;
    float unknown_2c;
};

struct Triangle_0014BE70 {
    int unknown_00[0xc];
};

struct Triangle_0006F8C0 {
    Vector3 point;
    float distance;
    Vector3 normal;
    char unknown_1c[0x14];
};

struct Plane_0007F030 {
    Vector3 point;
    float distance;
    Vector3 normal;
};

void __fastcall func_0014C300(Vector3 *out, const Vector3 *a, const Vector3 *b);
float __fastcall func_0014C530(const Vector3 *a, const Vector3 *b);
float func_0014C850(float a, float b);
int __fastcall func_0014B7A0(float *distance, const Sphere_000169D0 *a, const Sphere_000169D0 *b);
void func_0014BE70(Triangle_0014BE70 *triangle, const Vector3 *first, const Vector3 *second, const Vector3 *third);
void __fastcall func_0014C4C0(Vector3 *out, const Vector3 *a, const Vector3 *b);
float __fastcall func_0014C800(const Vector3 *a, const Vector3 *b);
float __fastcall func_0014BD00(Vector3 *out, const Vector3 *point, const Plane_0007F030 *plane);
int __fastcall func_0014BCB0(const Triangle_0006F8C0 *triangle, const Vector3 *point);
void func_0014B910(Segment_0014B910 *segment, const Vector3 *start, const Vector3 *end);
int __fastcall func_0014B800(const Segment_0006F8C0 *segment, const Vector3 *point);

// The box's twelve faces (three corners each) and twelve edges (two corners each), as corner indices.
extern int data_001EB9B8[12][3];
extern int data_001EBA48[12][2];

// A box given by its eight corners.
struct Box_00016F40 {
    Vector3 corners[8];
};

extern "C" void *memset(void *destination, int value, unsigned int size);

// A capsule: the two ends of its axis and its radius.
struct Capsule_00016A30 {
    Vector3 start;
    Vector3 end;
    float radius;
};

int __fastcall func_0014C100(Vector3 *out, const Segment_0006F8C0 *segment, const Triangle_0006F8C0 *triangle);
float func_0014BE90(Vector3 *a, Vector3 *b, const Segment_0006F8C0 *first, const Segment_0006F8C0 *second);

struct Object_00016200 {
    int func_00016B40(Sphere_000169D0 *sphere, Box_00016F40 *box, float *depth);
    int func_00016F40(Capsule_00016A30 *capsule, Box_00016F40 *box, float *depth);
};

// 1 when the capsule touches the box given by its eight corners: the capsule's bounding sphere (centre the middle of
// its axis, radius half the axis plus its own) must meet the box's (centre the corners' mean, radius the largest
// corner distance); then a sphere at either end of the axis inside the box (func_00016B40), the axis through one of
// the twelve faces, or an edge within the radius of the axis counts. `depth` receives the distance from the start of
// the axis to the first corner when given.
int Object_00016200::func_00016F40(Capsule_00016A30 *capsule, Box_00016F40 *box, float *depth)
{
    Sphere_000169D0 around;
    Sphere_000169D0 bound;
    Sphere_000169D0 end;
    Vector3 nearest[2];
    float distance;
    Segment_0006F8C0 axis;
    Segment_0006F8C0 edge;
    Triangle_0006F8C0 faces[12];
    unsigned int i;
    memset(&bound.centre, 0, sizeof(Vector3));
    for (i = 0; i < 8; i++) {
        func_0014C300(&bound.centre, &bound.centre, &box->corners[i]);
    }
    bound.centre.x = bound.centre.x * 0.125f;
    bound.centre.y = bound.centre.y * 0.125f;
    bound.centre.z = bound.centre.z * 0.125f;
    bound.radius = 0.0f;
    for (i = 0; i < 8; i++) {
        bound.radius = func_0014C850(bound.radius, func_0014C530(&bound.centre, &box->corners[i]));
    }
    around.centre.x = (capsule->start.x + capsule->end.x) * 0.5f;
    around.centre.y = (capsule->start.y + capsule->end.y) * 0.5f;
    around.centre.z = (capsule->start.z + capsule->end.z) * 0.5f;
    around.radius = func_0014C530(&capsule->start, &capsule->end) * 0.5f + capsule->radius;
    if (!func_0014B7A0(&distance, &around, &bound)) {
        return 0;
    }
    end.centre = capsule->start;
    end.radius = capsule->radius;
    if (func_00016B40(&end, box, depth)) {
        return 1;
    }
    end.centre = capsule->end;
    end.radius = capsule->radius;
    if (func_00016B40(&end, box, depth)) {
        return 1;
    }
    for (i = 0; i < 12; i++) {
        func_0014BE70((Triangle_0014BE70 *)&faces[i], &box->corners[data_001EB9B8[i][0]], &box->corners[data_001EB9B8[i][1]],
                      &box->corners[data_001EB9B8[i][2]]);
    }
    if (depth) {
        *depth = func_0014C530(&capsule->start, box->corners);
    }
    func_0014B910((Segment_0014B910 *)&axis, &capsule->start, &capsule->end);
    for (i = 0; i < 12; i++) {
        if (func_0014C100(&nearest[0], &axis, &faces[i]) && func_0014B800(&axis, &nearest[0]) &&
            func_0014BCB0(&faces[i], &nearest[0])) {
            return 1;
        }
    }
    for (i = 0; i < 12; i++) {
        func_0014B910((Segment_0014B910 *)&edge, &box->corners[data_001EBA48[i][0]], &box->corners[data_001EBA48[i][1]]);
        if (func_0014BE90(&nearest[0], &nearest[1], &axis, &edge) < capsule->radius && func_0014B800(&axis, &nearest[0]) &&
            func_0014B800(&edge, &nearest[1])) {
            return 1;
        }
    }
    return 0;
}
