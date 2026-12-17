struct Vector3 {
    float x;
    float y;
    float z;
};

struct Point_000C1820 {
    Vector3 pos;
    char unknown_0c[0xc];
};

struct PathData_000C1820 {
    Point_000C1820 *points;
    int count;
};

struct Path_000C1820 {
    PathData_000C1820 *path;
    Vector3 point;
    int segment;
    float distance;
    int reverse;
    int unknown_1c;
};

struct Object_00157F10 {
    int func_000C1820(Path_000C1820 *path, float step, Vector3 *direction);
};

void __fastcall func_0014C410(Vector3 *out, const Vector3 *in);
void __fastcall func_0014C4C0(Vector3 *out, const Vector3 *from, const Vector3 *to);
float __fastcall func_0014C530(const Vector3 *a, const Vector3 *b);
void __fastcall func_0014C730(Vector3 *target, Vector3 *direction, float scale);

// Advances `path` along its polyline by `step` (respecting `path->reverse`), updating `path->point`, `path->segment`,
// `path->distance`, and writing the unit tangent into `*direction`. Returns 1 if the step went past either end.
int Object_00157F10::func_000C1820(Path_000C1820 *path, float step, Vector3 *direction)
{
    Vector3 dir;
    Vector3 pos;
    Point_000C1820 *points = path->path->points;
    int count = path->path->count;
    float t = path->distance;
    int segment = path->segment;
    int done = 0;
    pos = path->point;

    float segLen = func_0014C530(&points[segment - 1].pos, &points[segment].pos);
    float remain;
    int dirStep;
    if (path->reverse)
    {
        dirStep = -1;
        remain = (1.0f - t) * segLen + step;
    }
    else
    {
        remain = segLen * t + step;
        dirStep = 1;
    }

    do
    {
        if (remain > segLen)
        {
            segment += dirStep;
            if (segment <= 0)
            {
                pos = points[0].pos;
                func_0014C4C0(&dir, &points[1].pos, &points[0].pos);
                func_0014C410(&dir, &dir);
                func_0014C730(&pos, &dir, remain - segLen);
                done = 1;
                break;
            }
            if (segment >= count)
            {
                pos = points[count - 1].pos;
                func_0014C4C0(&dir, &points[count - 1].pos, &points[count - 2].pos);
                func_0014C410(&dir, &dir);
                func_0014C730(&pos, &dir, remain - segLen);
                done = 1;
                break;
            }
            remain -= segLen;
            segLen = func_0014C530(&points[segment - 1].pos, &points[segment].pos);
            t = remain / segLen;
        }
        else if (remain < 0.0f)
        {
            segment -= dirStep;
            if (segment <= 0)
            {
                pos = points[0].pos;
                func_0014C4C0(&dir, &points[1].pos, &points[0].pos);
                func_0014C410(&dir, &dir);
                func_0014C730(&pos, &dir, -remain);
                done = 1;
                break;
            }
            if (segment >= count)
            {
                pos = points[count - 1].pos;
                func_0014C4C0(&dir, &points[count - 1].pos, &points[count - 2].pos);
                func_0014C410(&dir, &dir);
                func_0014C730(&pos, &dir, remain);
                done = 1;
                break;
            }
            segLen = func_0014C530(&points[segment - 1].pos, &points[segment].pos);
            remain = remain + segLen;
            t = remain / segLen;
        }
        else
        {
            t = remain / segLen;
        }
        func_0014C4C0(&dir, &points[segment].pos, &points[segment - 1].pos);
        if (path->reverse)
        {
            t = 1.0f - t;
        }
        pos = points[segment - 1].pos;
        func_0014C730(&pos, &dir, t);
        func_0014C410(&dir, &dir);
    } while (remain > segLen);

    path->point = pos;
    path->segment = segment;
    path->distance = t;
    *direction = dir;
    return done;
}
