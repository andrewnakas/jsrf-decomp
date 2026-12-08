struct Vector3 {
    float x;
    float y;
    float z;
};

void __fastcall func_0014C410(Vector3 *out, const Vector3 *in);

// The class whose table is at 0x1CB040.
struct Object_00062390 {
    Vector3 *func_0005FDB0(Vector3 *out, Vector3 direction);
};

// Puts into `out` (and returns it) a unit vector at right angles to the direction: (1, -x/y, 0) when y is not 0,
// else (1, 0, -x/z) when z is not 0, else (y/x times -0, 1, 0) when x is not 0, else 0 (normalized by
// func_0014C410).
Vector3 *Object_00062390::func_0005FDB0(Vector3 *out, Vector3 direction)
{
    Vector3 v;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    if (direction.y != 0.0f) {
        v.x = 1.0f;
        v.y = direction.x / direction.y * -1.0f;
        v.z = 0.0f;
    } else if (direction.z != 0.0f) {
        v.y = 0.0f;
        v.x = 1.0f;
        v.z = direction.x / direction.z * -1.0f;
    } else if (direction.x != 0.0f) {
        v.y = 1.0f;
        v.x = direction.y / direction.x * (-1.0f * 0.0f);
        v.z = 0.0f;
    }
    func_0014C410(&v, &v);
    *out = v;
    return out;
}
