struct Vector3 {
    float x;
    float y;
    float z;
};

// A rotation as a quaternion: w first.
struct Quaternion_00060220 {
    float w;
    float x;
    float y;
    float z;
};

float func_0014C820(float value);
void func_001BAA00();
void __fastcall func_001BAA50();
void __fastcall func_001BAC00(Vector3 *out, const Vector3 *in);
void __fastcall func_001BB7C0(Quaternion_00060220 *rotation);

// The 15-bit pseudo-random generator (data_00251F28, data_00257C80).
struct Object_00066980 {
    float func_00066950();
};

extern Object_00066980 data_00251F28;

// The class whose table is at 0x1CB040.
struct Object_00062390 {
    char unknown_000[0x120];
    float angle;
    char unknown_124[0x158];
    Vector3 position;
    char unknown_288[0xf0];
    float radiusMax;
    float radiusMin;
    float angleMin;
    float angleMax;
    char unknown_388[0x3dc];
    int spin;
    char unknown_768[0x10];
    int local;

    Vector3 *func_0005FDB0(Vector3 *out, Vector3 direction);
    Quaternion_00060220 *func_00060220(Quaternion_00060220 *out, Vector3 axis, float degrees);
    Vector3 *func_00061C10(Vector3 *out, Vector3 direction);
};

// Puts into `out` (and returns it) a random emission point: a point at a random distance (between the two radius
// limits) at right angles to the direction, turned about the direction by a random angle, when +0x764 is
// set also turned by a random whole-turn angle about a perpendicular axis, and moved to the position unless +0x778.
Vector3 *Object_00062390::func_00061C10(Vector3 *out, Vector3 direction)
{
    Vector3 point;
    point.x = 0.0f;
    point.y = 0.0f;
    point.z = 0.0f;
    float radius = data_00251F28.func_00066950() * (radiusMax - radiusMin) + radiusMin;
    float x = direction.x;
    float y = direction.y;
    float z = direction.z;
    if (y != 0.0f) {
        point.x = func_0014C820((radius * radius) * y * y / (x * x + y * y));
        point.z = 0.0f;
        point.y = x / y * point.x * -1.0f;
    } else if (z != 0.0f) {
        point.x = func_0014C820((radius * radius) * z * z / (z * z + x * x));
        point.y = 0.0f;
        point.z = x / z * point.x * -1.0f;
    } else if (x != 0.0f) {
        point.y = func_0014C820((radius * radius) * x * x / (x * x + y * y));
        point.z = 0.0f;
        point.x = y / x * point.y * -1.0f;
    }

    float degrees = data_00251F28.func_00066950() * (angleMax - angleMin) + angleMin;
    Quaternion_00060220 made;
    Quaternion_00060220 rotation = *func_00060220(&made, direction, degrees);
    angle = degrees;
    func_001BAA00();
    func_001BB7C0(&rotation);
    func_001BAC00(&point, &point);
    func_001BAA50();

    if (spin) {
        Vector3 normal;
        direction = *func_0005FDB0(&normal, direction);
        degrees = data_00251F28.func_00066950() * 360.0f;
        rotation = *func_00060220(&made, direction, degrees);
        func_001BAA00();
        func_001BB7C0(&rotation);
        func_001BAC00(&point, &point);
        func_001BAA50();
    }

    if (!local) {
        point.x += position.x;
        point.y += position.y;
        point.z += position.z;
    }
    *out = point;
    return out;
}
