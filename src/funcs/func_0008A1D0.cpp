struct Vector3 {
    float x;
    float y;
    float z;
};

struct Segment_0006F8C0 {
    Vector3 start;
    float unknown_0c;
    Vector3 direction;
    float unknown_1c;
    Vector3 end;
    float unknown_2c;
};

struct Segment_0014B910 {
    char unknown_00[0x38];
    int unknown_38;
};

struct Plane_0007F030 {
    Vector3 point;
    float distance;
    Vector3 normal;
    float unknown_1c;
};

struct Triangle_0006F8C0 {
    Vector3 point;
    float distance;
    Vector3 normal;
    char unknown_1c[0x14];
};

float __fastcall func_0014C6B0(const Vector3 *vector);
void __fastcall func_0014C410(Vector3 *out, const Vector3 *in);
float __fastcall func_0014C800(const Vector3 *a, const Vector3 *b);
void __fastcall func_0014C300(Vector3 *out, const Vector3 *a, const Vector3 *b);
void func_0014BD80(Plane_0007F030 *plane, const Vector3 *a, const Vector3 *b, const Vector3 *c);
void func_0014B910(Segment_0014B910 *segment, const Vector3 *start, const Vector3 *end);
int __fastcall func_0014C100(Vector3 *out, const Segment_0006F8C0 *segment, const Triangle_0006F8C0 *triangle);
int __fastcall func_0014B800(const Segment_0006F8C0 *segment, const Vector3 *point);
void func_0014C1C0(Segment_0006F8C0 *segment, const Vector3 *start, const Vector3 *end);
void __fastcall func_0014C4C0(Vector3 *out, const Vector3 *from, const Vector3 *to);
int func_0014C7D0(float x, float z);
int func_0004A7F0(int first, int second);

struct Rail_0008A1D0 {
    Vector3 points[5];
    Vector3 normal;
};

struct Parent_0008A1D0 {
    char unknown_000[0x8e0];
    int heading_8e0;
};

struct Node {
    Node *func_00011BD0();
};

struct Object_000A1C50 : Node {
    char unknown_000[0x464];
    Rail_0008A1D0 *rail;
    char unknown_468[0x83c];
    Vector3 position;

    int func_0008A1D0(int heading);
};

int Object_000A1C50::func_0008A1D0(int heading)
{
    if (rail) {
        Vector3 up;
        Vector3 hit;
        Vector3 points[2];
        Vector3 edges[2];
        Vector3 normDir;
        Segment_0006F8C0 segment;
        Plane_0007F030 plane;
        up.x = 0.0f;
        up.y = 1.0f;
        up.z = 0.0f;

        if (!(func_0014C6B0(&rail->normal) < 0.5f)) {
            func_0014C410(&normDir, &rail->normal);
            float dot = func_0014C800(&normDir, &up) < 0.0f ? -func_0014C800(&normDir, &up) : func_0014C800(&normDir, &up);
            if (!(dot > 0.95f)) {
                func_0014C300(&points[0], &position, &rail->normal);
                *(unsigned long *)&points[1].x = *(unsigned long *)&position.x;
                *(unsigned long *)&points[1].y = *(unsigned long *)&position.y;
                *(unsigned long *)&points[1].z = *(unsigned long *)&position.z;
                points[1].y += 50.0f;
                func_0014BD80(&plane, &position, &points[0], &points[1]);

                int angle;
                int found = 0;
                for (unsigned int i = 0; i < 4; i++) {
                    func_0014B910((Segment_0014B910 *)&segment, &rail->points[i], &rail->points[i + 1]);
                    if (func_0014C100(&hit, &segment, (const Triangle_0006F8C0 *)&plane) && func_0014B800(&segment, &hit)) {
                        angle = func_0014C7D0(segment.direction.x, segment.direction.z);
                        found = 1;
                        break;
                    }
                }

                if (!found) {
                    func_0014C1C0(&segment, &rail->points[1], &rail->points[0]);
                    if (func_0014C100(&hit, &segment, (const Triangle_0006F8C0 *)&plane)) {
                        func_0014C4C0(&edges[0], &rail->points[0], &rail->points[1]);
                        func_0014C4C0(&edges[1], &hit, &rail->points[1]);
                        if (func_0014C800(&edges[0], &edges[1]) > 0.0f) {
                            angle = func_0014C7D0(segment.direction.x, segment.direction.z);
                            found = 1;
                        }
                    }
                }

                if (!found) {
                    func_0014C1C0(&segment, &rail->points[3], &rail->points[4]);
                    if (func_0014C100(&hit, &segment, (const Triangle_0006F8C0 *)&plane)) {
                        func_0014C4C0(&edges[0], &rail->points[4], &rail->points[3]);
                        func_0014C4C0(&edges[1], &hit, &rail->points[3]);
                        if (func_0014C800(&edges[0], &edges[1]) > 0.0f) {
                            angle = func_0014C7D0(segment.direction.x, segment.direction.z);
                            found = 1;
                        }
                    }
                }

                if (found) {
                    int diff = func_0004A7F0(heading, angle) < 0 ? -func_0004A7F0(heading, angle) : func_0004A7F0(heading, angle);
                    if (diff >= 0x4000)
                        angle += 0x8000;
                    ((Parent_0008A1D0 *)func_00011BD0())->heading_8e0 = angle;
                    return angle;
                }
            }
        }
    }
    return heading;
}
