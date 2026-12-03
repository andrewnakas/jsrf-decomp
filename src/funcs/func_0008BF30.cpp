struct Vector3 {
    float x;
    float y;
    float z;
};

void func_001BAA00();
void __fastcall func_001BAA50();
void func_001BAA60(float x, float y, float z);
void __fastcall func_001BAAA0(float *vector);
void __fastcall func_001BAB20(Vector3 *out, const Vector3 *in);
void __fastcall func_001BAC00(Vector3 *out, const Vector3 *in);
void __fastcall func_001BB2E0(int angle);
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
    char unknown_1e4[0x8d0];
    float prevY_ab4;
    char unknown_ab8[8];
    int pitch_ac0;
    char unknown_ac4[0x28];
    int hitKind_aec;
    int extra_af0;
    int segment_af4;
    float distOnSeg_af8;
    int reverse_afc;
    char unknown_b00[0x34];
    int flag_b34;
    char unknown_b38[0x24];
    void *path_b5c;
    void *path_b60;
    char unknown_b64[0x12c];
    char *table_c90;
    char unknown_c94[0x14];
    float posY_ca8;
    char unknown_cac[0x14];
    int yaw_cc0;
    char unknown_cc4[0x10];
    float speed_cd4;
    char unknown_cd8[0x490];
    int index_1168;

    void func_00087430();
    void func_00087530();
    int func_0008BF30(Vector3 *to, int *angles, Vector3 *from);
};

// Queries the collision world (func_00018920, mask 0x33 or 0x3f) along from->to and forward-offset copies
// transformed by yaw (+0xcc0) and pitch (-+0xac0), selecting the closest path hit into +0xaec..+0xb60.
int Object_000A1C50::func_0008BF30(Vector3 *to, int *angles, Vector3 *from)
{
    Vector3 pts[2];
    Vector3 forward;
    {
        func_001BAA00();
        func_001BAAA0(&from->x);
        func_001BB330(yaw_cc0);
        func_001BB2E0(-pitch_ac0);
        Vector3 axis;
        axis.x = 0.0f;
        axis.y = 0.0f;
        axis.z = (speed_cd4 >= 0.0f) ? 1.0f : -1.0f;
        func_001BAC00(&forward, &axis);
        forward.y = 0.0f;
        if (speed_cd4 >= 0.0f) {
            func_001BAA60(0.0f, 0.0f, *(float *)(table_c90 + (index_1168 + 2) * 0x98));
        } else {
            func_001BAA60(0.0f, 0.0f, -*(float *)(table_c90 + (index_1168 + 2) * 0x98));
        }
        func_001BAB20(&pts[0], 0);
        func_001BAA50();
    }
    {
        func_001BAA00();
        func_001BAAA0(&to->x);
        func_001BB330(yaw_cc0);
        func_001BB2E0(-pitch_ac0);
        if (speed_cd4 >= 0.0f) {
            func_001BAA60(0.0f, 0.0f, *(float *)(table_c90 + (index_1168 + 2) * 0x98));
        } else {
            func_001BAA60(0.0f, 0.0f, -*(float *)(table_c90 + (index_1168 + 2) * 0x98));
        }
        func_001BAB20(&pts[1], 0);
        func_001BAA50();
    }

    Vector3 up;
    up.x = 0.0f;
    up.z = 0.0f;
    up.y = -1.0f;
    if (!(posY_ca8 < prevY_ab4)) {
        up.y = 1.0f;
    }

    int mask = flag_b34 ? 0x33 : 0x3f;
    Hits_000F4390 hits;
    if ((func_0014C530(from, to) > 0.0f &&
         data_0022FCE8.func_00018920(&shape, from, to, *(float *)(table_c90 + index_1168 * 0x98 + 0x13c), &hits,
                                     (int)&forward, (int)&up, mask, -1)) ||
        (func_0014C530(&pts[0], &pts[1]) > 0.0f &&
         data_0022FCE8.func_00018920(&shape, &pts[0], &pts[1], *(float *)(table_c90 + index_1168 * 0x98 + 0x13c), &hits,
                                     (int)&forward, (int)&up, mask, -1))) {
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
