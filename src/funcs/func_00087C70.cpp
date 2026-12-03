struct Vector3 {
    float x;
    float y;
    float z;
};

void func_001BAA00();
void __fastcall func_001BAA50();
void __fastcall func_001BAAA0(float *vector);
void __fastcall func_001BAB20(Vector3 *out, const Vector3 *in);
void __fastcall func_0014C410(Vector3 *out, const Vector3 *in);
void __fastcall func_0014C4C0(Vector3 *out, const Vector3 *from, const Vector3 *to);
float __fastcall func_0014C530(const Vector3 *a, const Vector3 *b);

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

struct Object_00016200 {
    int func_00018920(void *shape, const Vector3 *from, const Vector3 *to, float radius, Hits_000F4390 *hits,
                      int first, int second, int mask, int last);
};

extern Object_00016200 data_0022FCE8;

struct Offsets_00087C70 {
    char unknown_00[0xa8];
    Vector3 points[3];
};

struct Object_0007F590 {
    int func_0007F590();
};

struct Object_000A1C50 {
    char unknown_000[0x1e0];
    int shape;
    char unknown_1e4[0xc4];
    Offsets_00087C70 *offsets_2a8;
    char unknown_2ac[0x930];
    int hitKind_bdc;
    int extra_be0;
    int segment_be4;
    float distOnSeg_be8;
    int reverse_bec;
    char unknown_bf0[0xc];
    void *path_bfc;
    void *path_c00;
    char unknown_c04[0x8c];
    char *table_c90;
    char unknown_c94[0x4d4];
    int index_1168;

    int func_00087C70(Vector3 *from, Vector3 *to, Vector3 *unused);
};

// Transforms three offset points from +0x2a8 by `to`, then queries collision world mask 0x23 first along from->pts[0]
// and (if no hit) along pts[1]->pts[2] oriented along normalize(from - pts[0]), recording the closest path hit in
// +0xbdc..+0xc00 and writing the hit point to `*to`. Caller 0x8CB40 passes the third parameter at 0x8CFD5..0x8CFE2.
int Object_000A1C50::func_00087C70(Vector3 *from, Vector3 *to, Vector3 *unused)
{
    Vector3 pts[3];
    func_001BAA00();
    func_001BAAA0((float *)to);
    func_001BAB20(&pts[0], &offsets_2a8->points[0]);
    func_001BAB20(&pts[1], &offsets_2a8->points[1]);
    func_001BAB20(&pts[2], &offsets_2a8->points[2]);
    func_001BAA50();

    Hits_000F4390 hits;
    if (func_0014C530(from, &pts[0]) > 0.0f &&
        data_0022FCE8.func_00018920(&shape, from, &pts[0], *(float *)(table_c90 + index_1168 * 0x98 + 0x13c), &hits, 0,
                                    0, 0x23, -1)) {
        int found = 0;
        float best = 100.0f;
        for (unsigned int i = 0; i < hits.count; i++) {
            if (best > hits.items[i].distance) {
                best = hits.items[i].distance;
                *to = hits.items[i].point;
                path_bfc = hits.items[i].path;
                segment_be4 = hits.items[i].segment;
                distOnSeg_be8 = hits.items[i].distOnSeg;
                reverse_bec = hits.items[i].reverse;
                hitKind_bdc = 1;
                found = 1;
            }
        }
        if (!((Object_0007F590 *)this)->func_0007F590()) {
            for (unsigned int i = 0; i < hits.otherCount; i++) {
                if (best > hits.otherItems[i].distance) {
                    best = hits.otherItems[i].distance;
                    *to = hits.otherItems[i].point;
                    path_c00 = hits.otherItems[i].path;
                    segment_be4 = hits.otherItems[i].segment;
                    distOnSeg_be8 = hits.otherItems[i].distOnSeg;
                    reverse_bec = hits.otherItems[i].reverse;
                    extra_be0 = hits.otherItems[i].extra;
                    hitKind_bdc = 0;
                    found = 1;
                }
            }
        }
        if (found) {
            return 1;
        }
    }

    Vector3 dir;
    func_0014C4C0(&dir, &pts[0], from);
    func_0014C410(&dir, &dir);
    if (data_0022FCE8.func_00018920(&shape, &pts[1], &pts[2], *(float *)(table_c90 + index_1168 * 0x98 + 0x13c), &hits,
                                    (int)&dir, 0, 0x23, -1)) {
        int found = 0;
        float best = 100.0f;
        for (unsigned int i = 0; i < hits.count; i++) {
            if (best > hits.items[i].distance) {
                best = hits.items[i].distance;
                *to = hits.items[i].point;
                path_bfc = hits.items[i].path;
                segment_be4 = hits.items[i].segment;
                distOnSeg_be8 = hits.items[i].distOnSeg;
                reverse_bec = hits.items[i].reverse;
                hitKind_bdc = 1;
                found = 1;
            }
        }
        if (!((Object_0007F590 *)this)->func_0007F590()) {
            for (unsigned int i = 0; i < hits.otherCount; i++) {
                if (best > hits.otherItems[i].distance) {
                    best = hits.otherItems[i].distance;
                    *to = hits.otherItems[i].point;
                    path_c00 = hits.otherItems[i].path;
                    segment_be4 = hits.otherItems[i].segment;
                    distOnSeg_be8 = hits.otherItems[i].distOnSeg;
                    reverse_bec = hits.otherItems[i].reverse;
                    extra_be0 = hits.otherItems[i].extra;
                    hitKind_bdc = 0;
                    found = 1;
                }
            }
        }
        if (found) {
            return 1;
        }
    }
    return 0;
}
