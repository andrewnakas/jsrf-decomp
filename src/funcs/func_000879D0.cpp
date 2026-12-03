struct Vector3 {
    float x;
    float y;
    float z;
};

void func_001BAA00();
void __fastcall func_001BAA50();
void __fastcall func_001BAC00(Vector3 *out, const Vector3 *in);
void __fastcall func_001BB330(int angle);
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

struct Stats_000879D0 {
    char unknown_000[0x13c];
    float radius;
};

struct Table_000879D0 {
    char unknown_000[0x13c];
    float radius;
};

struct Entry_000879D0 {
    char unknown_00[0x98];
};

struct Object_0007F590 {
    int func_0007F590();
};

struct Object_000A1C50 {
    char unknown_000[0x1e0];
    int shape;
    char unknown_1e4[0x9ec];
    int yaw_bd0;
    char unknown_bd4[8];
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
    char unknown_c94[0x40];
    float speed_cd4;
    char unknown_cd8[0x490];
    int index_1168;

    int func_000879D0(Vector3 *to, Vector3 *from);
};

// Queries the collision world (func_00018920, mask 0x2b) along from->to oriented by yaw (+0xbd0) and speed sign
// (+0xcd4), selecting the closest path hit (checking the secondary list when not in parent state 3).
int Object_000A1C50::func_000879D0(Vector3 *to, Vector3 *from)
{
    func_001BAA00();
    func_001BB330(yaw_bd0);
    Vector3 axis;
    axis.x = 0.0f;
    axis.y = 0.0f;
    axis.z = (speed_cd4 >= 0.0f) ? 1.0f : -1.0f;
    Vector3 forward;
    func_001BAC00(&forward, &axis);
    forward.y = 0.0f;
    func_001BAA50();

    Vector3 pts[2];
    Hits_000F4390 hits;
    if ((func_0014C530(from, to) > 0.0f &&
         data_0022FCE8.func_00018920(&shape, from, to, *(float *)(table_c90 + index_1168 * 0x98 + 0x13c), &hits,
                                     (int)&forward, 0, 0x2b, -1)) ||
        (func_0014C530(&pts[0], &pts[1]) > 0.0f &&
         data_0022FCE8.func_00018920(&shape, &pts[0], &pts[1], *(float *)(table_c90 + index_1168 * 0x98 + 0x13c), &hits,
                                     (int)&forward, 0, 0x2b, -1))) {
        int found = 0;
        float best = 100.0f;
        for (unsigned int i = 0; i < hits.count; i++) {
            Hit_000F4390 *item = &hits.items[i];
            if (best > item->distance) {
                best = item->distance;
                *to = item->point;
                path_bfc = item->path;
                segment_be4 = item->segment;
                distOnSeg_be8 = item->distOnSeg;
                if (speed_cd4 >= 0.0f) {
                    reverse_bec = item->reverse;
                } else {
                    reverse_bec = !item->reverse;
                }
                hitKind_bdc = 1;
                found = 1;
            }
        }
        if (!((Object_0007F590 *)this)->func_0007F590()) {
            for (unsigned int i = 0; i < hits.otherCount; i++) {
                Hit2_000879D0 *item = &hits.otherItems[i];
                if (best > item->distance) {
                    best = item->distance;
                    *to = item->point;
                    path_c00 = item->path;
                    segment_be4 = item->segment;
                    distOnSeg_be8 = item->distOnSeg;
                    if (speed_cd4 >= 0.0f) {
                        reverse_bec = item->reverse;
                    } else {
                        reverse_bec = !item->reverse;
                    }
                    extra_be0 = item->extra;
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
