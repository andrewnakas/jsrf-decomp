struct Vector3 {
    float x;
    float y;
    float z;
};

float __fastcall func_0014C530(const Vector3 *a, const Vector3 *b);

struct Object_000A1C50 {
    void func_0007EDC0(Vector3 *out, int path, int index, int count);
    void func_000828F0(Vector3 *out, int a, int b, int *c, int *d, int e, float f);
};

// Advances or retreats along a polyline by distance `f` from segment `*c` and fractional parameter `*(float *)d`,
// updating `*c`, `*(float *)d`, and the interpolated position `out`.
void Object_000A1C50::func_000828F0(Vector3 *out, int a, int b, int *c, int *d, int e, float f)
{
    Vector3 p0;
    Vector3 p1;
    int idx = *c;
    float t = *(float *)d;
    if (e) {
        func_0007EDC0(&p0, a, idx - 1, b);
        func_0007EDC0(&p1, a, idx, b);
        float segLen = func_0014C530(&p0, &p1);
        float rem = (1.0f - t) * segLen + f;
        int prevIdx = idx - 1;
        do {
            if (rem > segLen) {
                rem -= segLen;
                idx--;
                prevIdx--;
                func_0007EDC0(&p0, a, prevIdx, b);
                func_0007EDC0(&p1, a, idx, b);
                segLen = func_0014C530(&p0, &p1);
            } else if (rem < 0.0f) {
                idx++;
                prevIdx++;
                if (idx < b) {
                    func_0007EDC0(&p0, a, prevIdx, b);
                    func_0007EDC0(&p1, a, idx, b);
                    segLen = func_0014C530(&p0, &p1);
                    rem += segLen;
                } else {
                    rem = -rem;
                }
            }
            if (segLen > 0.0f) {
                t = 1.0f - rem / segLen;
            } else {
                t = 1.0f;
            }
            func_0007EDC0(&p0, a, prevIdx, b);
            func_0007EDC0(&p1, a, idx, b);
            out->x = (p1.x - p0.x) * t + p0.x;
            out->y = (p1.y - p0.y) * t + p0.y;
            out->z = (p1.z - p0.z) * t + p0.z;
        } while (rem > segLen || rem < 0.0f);
    } else {
        func_0007EDC0(&p0, a, idx - 1, b);
        func_0007EDC0(&p1, a, idx, b);
        float segLen = func_0014C530(&p0, &p1);
        float rem = segLen * t + f;
        int prevIdx = idx - 1;
        do {
            if (rem > segLen) {
                rem -= segLen;
                idx++;
                prevIdx++;
                func_0007EDC0(&p0, a, prevIdx, b);
                func_0007EDC0(&p1, a, idx, b);
                segLen = func_0014C530(&p0, &p1);
            } else if (rem < 0.0f) {
                idx--;
                prevIdx--;
                if (idx > 0) {
                    func_0007EDC0(&p0, a, prevIdx, b);
                    func_0007EDC0(&p1, a, idx, b);
                    segLen = func_0014C530(&p0, &p1);
                    rem += segLen;
                } else {
                    rem = -rem;
                }
            }
            if (segLen > 0.0f) {
                t = rem / segLen;
            } else {
                t = 0.0f;
            }
            func_0007EDC0(&p0, a, prevIdx, b);
            func_0007EDC0(&p1, a, idx, b);
            out->x = (p1.x - p0.x) * t + p0.x;
            out->y = (p1.y - p0.y) * t + p0.y;
            out->z = (p1.z - p0.z) * t + p0.z;
        } while (rem > segLen || rem < 0.0f);
    }
    *c = idx;
    *(float *)d = t;
}
