struct Vector3 {
    float x;
    float y;
    float z;
};

void __fastcall func_0014C410(Vector3 *out, const Vector3 *in);
int func_0014C7D0(float x, float z);
float __fastcall func_0014C800(const Vector3 *a, const Vector3 *b);
float func_0014C820(float x);
void __fastcall func_001BB2E0(int angle);
void __fastcall func_001BB330(int angle);

struct Object_000A1C50 {
    int func_000827B0(Vector3 *dir, Vector3 *up, int force, int flag);
};

// Rotates the current matrix to align with `dir` (applying yaw via func_001BB330 and pitch via func_001BB2E0);
// uses -up for yaw and returns 1 when forced or when |dot(norm(dir), +Y)| > 0.985 with `flag` set, else returns 0.
int Object_000A1C50::func_000827B0(Vector3 *dir, Vector3 *up, int force, int flag)
{
    Vector3 norm;
    Vector3 axis;
    norm = *dir;
    func_0014C410(&norm, &norm);
    axis.x = 0.0f;
    axis.y = 1.0f;
    axis.z = 0.0f;
    double absDot = (func_0014C800(&norm, &axis) < 0.0f)
        ? -func_0014C800(&norm, &axis)
        : func_0014C800(&norm, &axis);
    int yaw;
    int pitch;
    int result;
    if ((absDot > 0.985 && flag) || force) {
        pitch = -func_0014C7D0(dir->y, func_0014C820(dir->x * dir->x + dir->z * dir->z));
        yaw = func_0014C7D0(-up->x, -up->z);
        result = 1;
    } else {
        pitch = -func_0014C7D0(dir->y, func_0014C820(dir->x * dir->x + dir->z * dir->z));
        yaw = func_0014C7D0(dir->x, dir->z);
        result = 0;
    }
    func_001BB330(yaw);
    func_001BB2E0(pitch);
    return result;
}
