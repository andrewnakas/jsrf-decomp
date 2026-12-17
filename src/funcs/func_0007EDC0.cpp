struct Vector3 {
    float x;
    float y;
    float z;
};

void __fastcall func_0014C300(Vector3 *out, const Vector3 *a, const Vector3 *b);
void __fastcall func_0014C410(Vector3 *out, const Vector3 *in);
void __fastcall func_0014C4C0(Vector3 *out, const Vector3 *a, const Vector3 *b);
float __fastcall func_0014C6B0(const Vector3 *v);

struct Point_0007EDC0 {
    Vector3 pos;
    char unknown_0c[0xc];
};

struct Object_000A1C50 {
    void func_0007EDC0(Vector3 *out, int array, int index, int count);
};

// Fetches point `index` from the 0x18-byte polyline array; when out of bounds (< 0 or >= count), extrapolates
// linearly by 100.0 units per step along the first/last non-degenerate edge (length >= 0.1).
void Object_000A1C50::func_0007EDC0(Vector3 *out, int array, int index, int count)
{
    Point_0007EDC0 *pts = (Point_0007EDC0 *)array;
    Vector3 diff;
    if (index < 0) {
        int j = 1;
        do {
            func_0014C4C0(&diff, &pts[0].pos, &pts[j].pos);
            j++;
        } while (func_0014C6B0(&diff) < 0.1f);
        func_0014C410(&diff, &diff);
        diff.x *= ((float)(-index) * 100.0f);
        diff.y *= ((float)(-index) * 100.0f);
        diff.z *= ((float)(-index) * 100.0f);
        func_0014C300(out, &pts[0].pos, &diff);
    } else if (index >= count) {
        int j = count - 2;
        do {
            func_0014C4C0(&diff, &pts[count - 1].pos, &pts[j].pos);
            j--;
        } while (func_0014C6B0(&diff) < 0.1f);
        func_0014C410(&diff, &diff);
        diff.x *= ((float)(index - count + 1) * 100.0f);
        diff.y *= ((float)(index - count + 1) * 100.0f);
        diff.z *= ((float)(index - count + 1) * 100.0f);
        func_0014C300(out, &pts[count - 1].pos, &diff);
    } else {
        *out = pts[index].pos;
    }
}
