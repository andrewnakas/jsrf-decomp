/* fuzzy: 95.0 */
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
struct Triangle_000881C0 {
    Vector3 v[3];
};
struct Triangle_00088400;
struct Angles_00088400;

struct Hit_000F4390 {
    void *path;
    Vector3 point;
    int segment;
    float distOnSeg;
    int reverse;
    float distance;
};

struct Hit2_000879D0 {
    void *path;
    Vector3 point;
    int segment;
    float distOnSeg;
    int reverse;
    float distance;
    int extra;
    int unknown_24;
};

struct Hits_000F4390 {
    Hit_000F4390 *items;
    unsigned int count;
    Hit2_000879D0 *otherItems;
    unsigned int otherCount;
};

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
    int func_00018920(void *shape, const Vector3 *from, const Vector3 *to, float radius, Hits_000F4390 *hits,
                      int first, int second, int mask, int last);
    int func_000194B0(Hits_000C4C60 *hits, Contact_000C4A90 **nearest);
};

struct Object_0007EBC0 {
    int func_0007EBC0(const Vector3 *vector);
};

struct Object_0007F590 {
    int func_0007F590();
};

void func_0014BD80(Plane_0007F030 *plane, const Vector3 *a, const Vector3 *b, const Vector3 *c);
float __fastcall func_0014C530(const Vector3 *a, const Vector3 *b);
void func_001BAA00();
void __fastcall func_001BAA50();
void func_001BAA60(float x, float y, float z);
void __fastcall func_001BAAA0(float *vector);
void __fastcall func_001BAB20(Vector3 *out, const Vector3 *in);
void __fastcall func_001BAC00(Vector3 *out, const Vector3 *in);
void __fastcall func_001BB2E0(int angle);
void __fastcall func_001BB330(int angle);
void __fastcall func_001BB380(int angle);

extern Object_00016200 data_0022FCE8;

// The unit vector along +z turned by the angles, with y set to 1.
static inline void TurnedForward(Vector3 *forward, const int *angles)
{
    func_001BAA00();
    func_001BB2E0(angles[0]);
    func_001BB380(angles[2]);
    func_001BB330(angles[1]);
    Vector3 axis;
    axis.x = 0.0f;
    axis.y = 0.0f;
    axis.z = 1.0f;
    func_001BAC00(forward, &axis);
    forward->y = 1.0f;
    func_001BAA50();
}

// The player's model: its first three points.
struct Model_0008B3E0 {
    Vector3 points[3];
};

// The player (object 0x2c).
struct Object_000A1C50 {
    char unknown_000[0x190];
    Vector3 vec_190;
    int value_19c;
    char unknown_1a0[0x40];
    int shape;
    char unknown_1e4[0xc4];
    Model_0008B3E0 *model;
    char unknown_2ac[0x7cc];
    int value_a78;
    int value_a7c;
    int unknown_a80;
    int value_a84;
    int unknown_a88;
    int value_a8c;
    char unknown_a90[0x5c];
    int hitKind_aec;
    int extra_af0;
    int segment_af4;
    float distOnSeg_af8;
    int reverse_afc;
    char unknown_b00[4];
    int value_b04;
    char unknown_b08[0x54];
    void *path_b5c;
    void *path_b60;
    char unknown_b64[0x34];
    int value_b98;
    char unknown_b9c[0xf4];
    char *table_c90;
    char unknown_c94[0x40];
    float speed_cd4;
    char unknown_cd8[0x178];
    int state_e50;
    char unknown_e54[0x2cc];
    int value_1120;
    int unknown_1124;
    int value_1128;
    int value_112c;
    char unknown_1130[0x38];
    int index_1168;

    int func_0007EBE0(const Vector3 *vector);
    int func_0007EC20(int angle, Vector3 *normal);
    int func_0007ECF0(const Vector3 *vector);
    int func_0007ED30(int *angles);
    void func_00087430();
    void func_00087530();
    void func_000881C0(Vector3 *out, const Triangle_000881C0 *a, const Triangle_000881C0 *b, const Vector3 *point);
    int func_00088400(Triangle_00088400 *first, Triangle_00088400 *second, Angles_00088400 *angles);
    int func_0008B3E0(Vector3 *position, int *angles, Vector3 *target, Plane_0007F030 *plane);
};

// Places the model's first three points at position with the given angles (and the first again, raised by the
// level's height at +0xc90, entry index_1168 + 2, signed like the speed at 0xcd4). Unless state b98 or b04 is set,
// sweeps for a path between them (func_00018920; state 5 along the raised offset with mask 0x3f, else along the
// angles' forward with mask 0x3b, the low pair then the side pair) and takes the nearest hit within 100 as on
// 0x876C0; on a hit gives 2. Otherwise casts a ray (func_00018260, mask 0x3293) from target to the first point, or
// across the side pair, takes the nearest contact (func_000194B0) as the plane, the angles from its normal, the
// 0x1120 / 0xa7c / 0xa84 slopes (flag 0x10: none on the x and z angles; flag 0x2000: 0x1120 never positive), the
// moving-triangle attachment for an edge contact, and the contact point as the new position; gives 1, or 0 for no
// contact.
//
// Not matching yet: retail tests the two path sweeps' results with `test eax, eax` where this source compares them with
// the register that holds zero, and keeps `result` two slots lower (+0x24), stored after func_000194B0 returns. The
// three model points and the raised one are one array (retail +0x4c to +0x7b). Retail's offset vector reuses the
// turned axis's slot, which the inline TurnedForward gives (its axis dies with it). Retail keeps the triangle pointer
// in edx across the call to func_000881C0 and pushes it again for func_00088400; with func_000881C0's body riding
// along below the compiler does the same. Retail also orders the two edge cases' triangle arguments differently (the
// target ray passes the edge, then its corners; the side ray the corners, then the edge); the source keeps both orders.
int Object_000A1C50::func_0008B3E0(Vector3 *position, int *angles, Vector3 *target, Plane_0007F030 *plane)
{
    Vector3 forward;
    TurnedForward(&forward, angles);

    func_001BAA00();
    func_001BAAA0(&position->x);
    func_001BB2E0(angles[0]);
    func_001BB380(angles[2]);
    func_001BB330(angles[1]);
    Vector3 points[4];
    func_001BAB20(&points[0], &model->points[0]);
    func_001BAB20(&points[1], &model->points[1]);
    func_001BAB20(&points[2], &model->points[2]);
    if (speed_cd4 >= 0.0f) {
        func_001BAA60(0.0f, 0.0f, *(float *)(table_c90 + (index_1168 + 2) * 0x98) + speed_cd4);
    } else {
        func_001BAA60(0.0f, 0.0f, speed_cd4 - *(float *)(table_c90 + (index_1168 + 2) * 0x98));
    }
    func_001BAB20(&points[3], &model->points[0]);
    func_001BAA50();

    int result = 0;
    if (func_0014C530(&points[0], &points[3]) > 0.0f && value_b98 == 0 && value_b04 == 0) {
        Hits_000F4390 hits;
        int found;
        if (state_e50 == 5) {
            Vector3 offset;
            offset.x = points[3].x - points[0].x;
            offset.y = points[3].y - points[0].y;
            offset.z = points[3].z - points[0].z;
            found = data_0022FCE8.func_00018920(&shape, &points[0], &points[3],
                                                *(float *)(table_c90 + index_1168 * 0x98 + 0x140), &hits,
                                                (int)&offset, 0, 0x3f, -1);
        } else {
            found = data_0022FCE8.func_00018920(&shape, &points[0], &points[3],
                                                *(float *)(table_c90 + index_1168 * 0x98 + 0x13c), &hits,
                                                (int)&forward, 0, 0x3b, -1);
            if (!found) {
                found = data_0022FCE8.func_00018920(&shape, &points[1], &points[2],
                                                *(float *)(table_c90 + index_1168 * 0x98 + 0x13c), &hits,
                                                (int)&forward, 0, 0x3b, -1);
            }
        }
        if (found) {
            int hit = 0;
            float best = 100.0f;
            for (unsigned int i = 0; i < hits.count; i++) {
                if (best > hits.items[i].distance) {
                    best = hits.items[i].distance;
                    *position = hits.items[i].point;
                    path_b5c = hits.items[i].path;
                    segment_af4 = hits.items[i].segment;
                    distOnSeg_af8 = hits.items[i].distOnSeg;
                    reverse_afc = hits.items[i].reverse;
                    func_00087430();
                    hit = 1;
                    hitKind_aec = 1;
                }
            }
            if (!((Object_0007F590 *)this)->func_0007F590()) {
                for (unsigned int i = 0; i < hits.otherCount; i++) {
                    if (best > hits.otherItems[i].distance) {
                        best = hits.otherItems[i].distance;
                        *position = hits.otherItems[i].point;
                        path_b60 = hits.otherItems[i].path;
                        segment_af4 = hits.otherItems[i].segment;
                        distOnSeg_af8 = hits.otherItems[i].distOnSeg;
                        reverse_afc = hits.otherItems[i].reverse;
                        func_00087530();
                        extra_af0 = hits.otherItems[i].extra;
                        hitKind_aec = 0;
                        hit = 1;
                    }
                }
            }
            if (hit) {
                return 2;
            }
        }
    }

    const Triangle_000881C0 *triA = 0;
    const Triangle_000881C0 *triB = 0;
    const Vector3 *triPt = 0;
    Hit_00018260 contacts;
    void *nearest;
    Vector3 point;
    Vector3 normal;
    int flags;
    int attr;
    if (func_0014C530(target, &points[0]) > 0.0f &&
        data_0022FCE8.func_00018260((Model_00018260 *)&shape, target, &points[0], &contacts, 0x3293, -1)) {
        result = 1;
        if (data_0022FCE8.func_000194B0((Hits_000C4C60 *)&contacts, (Contact_000C4A90 **)&nearest)) {
            EdgeContact_0008C790 *edge = (EdgeContact_0008C790 *)nearest;
            point = edge->point;
            normal = edge->normal;
            attr = edge->attr;
            flags = edge->flags;
            func_0014BD80(plane, &edge->corners[0], &edge->corners[1], &edge->corners[2]);
            value_a8c = edge->index;
            triA = (const Triangle_000881C0 *)edge;
            triB = (const Triangle_000881C0 *)&edge->corners[0];
            triPt = &edge->point;
        } else {
            FaceContact_0008C790 *face = (FaceContact_0008C790 *)nearest;
            point = face->point;
            normal = face->normal;
            attr = face->attr;
            flags = face->flags;
            func_0014BD80(plane, &face->corners[0], &face->corners[1], &face->corners[2]);
            value_a8c = -1;
        }
    } else if (data_0022FCE8.func_00018260((Model_00018260 *)&shape, &points[1], &points[2], &contacts, 0x3293, -1)) {
        result = 1;
        if (data_0022FCE8.func_000194B0((Hits_000C4C60 *)&contacts, (Contact_000C4A90 **)&nearest)) {
            EdgeContact_0008C790 *edge = (EdgeContact_0008C790 *)nearest;
            point = edge->point;
            normal = edge->normal;
            attr = edge->attr;
            flags = edge->flags;
            func_0014BD80(plane, &edge->corners[0], &edge->corners[1], &edge->corners[2]);
            value_a8c = edge->index;
            triA = (const Triangle_000881C0 *)&edge->corners[0];
            triB = (const Triangle_000881C0 *)edge;
            triPt = &edge->point;
        } else {
            FaceContact_0008C790 *face = (FaceContact_0008C790 *)nearest;
            point = face->point;
            normal = face->normal;
            attr = face->attr;
            flags = face->flags;
            func_0014BD80(plane, &face->corners[0], &face->corners[1], &face->corners[2]);
            value_a8c = -1;
        }
    }

    if (result) {
        angles[0] = ((Object_0007EBC0 *)this)->func_0007EBC0(&normal);
        angles[2] = func_0007EBE0(&normal);
        value_1128 = func_0007ED30(angles);
        if (flags & 0x10) {
            value_1120 = 0;
            value_a7c = func_0007EC20(angles[1], &normal);
            value_a84 = 0;
            angles[0] = 0;
            angles[2] = 0;
        } else {
            value_1120 = func_0007EC20(angles[1], &normal);
            if (flags & 0x2000) {
                value_1120 = -(value_1120 < 0 ? -value_1120 : value_1120);
            }
            value_a7c = 0;
            value_a84 = func_0007ECF0(&normal);
        }
        if (triA != 0 && triB != 0 && triPt != 0) {
            func_000881C0(&vec_190, triA, triB, triPt);
            value_19c = func_00088400((Triangle_00088400 *)triA, (Triangle_00088400 *)triB, (Angles_00088400 *)angles);
        } else {
            vec_190.x = 0.0f;
            vec_190.y = 0.0f;
            vec_190.z = 0.0f;
        }
        value_112c = attr;
        value_a78 = flags;
        *position = point;
    }
    return result;
}

// Rides along: the body of src/funcs/func_000881C0.cpp.
void Object_000A1C50::func_000881C0(Vector3 *out, const Triangle_000881C0 *a, const Triangle_000881C0 *b, const Vector3 *point)
{
    Vector3 e1;
    e1.x = a->v[1].x - a->v[0].x;
    e1.y = a->v[1].y - a->v[0].y;
    e1.z = a->v[1].z - a->v[0].z;

    Vector3 e2;
    e2.x = a->v[2].x - a->v[0].x;
    e2.y = a->v[2].y - a->v[0].y;
    e2.z = a->v[2].z - a->v[0].z;

    Vector3 p;
    p.x = point->x - a->v[0].x;
    p.y = point->y - a->v[0].y;
    p.z = point->z - a->v[0].z;

    float u;
    float v;
    float det = e2.z * e1.x - e2.x * e1.z;
    if ((det < 0.0f ? -det : det) > 1.0f) {
        float inv = 1.0f / det;
        u = (p.x * e2.z - p.z * e2.x) * inv;
        v = (p.z * e1.x - p.x * e1.z) * inv;
    } else {
        det = e2.y * e1.x - e2.x * e1.y;
        if ((det < 0.0f ? -det : det) > 1.0f) {
            float inv = 1.0f / det;
            u = (p.x * e2.y - p.y * e2.x) * inv;
            v = (p.y * e1.x - p.x * e1.y) * inv;
        } else {
            det = e2.z * e1.y - e2.y * e1.z;
            if ((det < 0.0f ? -det : det) > 1.0f) {
                float inv = 1.0f / det;
                u = (p.y * e2.z - p.z * e2.y) * inv;
                v = (p.z * e1.y - p.y * e1.z) * inv;
            }
        }
    }

    Vector3 be1;
    be1.x = b->v[1].x - b->v[0].x;
    be1.y = b->v[1].y - b->v[0].y;
    be1.z = b->v[1].z - b->v[0].z;

    Vector3 be2;
    be2.x = b->v[2].x - b->v[0].x;
    be2.y = b->v[2].y - b->v[0].y;
    be2.z = b->v[2].z - b->v[0].z;

    Vector3 mapped;
    mapped.x = b->v[0].x + (be1.x * u + be2.x * v);
    mapped.y = b->v[0].y + (be1.y * u + be2.y * v);
    mapped.z = b->v[0].z + (be1.z * u + be2.z * v);

    out->x = mapped.x - point->x;
    out->y = mapped.y - point->y;
    out->z = mapped.z - point->z;
}
