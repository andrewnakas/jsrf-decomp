struct Vector3 {
    float x;
    float y;
    float z;
};

struct Sphere_00017EC0 {
    Vector3 center;
    float radius;
};

struct Box_00017CC0 {
    Vector3 min;
    Vector3 max;
};

float __fastcall func_0014C530(const Vector3 *a, const Vector3 *b);

// The collision world (data_0022FCE8).
struct Object_00016200 {
    void func_000180C0(Sphere_00017EC0 *sphere, const Box_00017CC0 *box);
};

// Makes `sphere` the sphere around the eight corners `box` points at: their mean as the centre and the largest
// distance to one of them (func_0014C530) as the radius. Does not use `this`.
void Object_00016200::func_000180C0(Sphere_00017EC0 *sphere, const Box_00017CC0 *box)
{
    const Vector3 *corners = (const Vector3 *)box;
    sphere->center = corners[0];
    Vector3 *center = &sphere->center;
    for (unsigned int i = 1; i < 8; i++) {
        center->x += corners[i].x;
        center->y += corners[i].y;
        center->z += corners[i].z;
    }
    sphere->center.x *= 0.125f;
    sphere->center.y *= 0.125f;
    sphere->center.z *= 0.125f;
    sphere->radius = func_0014C530(&sphere->center, &corners[0]);
    for (unsigned int j = 1; j < 8; j++) {
        float distance = func_0014C530(&sphere->center, &corners[j]);
        if (distance > sphere->radius) {
            sphere->radius = distance;
        }
    }
}
