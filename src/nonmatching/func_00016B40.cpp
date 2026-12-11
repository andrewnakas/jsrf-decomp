/* fuzzy: 88.2 */
extern "C" void *__cdecl memset(void *, int, unsigned int);
struct Vector3 {
    float x;
    float y;
    float z;

    void set(float x, float y, float z)
    {
        this->x = x;
        this->y = y;
        this->z = z;
    }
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

struct Box_00016F40 {
    Vector3 corners[8];
};

struct Object_00016200 {
    int func_00016B40(Sphere_000169D0 *sphere, Box_00016F40 *box, float *depth);
};

// 1 when the sphere touches the box given by its eight corners: the sphere must meet the box's bounding sphere
// (centre the corners' mean, radius the largest corner distance); then any corner inside the sphere, the centre
// inside all twelve faces, a face or an edge within the radius of the centre counts. `depth` receives the distance
// from the first corner to the centre when given. It does not use `this`.
int Object_00016200::func_00016B40(Sphere_000169D0 *sphere, Box_00016F40 *box, float *depth)
{
    Sphere_000169D0 bound;
    Vector3 foot;
    float distance;
    Vector3 offset;
    Segment_0006F8C0 edge;
    Triangle_0006F8C0 faces[12];
    unsigned int i;
    memset(&bound.centre, 0, sizeof(bound.centre));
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
    if (!func_0014B7A0(&distance, sphere, &bound)) {
        return 0;
    }
    if (depth) {
        *depth = func_0014C530(box->corners, &sphere->centre);
    }
    for (i = 0; i < 8; i++) {
        if (func_0014C530(&sphere->centre, &box->corners[i]) < sphere->radius) {
            return 1;
        }
    }
    for (i = 0; i < 12; i++) {
        func_0014BE70((Triangle_0014BE70 *)&faces[i], &box->corners[data_001EB9B8[i][0]], &box->corners[data_001EB9B8[i][1]],
                      &box->corners[data_001EB9B8[i][2]]);
    }
    for (i = 0; i < 12; i++) {
        func_0014C4C0(&offset, &box->corners[data_001EB9B8[i][0]], &sphere->centre);
        if (func_0014C800(&offset, &faces[i].normal) <= 0.0f) {
            break;
        }
    }
    if (i == 12) {
        return 1;
    }
    for (i = 0; i < 12; i++) {
        if (func_0014BD00(&foot, &sphere->centre, (Plane_0007F030 *)&faces[i]) <= sphere->radius &&
            func_0014BCB0(&faces[i], &foot)) {
            return 1;
        }
    }
    for (i = 0; i < 12; i++) {
        func_0014B910((Segment_0014B910 *)&edge, &box->corners[data_001EBA48[i][0]], &box->corners[data_001EBA48[i][1]]);
        if (func_0014BD00(&foot, &sphere->centre, (Plane_0007F030 *)&edge) <= sphere->radius &&
            func_0014B800(&edge, &foot)) {
            return 1;
        }
    }
    return 0;
}
