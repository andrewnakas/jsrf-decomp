struct Vector3 {
    float x;
    float y;
    float z;
};

struct Entry_000179B0 {
    int unknown_00;
    int values_04[2];
    int index_0c;
    char unknown_10[0x18];
    int count_28;
};

struct Object_00016200 {
    Entry_000179B0 *func_000179B0(int key);
};

extern Object_00016200 data_0022FCE8;

float __fastcall func_0014C530(const Vector3 *a, const Vector3 *b);
int func_0014C7D0(float x, float z);

struct Path_0008CB40 {
    int base;
    int count;
};

// The point at `t` between two points.
inline void interpolate(Vector3 *out, const Vector3 &a, const Vector3 &b, const float &t)
{
    out->x = (b.x - a.x) * t + a.x;
    out->y = (b.y - a.y) * t + a.y;
    out->z = (b.z - a.z) * t + a.z;
}

// The player (object 0x2c).
struct Object_000A1C50 {
    char unknown_000[0x190];
    Vector3 vec_190;
    int value_19c;
    char unknown_1a0[0xc];
    Vector3 vec_1ac;
    char unknown_1b8[0xa20];
    int onRail_bd8;
    int hitKind_bdc;
    int extra_be0;
    int segment_be4;
    float distOnSeg_be8;
    int reverse_bec;
    Vector3 pos_bf0;
    Path_0008CB40 *path_bfc;
    char unknown_c00[0xd4];
    float speed_cd4;

    void func_0007EDC0(Vector3 *out, int base, int index, int count);
    int func_00087C70(Vector3 *from, Vector3 *to, Vector3 *unused);
    int func_0008CB40(Vector3 *out);

    // Moves back along the rail by speed_cd4 from segment_be4 / distOnSeg_be8, through as many segments as it takes;
    // pts, diff, remain and segLen are the caller's work space. Returns 1 if it stops inside
    // the rail (0 < segment < count), else 0.
    __forceinline int slideBack(Vector3 *out, int base, int count, int &angle, Vector3 *pts, Vector3 &diff,
                                float &remain, float &segLen)
    {
        int seg = segment_be4;
        if (seg > 0)
        {
            func_0007EDC0(&pts[0], base, seg - 1, count);
            func_0007EDC0(&pts[1], base, seg, count);
            segLen = func_0014C530(&pts[0], &pts[1]);
            remain = (1.0f - distOnSeg_be8) * segLen + speed_cd4;
            do
            {
                if (remain > segLen)
                {
                    remain -= segLen;
                    seg--;
                    func_0007EDC0(&pts[0], base, seg - 1, count);
                    func_0007EDC0(&pts[1], base, seg, count);
                    segLen = func_0014C530(&pts[0], &pts[1]);
                }
                else if (remain < 0.0f)
                {
                    seg++;
                    func_0007EDC0(&pts[0], base, seg - 1, count);
                    func_0007EDC0(&pts[1], base, seg, count);
                    segLen = func_0014C530(&pts[0], &pts[1]);
                    remain += segLen;
                }
                if (segLen > 0.0f)
                {
                    distOnSeg_be8 = 1.0f - remain / segLen;
                }
                else
                {
                    distOnSeg_be8 = 1.0f;
                }
                segment_be4 = seg;
                func_0007EDC0(&pts[0], base, seg - 1, count);
                func_0007EDC0(&pts[1], base, seg, count);
                interpolate(out, pts[0], pts[1], distOnSeg_be8);
                float dx = pts[0].x - pts[1].x;
                float dz = pts[0].z - pts[1].z;
                diff.x = dx;
                diff.z = dz;
                angle = func_0014C7D0(diff.x, diff.z);
            } while (remain > segLen || remain < 0.0f);
            if (seg > 0 && seg < count)
            {
                return 1;
            }
        }
        return 0;
    }

    // The same, forward along the rail.
    __forceinline int slideForward(Vector3 *out, int base, int count, int &angle, Vector3 *pts, Vector3 &diff,
                                   float &remain, float &segLen)
    {
        int seg = segment_be4;
        if (seg < count)
        {
            func_0007EDC0(&pts[0], base, seg - 1, count);
            func_0007EDC0(&pts[1], base, seg, count);
            segLen = func_0014C530(&pts[0], &pts[1]);
            remain = distOnSeg_be8 * segLen + speed_cd4;
            do
            {
                if (remain > segLen)
                {
                    remain -= segLen;
                    seg++;
                    func_0007EDC0(&pts[0], base, seg - 1, count);
                    func_0007EDC0(&pts[1], base, seg, count);
                    segLen = func_0014C530(&pts[0], &pts[1]);
                }
                else if (remain < 0.0f)
                {
                    seg--;
                    func_0007EDC0(&pts[0], base, seg - 1, count);
                    func_0007EDC0(&pts[1], base, seg, count);
                    segLen = func_0014C530(&pts[0], &pts[1]);
                    remain += segLen;
                }
                if (segLen > 0.0f)
                {
                    distOnSeg_be8 = remain / segLen;
                }
                else
                {
                    distOnSeg_be8 = 0.0f;
                }
                segment_be4 = seg;
                func_0007EDC0(&pts[0], base, seg - 1, count);
                func_0007EDC0(&pts[1], base, seg, count);
                interpolate(out, pts[0], pts[1], distOnSeg_be8);
                float dx = pts[1].x - pts[0].x;
                float dz = pts[1].z - pts[0].z;
                diff.x = dx;
                diff.z = dz;
                angle = func_0014C7D0(diff.x, diff.z);
            } while (remain > segLen || remain < 0.0f);
            if (seg > 0 && seg < count)
            {
                return 1;
            }
        }
        return 0;
    }
};

// Advances along the current grind rail path in forward or reverse direction by speed_cd4, updating segment_be4,
// distOnSeg_be8, pos_bf0, and *out, and querying func_00087C70 when running past either end of the rail.
int Object_000A1C50::func_0008CB40(Vector3 *out)
{
    int angle;
    Vector3 diff;
    Vector3 pts[2];
    int base;
    int count;
    float remain;
    float segLen;
    Vector3 from = pos_bf0;
    vec_190.x = 0.0f;
    vec_190.y = 0.0f;
    vec_190.z = 0.0f;
    value_19c = 0;
    vec_1ac.x = 0.0f;
    vec_1ac.y = 0.0f;
    vec_1ac.z = 0.0f;
    if (hitKind_bdc)
    {
        base = path_bfc->base;
        count = path_bfc->count;
    }
    else
    {
        Entry_000179B0 *entry = data_0022FCE8.func_000179B0(extra_be0);
        base = entry->values_04[entry->index_0c];
        count = entry->count_28;
    }
    *out = from;
    int onRail;
    if (reverse_bec)
    {
        onRail = slideBack(out, base, count, angle, pts, diff, remain, segLen);
    }
    else
    {
        onRail = slideForward(out, base, count, angle, pts, diff, remain, segLen);
    }
    if (!onRail)
    {
        onRail = func_00087C70(&from, out, (Vector3 *)&angle);
    }
    if (onRail)
    {
        onRail_bd8 = 1;
        pos_bf0 = *out;
        return angle;
    }
    onRail_bd8 = 0;
    return angle;
}
