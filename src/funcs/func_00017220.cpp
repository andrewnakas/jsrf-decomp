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







// A segment (0x30 bytes, func_0014B910): its direction at +0x10.
struct Segment_0014B910 {
    Vector3 start;
    float unknown_0c;
    Vector3 direction;
    float unknown_1c;
    Vector3 end;
    float unknown_2c;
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

struct Segment_0006F8C0 : Segment_0014B910 {
};


void __fastcall func_0014C300(Vector3 *out, const Vector3 *a, const Vector3 *b);
float __fastcall func_0014C530(const Vector3 *a, const Vector3 *b);
float func_0014C850(float a, float b);
void func_0014BE70(Triangle_0014BE70 *triangle, const Vector3 *first, const Vector3 *second, const Vector3 *third);
void __fastcall func_0014C4C0(Vector3 *out, const Vector3 *a, const Vector3 *b);
float __fastcall func_0014C800(const Vector3 *a, const Vector3 *b);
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


int __fastcall func_0014C100(Vector3 *out, const Segment_0006F8C0 *segment, const Triangle_0006F8C0 *triangle);

struct Object_00016200 {
    int func_00017220(Box_00016F40 *a, Box_00016F40 *b, float *depth);
};

// 1 when the two boxes (eight corners each) touch: a corner of either box inside all twelve faces of the other, or
// an edge of either box through a face of the other. Both bounding spheres (centre the corners' mean, radius the
// largest corner distance) are worked out first but not used. `depth` receives the distance between the boxes'
// first corners when given.
int Object_00016200::func_00017220(Box_00016F40 *a, Box_00016F40 *b, float *depth)
{
    Sphere_000169D0 bound[2];
    Vector3 point;
    Vector3 offset;
    Triangle_0006F8C0 faces[2][12];
    Segment_0006F8C0 edges[2][12];
    unsigned int i;
    unsigned int j;
    *(int *)&bound[0].centre.x = 0;
    *(int *)&bound[0].centre.y = 0;
    *(int *)&bound[0].centre.z = 0;
    for (i = 0; i < 8; i++) {
        func_0014C300(&bound[0].centre, &bound[0].centre, &a->corners[i]);
    }
    bound[0].centre.x = bound[0].centre.x * 0.125f;
    bound[0].centre.y = bound[0].centre.y * 0.125f;
    bound[0].centre.z = bound[0].centre.z * 0.125f;
    bound[0].radius = 0.0f;
    for (i = 0; i < 8; i++) {
        bound[0].radius = func_0014C850(bound[0].radius, func_0014C530(&bound[0].centre, &a->corners[i]));
    }
    *(int *)&bound[1].centre.x = 0;
    *(int *)&bound[1].centre.y = 0;
    *(int *)&bound[1].centre.z = 0;
    for (i = 0; i < 8; i++) {
        func_0014C300(&bound[1].centre, &bound[1].centre, &b->corners[i]);
    }
    bound[1].centre.x = bound[1].centre.x * 0.125f;
    bound[1].centre.y = bound[1].centre.y * 0.125f;
    bound[1].centre.z = bound[1].centre.z * 0.125f;
    bound[1].radius = 0.0f;
    for (i = 0; i < 8; i++) {
        bound[1].radius = func_0014C850(bound[1].radius, func_0014C530(&bound[1].centre, &b->corners[i]));
    }
    for (i = 0; i < 12; i++) {
        func_0014BE70(&faces[0][i], &a->corners[data_001EB9B8[i][0]], &a->corners[data_001EB9B8[i][1]],
                      &a->corners[data_001EB9B8[i][2]]);
    }
    for (i = 0; i < 12; i++) {
        func_0014BE70(&faces[1][i], &b->corners[data_001EB9B8[i][0]], &b->corners[data_001EB9B8[i][1]],
                      &b->corners[data_001EB9B8[i][2]]);
    }
    if (depth) {
        *depth = func_0014C530(a->corners, b->corners);
    }
    for (i = 0; i < 8; i++) {
        for (j = 0; j < 12; j++) {
            func_0014C4C0(&offset, &b->corners[data_001EB9B8[j][0]], &a->corners[i]);
            if (func_0014C800(&offset, &faces[1][j].normal) <= 0.0f)
                break;
        }
        if (j == 12)
            return 1;
    }
    for (i = 0; i < 8; i++) {
        for (j = 0; j < 12; j++) {
            func_0014C4C0(&offset, &a->corners[data_001EB9B8[j][0]], &b->corners[i]);
            if (func_0014C800(&offset, &faces[0][j].normal) <= 0.0f)
                break;
        }
        if (j == 12)
            return 1;
    }
    for (i = 0; i < 12; i++) {
        func_0014B910(&edges[0][i], &a->corners[data_001EBA48[i][0]], &a->corners[data_001EBA48[i][1]]);
    }
    for (i = 0; i < 12; i++) {
        func_0014B910(&edges[1][i], &b->corners[data_001EBA48[i][0]], &b->corners[data_001EBA48[i][1]]);
    }
    for (i = 0; i < 12; i++) {
        for (j = 0; j < 12; j++) {
            if (func_0014C100(&point, &edges[0][i], &faces[1][j]) && func_0014B800(&edges[0][i], &point) &&
                func_0014BCB0(&faces[1][j], &point)) {
                return 1;
            }
        }
    }
    for (i = 0; i < 12; i++) {
        for (j = 0; j < 12; j++) {
            if (func_0014C100(&point, &edges[1][i], &faces[0][j]) && func_0014B800(&edges[1][i], &point) &&
                func_0014BCB0(&faces[0][j], &point)) {
                return 1;
            }
        }
    }
    return 0;
}
