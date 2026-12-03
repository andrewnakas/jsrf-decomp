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

struct Object_0007F590 {
    int func_0007F590();
};

struct Object_000A1C50 {
    char unknown_000[0x1e0];
    int shape;
    char unknown_1e4[0x908];
    int hitKind_aec;
    int extra_af0;
    int segment_af4;
    float distOnSeg_af8;
    int reverse_afc;
    char unknown_b00[0x5c];
    void *path_b5c;
    void *path_b60;
    char unknown_b64[0x6c];
    int yaw_bd0;
    char unknown_bd4[0xbc];
    char *table_c90;
    char unknown_c94[0x40];
    float speed_cd4;
    char unknown_cd8[0x490];
    int index_1168;

    void func_00087430();
    void func_00087530();
    int func_000876C0(Vector3 *to, Vector3 *from, int flag);
};

// Queries the collision world (func_00018920, mask 0x17 or 0x37) along from->to oriented by yaw (+0xbd0) and speed
// sign (+0xcd4), picking the closest path hit into +0xaec..+0xb60 and updating via func_00087430 / func_00087530.
int Object_000A1C50::func_000876C0(Vector3 *to, Vector3 *from, int flag)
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

    int mask = flag ? 0x37 : 0x17;
    Vector3 pts[2];
    Hits_000F4390 hits;
    if ((func_0014C530(from, to) > 0.0f &&
         data_0022FCE8.func_00018920(&shape, from, to, *(float *)(table_c90 + index_1168 * 0x98 + 0x13c), &hits,
                                     (int)&forward, 0, mask, -1)) ||
        (func_0014C530(&pts[0], &pts[1]) > 0.0f &&
         data_0022FCE8.func_00018920(&shape, &pts[0], &pts[1], *(float *)(table_c90 + index_1168 * 0x98 + 0x13c), &hits,
                                     (int)&forward, 0, mask, -1))) {
        int found = 0;
        float best = 100.0f;
        for (unsigned int i = 0; i < hits.count; i++) {
            Hit_000F4390 *item = &hits.items[i];
            if (best > item->distance) {
                best = item->distance;
                *to = item->point;
                path_b5c = item->path;
                segment_af4 = item->segment;
                distOnSeg_af8 = item->distOnSeg;
                if (speed_cd4 >= 0.0f) {
                    reverse_afc = item->reverse;
                } else {
                    reverse_afc = !item->reverse;
                }
                func_00087430();
                hitKind_aec = 1;
                found = 1;
            }
        }
        if (!((Object_0007F590 *)this)->func_0007F590()) {
            for (unsigned int i = 0; i < hits.otherCount; i++) {
                if (best > hits.otherItems[i].distance) {
                    best = hits.otherItems[i].distance;
                    *to = hits.otherItems[i].point;
                    path_b60 = hits.otherItems[i].path;
                    segment_af4 = hits.otherItems[i].segment;
                    distOnSeg_af8 = hits.otherItems[i].distOnSeg;
                    if (speed_cd4 >= 0.0f) {
                        reverse_afc = hits.otherItems[i].reverse;
                    } else {
                        reverse_afc = !hits.otherItems[i].reverse;
                    }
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
