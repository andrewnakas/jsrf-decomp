struct Vector3 {
    float x;
    float y;
    float z;
};

void func_001BAA00();
void __fastcall func_001BAA50();
void __fastcall func_001BAAA0(float *vector);
void __fastcall func_001BAB20(Vector3 *out, const Vector3 *in);
void __fastcall func_001BB2E0(int angle);
void __fastcall func_001BB330(int angle);
void __fastcall func_001BB380(int angle);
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

struct Object_0007F590 {
    int func_0007F590();
};

struct ProbeData_0008C360 {
    char unknown_00[0xa8];
    Vector3 vec_a8;
    Vector3 vec_b4;
    Vector3 vec_c0;
};

struct Object_000A1C50 {
    char unknown_000[0x1e0];
    int shape;
    char unknown_1e4[0xc4];
    ProbeData_0008C360 *probe_2a8;
    char unknown_2ac[0x840];
    int hitKind_aec;
    int extra_af0;
    int segment_af4;
    float distOnSeg_af8;
    int reverse_afc;
    char unknown_b00[0x5c];
    void *path_b5c;
    void *path_b60;
    char unknown_b64[0x12c];
    char *table_c90;
    char unknown_c94[0x4d4];
    int index_1168;

    void func_00087430();
    void func_00087530();
    int func_0008C360(Vector3 *from, Vector3 *to, int *angles);
};

// Transforms three local probe offsets from probe_2a8 by (to, angles) and queries the collision world
// (func_00018920, mask 0x33) along from->pts[0], then along pts[1]->pts[2] if no hit was selected.
int Object_000A1C50::func_0008C360(Vector3 *from, Vector3 *to, int *angles)
{
    func_001BAA00();
    func_001BAAA0(&to->x);
    func_001BB2E0(angles[0]);
    func_001BB380(angles[2]);
    func_001BB330(angles[1]);
    Vector3 pts[3];
    func_001BAB20(&pts[0], &probe_2a8->vec_a8);
    func_001BAB20(&pts[1], &probe_2a8->vec_b4);
    func_001BAB20(&pts[2], &probe_2a8->vec_c0);
    func_001BAA50();

    Hits_000F4390 hits;
    if (func_0014C530(from, &pts[0]) > 0.0f &&
        data_0022FCE8.func_00018920(&shape, from, &pts[0], *(float *)(table_c90 + index_1168 * 0x98 + 0x13c), &hits,
                                    0, 0, 0x33, -1)) {
        int found = 0;
        unsigned int i;
        float best = 100.0f;
        for (i = 0; i < hits.count; i++) {
            if (best > hits.items[i].distance) {
                best = hits.items[i].distance;
                *to = hits.items[i].point;
                path_b5c = hits.items[i].path;
                segment_af4 = hits.items[i].segment;
                distOnSeg_af8 = hits.items[i].distOnSeg;
                reverse_afc = hits.items[i].reverse;
                func_00087430();
                hitKind_aec = 1;
                found = 1;
            }
        }
        if (!((Object_0007F590 *)this)->func_0007F590()) {
            for (i = 0; i < hits.otherCount; i++) {
                if (best > hits.otherItems[i].distance) {
                    best = hits.otherItems[i].distance;
                    *to = hits.otherItems[i].point;
                    path_b60 = hits.otherItems[i].path;
                    segment_af4 = hits.otherItems[i].segment;
                    distOnSeg_af8 = hits.otherItems[i].distOnSeg;
                    reverse_afc = hits.otherItems[i].reverse;
                    func_00087530();
                    extra_af0 = hits.otherItems[i].extra;
                    hitKind_aec = 0;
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
                                    (int)&dir, 0, 0x33, -1)) {
        int found = 0;
        unsigned int i;
        float best = 100.0f;
        for (i = 0; i < hits.count; i++) {
            if (best > hits.items[i].distance) {
                best = hits.items[i].distance;
                *to = hits.items[i].point;
                path_b5c = hits.items[i].path;
                segment_af4 = hits.items[i].segment;
                distOnSeg_af8 = hits.items[i].distOnSeg;
                reverse_afc = hits.items[i].reverse;
                func_00087430();
                hitKind_aec = 1;
                found = 1;
            }
        }
        if (!((Object_0007F590 *)this)->func_0007F590()) {
            for (i = 0; i < hits.otherCount; i++) {
                if (best > hits.otherItems[i].distance) {
                    best = hits.otherItems[i].distance;
                    *to = hits.otherItems[i].point;
                    path_b60 = hits.otherItems[i].path;
                    segment_af4 = hits.otherItems[i].segment;
                    distOnSeg_af8 = hits.otherItems[i].distOnSeg;
                    reverse_afc = hits.otherItems[i].reverse;
                    func_00087530();
                    extra_af0 = hits.otherItems[i].extra;
                    hitKind_aec = 0;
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
