struct Vector3 {
    float x;
    float y;
    float z;
};

void __fastcall func_0014C300(Vector3 *out, const Vector3 *a, const Vector3 *b);
void __fastcall func_0014C410(Vector3 *out, const Vector3 *in);
void __fastcall func_0014C4C0(Vector3 *out, const Vector3 *from, const Vector3 *to);
float __fastcall func_0014C530(const Vector3 *a, const Vector3 *b);

struct Object_000A1C50 {
    void func_0007EDC0(Vector3 *out, int path, int index, int count);
    void func_00082CA0(Vector3 *out, Vector3 *a, int b, int c, int d, float e, int f, float g);
};

// Samples a point along the grind/path polyline at distance `g` from `a`, stepping forward (`f != 0`) or backward
// (`f == 0`) from segment index `d` via func_0007EDC0 and interpolating along the unit segment direction.
void Object_000A1C50::func_00082CA0(Vector3 *out, Vector3 *a, int b, int c, int d, float e, int f, float g)
{
    Vector3 dir;
    Vector3 p0;
    Vector3 p1;
    if (f) {
        int idx = d;
        func_0007EDC0(&p0, b, idx, c);
        while (!(func_0014C530(&p0, a) > g)) {
            idx++;
            func_0007EDC0(&p0, b, idx, c);
        }
        if (idx == d) {
            do {
                idx--;
                func_0007EDC0(&p1, b, idx, c);
            } while (func_0014C530(&p1, &p0) < 0.1f);
            func_0014C4C0(&dir, &p0, &p1);
            func_0014C410(&dir, &dir);
            dir.x *= g;
            dir.y *= g;
            dir.z *= g;
            func_0014C300(out, a, &dir);
        } else {
            do {
                idx--;
                func_0007EDC0(&p1, b, idx, c);
            } while (func_0014C530(&p1, &p0) < 0.1f);
            func_0014C4C0(&dir, &p0, &p1);
            func_0014C410(&dir, &dir);
            float d1 = func_0014C530(&p1, a);
            float d0 = func_0014C530(&p0, a);
            float segLen = func_0014C530(&p1, &p0);
            float scale = (g - d1) * segLen / (d0 - d1);
            dir.x *= scale;
            dir.y *= scale;
            dir.z *= scale;
            func_0014C300(out, &p1, &dir);
        }
    } else {
        d--;
        int idx = d;
        func_0007EDC0(&p0, b, idx, c);
        while (!(func_0014C530(&p0, a) > g)) {
            idx--;
            func_0007EDC0(&p0, b, idx, c);
        }
        if (idx == d) {
            do {
                idx++;
                func_0007EDC0(&p1, b, idx, c);
            } while (func_0014C530(&p1, &p0) < 0.1f);
            func_0014C4C0(&dir, &p0, &p1);
            func_0014C410(&dir, &dir);
            dir.x *= g;
            dir.y *= g;
            dir.z *= g;
            func_0014C300(out, a, &dir);
        } else {
            do {
                idx++;
                func_0007EDC0(&p1, b, idx, c);
            } while (func_0014C530(&p1, &p0) < 0.1f);
            func_0014C4C0(&dir, &p0, &p1);
            func_0014C410(&dir, &dir);
            float d1 = func_0014C530(&p1, a);
            float d0 = func_0014C530(&p0, a);
            float segLen = func_0014C530(&p1, &p0);
            float scale = (g - d1) * segLen / (d0 - d1);
            dir.x *= scale;
            dir.y *= scale;
            dir.z *= scale;
            func_0014C300(out, &p1, &dir);
        }
    }
}
