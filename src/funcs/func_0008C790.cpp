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
struct Triangle_000881C0;
struct Triangle_00088400;
struct Angles_00088400;

struct FaceContact_0008C790 {
    Vector3 corners[3];
    int flags;
    int attr;
    Vector3 point;
    char unknown_38[0x10];
    Vector3 normal;
};

struct EdgeContact_0008C790 {
    char unknown_00[0x24];
    Vector3 corners[3];
    int flags;
    int attr;
    Vector3 point;
    char unknown_5c[0x10];
    Vector3 normal;
    int unknown_78;
    int index;
};

struct Object_00016200 {
    int func_00018260(Model_00018260 *model, Vector3 *from, Vector3 *to, Hit_00018260 *hit, int mask, int flags);
    int func_000194B0(Hits_000C4C60 *hits, Contact_000C4A90 **nearest);
};

struct Object_0007EBC0 {
    int func_0007EBC0(const Vector3 *vector);
};

void func_0014BD80(Plane_0007F030 *plane, const Vector3 *a, const Vector3 *b, const Vector3 *c);
void __fastcall func_0014C3B0(Vector3 *out, const Vector3 *a, const Vector3 *b);
void __fastcall func_0014C410(Vector3 *out, const Vector3 *in);
int func_0014C7D0(float x, float z);
void func_001BAA00();
void __fastcall func_001BAA50();
void __fastcall func_001BAC00(Vector3 *out, const Vector3 *in);
void __fastcall func_001BB330(int angle);

extern Object_00016200 data_0022FCE8;

// The player (object 0x2c).
struct Object_000A1C50 {
    char unknown_000[0x190];
    Vector3 vec_190;
    int value_19c;
    char unknown_1a0[0x40];
    char model_1e0[0x898];
    int value_a78;
    int value_a7c;
    int unknown_a80;
    int value_a84;
    int unknown_a88;
    int value_a8c;
    char unknown_a90[0x6c];
    int flag_afc;
    char unknown_b00[0x28];
    Vector3 vec_b28;
    char unknown_b34[0x24];
    int flags_b58;
    char unknown_b5c[0x148];
    Vector3 position;
    char unknown_cb0[0xc];
    int angles[3];
    char unknown_cc8[0x1bc];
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
    void func_000881C0(Vector3 *out, const Triangle_000881C0 *a, const Triangle_000881C0 *b, const Vector3 *point);
    int func_00088400(Triangle_00088400 *first, Triangle_00088400 *second, Angles_00088400 *angles);
    int func_0008C790();
};

// Probes laterally (+/-5.0 along the wall-side normal) via data_0022FCE8.func_00018260 (mask 0x80) to snap onto
// a wall/surface contact, updating position, plane_e84, Euler angles, and optional moving-triangle attachment.
int Object_000A1C50::func_0008C790()
{
    int yaw = func_0014C7D0(vec_b28.x, vec_b28.z);
    Vector3 forward;
    {
        func_001BAA00();
        func_001BB330(yaw);
        Vector3 axis;
        axis.x = 0.0f;
        axis.y = 0.0f;
        axis.z = 1.0f;
        func_001BAC00(&forward, &axis);
        func_001BAA50();
    }

    Vector3 down;
    down.x = 0.0f;
    down.y = -1.0f;
    down.z = 0.0f;
    Vector3 side;
    if (flags_b58 & 4) {
        if (flag_afc) {
            func_0014C3B0(&side, &down, &forward);
        } else {
            func_0014C3B0(&side, &forward, &down);
        }
    } else {
        if (flag_afc) {
            func_0014C3B0(&side, &forward, &down);
        } else {
            func_0014C3B0(&side, &down, &forward);
        }
    }
    func_0014C410(&side, &side);

    Vector3 probe[2];
    probe[0] = position;
    probe[0].y -= 1.0f;
    probe[0].x += side.x * 5.0f;
    probe[0].y += side.y * 5.0f;
    probe[0].z += side.z * 5.0f;

    probe[1] = position;
    probe[1].y -= 1.0f;
    probe[1].x -= side.x * 5.0f;
    probe[1].y -= side.y * 5.0f;
    probe[1].z -= side.z * 5.0f;

    const Triangle_000881C0 *triA = 0;
    const Triangle_000881C0 *triB = 0;
    const Vector3 *triPt = 0;
    Hit_00018260 hits;
    if (data_0022FCE8.func_00018260((Model_00018260 *)model_1e0, &probe[0], &probe[1], &hits, 0x80, -1)) {
        void *nearest;
        Vector3 point;
        Vector3 normal;
        int flags;
        int attr;
        if (data_0022FCE8.func_000194B0((Hits_000C4C60 *)&hits, (Contact_000C4A90 **)&nearest)) {
            EdgeContact_0008C790 *edge = (EdgeContact_0008C790 *)nearest;
            point = edge->point;
            normal = edge->normal;
            flags = edge->flags;
            attr = edge->attr;
            func_0014BD80(&plane_e84, &edge->corners[0], &edge->corners[1], &edge->corners[2]);
            value_a8c = edge->index;
            triA = (const Triangle_000881C0 *)&edge->corners[0];
            triB = (const Triangle_000881C0 *)edge;
            triPt = &edge->point;
        } else {
            FaceContact_0008C790 *face = (FaceContact_0008C790 *)nearest;
            point = face->point;
            normal = face->normal;
            flags = face->flags;
            attr = face->attr;
            func_0014BD80(&plane_e84, &face->corners[0], &face->corners[1], &face->corners[2]);
            value_a8c = -1;
        }

        position = point;
        angles[0] = ((Object_0007EBC0 *)this)->func_0007EBC0(&normal);
        angles[2] = func_0007EBE0(&normal);
        int yaw2 = func_0007ED30(angles);
        angles[1] = yaw2;
        value_1128 = yaw2;
        value_1120 = func_0007EC20(yaw2, &normal);
        value_a7c = 0;
        value_a84 = func_0007ECF0(&normal);
        if (triA != 0 && triB != 0 && triPt != 0) {
            func_000881C0(&vec_190, triA, triB, triPt);
            value_19c = func_00088400((Triangle_00088400 *)triA, (Triangle_00088400 *)triB, (Angles_00088400 *)angles);
        } else {
            vec_190.x = 0.0f;
            vec_190.y = 0.0f;
            vec_190.z = 0.0f;
        }
        value_a78 = flags;
        value_112c = attr;
        return 1;
    }
    return 0;
}
