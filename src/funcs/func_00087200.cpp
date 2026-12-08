struct Vector3 {
    float x;
    float y;
    float z;
};

struct Plane_0007F030 {
    Vector3 normal;
    float d;
};

struct Model_00018260;
struct Hit_00018260 {
    int count0;
    void *list0;
    int count1;
    void *list1;
};
struct Hits_000C4C60;
struct Contact_000C4A90;

struct FaceContact_00087200 {
    Vector3 corners[3];
    int flags;
    int attr;
    Vector3 point;
    char unknown_38[0x10];
    Vector3 normal;
};

struct EdgeContact_00087200 {
    char unknown_00[0x24];
    Vector3 corners[3];
    int flags;
    int attr;
    Vector3 point;
    char unknown_5c[0x10];
    Vector3 normal;
};

struct Object_00016200 {
    int func_00018260(Model_00018260 *model, Vector3 *from, Vector3 *to, Hit_00018260 *hit, int mask, int flags);
    int func_000194B0(Hits_000C4C60 *hits, Contact_000C4A90 **nearest);
};

struct Object_0007EBC0 {
    int func_0007EBC0(const Vector3 *vector);
};

void func_0014BD80(Plane_0007F030 *plane, const Vector3 *a, const Vector3 *b, const Vector3 *c);
float __fastcall func_0014C530(const Vector3 *a, const Vector3 *b);

extern Object_00016200 data_0022FCE8;

// The player (object 0x2c).
struct Object_000A1C50 {
    char unknown_000[0x1e0];
    char model_1e0[0x898];
    int value_a78;
    int value_a7c;
    int unknown_a80;
    int value_a84;
    char unknown_a88[0xb0];
    int unknown_b38;
    char unknown_b3c[0x348];
    Plane_0007F030 plane_e84;
    char unknown_e94[0x28c];
    int value_1120;
    int unknown_1124;
    int value_1128;
    int value_112c;

    int func_0007EBE0(const Vector3 *vector);
    int func_0007EC20(int angle, Vector3 *normal);
    int func_0007ECF0(const Vector3 *vector);
    int func_0007ED30(int *angles);
    int func_00087200(Vector3 *to, int *angles, Vector3 *from);
};

// Queries collision world (mask 0x3213 if unknown_b38 != 0 else 0x3293) along from->to; on hit updates
// plane_e84, orientation angles, surface flags/attr, writes the contact point into *to, and returns 1 (else 0).
int Object_000A1C50::func_00087200(Vector3 *to, int *angles, Vector3 *from)
{
    int result = 0;
    if (func_0014C530(from, to) > 0.0f) {
        Hit_00018260 hit;
        int mask = unknown_b38 ? 0x3213 : 0x3293;
        if (data_0022FCE8.func_00018260((Model_00018260 *)model_1e0, from, to, &hit, mask, -1)) {
            Contact_000C4A90 *contact;
            Vector3 normal;
            Vector3 point;
            int flags;
            int attr;
            if (data_0022FCE8.func_000194B0((Hits_000C4C60 *)&hit, &contact)) {
                EdgeContact_00087200 *edge = (EdgeContact_00087200 *)contact;
                point = edge->point;
                normal = edge->normal;
                attr = edge->attr;
                flags = edge->flags;
                func_0014BD80(&plane_e84, &edge->corners[0], &edge->corners[1], &edge->corners[2]);
            } else {
                FaceContact_00087200 *face = (FaceContact_00087200 *)contact;
                point = face->point;
                normal = face->normal;
                attr = face->attr;
                flags = face->flags;
                func_0014BD80(&plane_e84, &face->corners[0], &face->corners[1], &face->corners[2]);
            }
            if (flags & 0x10) {
                value_1120 = 0;
                value_a7c = func_0007EC20(angles[1], &normal);
                value_a84 = 0;
                angles[0] = 0;
                angles[2] = 0;
            } else {
                value_1120 = func_0007EC20(angles[1], &normal);
                value_a7c = 0;
                value_a84 = func_0007ECF0(&normal);
                angles[0] = ((Object_0007EBC0 *)this)->func_0007EBC0(&normal);
                angles[2] = func_0007EBE0(&normal);
            }
            value_1128 = func_0007ED30(angles);
            value_a78 = flags;
            value_112c = attr;
            *to = point;
            result = 1;
        }
    }
    return result;
}
