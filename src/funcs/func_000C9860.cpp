struct Vector3 {
    float x;
    float y;
    float z;
};

struct Sphere_000EC910 {
    Vector3 center;
    float radius;
};

struct Model_00018260 {
    void *unknown_00;
    unsigned int count;
    char unknown_08[0xc];
    unsigned int unknown_14;
    char unknown_18[0xc];
};

struct Face_000C9860 {
    char unknown_00[0x24];
    unsigned int flags;
    char unknown_28[4];
    Vector3 point;
    float distance;
    char unknown_3c[0xc];
    Vector3 normal;
    int unknown_54;
};

struct Edge_000C9860 {
    char unknown_00[0x48];
    unsigned int flags;
    char unknown_4c[4];
    Vector3 point;
    float distance;
    char unknown_60[0xc];
    Vector3 normal;
    char unknown_78[0xc];
};

struct Hit_00018260 {
    Face_000C9860 *faces;
    unsigned int faceCount;
    Edge_000C9860 *edges;
    unsigned int edgeCount;
};

struct Object_00016200 {
    int func_0001BE50(Model_00018260 *model, Vector3 *from, Vector3 *to, float radius, Hit_00018260 *hit, int mask,
                      int argument, int flags);
};

extern Object_00016200 data_0022FCE8;

void __fastcall func_0014C3B0(Vector3 *out, const Vector3 *a, const Vector3 *b);
void __fastcall func_0014C4C0(Vector3 *out, const Vector3 *a, const Vector3 *b);
float __fastcall func_0014C6B0(const Vector3 *v);
void __fastcall func_0014C730(Vector3 *target, Vector3 *direction, float scale);
int func_0014C7D0(float a, float b);

struct Object_000C7910 {
    char unknown_000[0x48];
    Vector3 last;
    int pitch;
    int yaw;
    char unknown_05c[0x74];
    Vector3 position;
    char unknown_0dc[0x20];
    Vector3 normal;
    char unknown_108[0xd0];
    Sphere_000EC910 sphere;
    Sphere_000EC910 sphere2;
    char unknown_1f8[0x64];
    Model_00018260 shape;

    void func_000C9860();
};

// Mode 0x17 movement step: sweeps sphere (+0x1d8) to sphere2 (+0x1e8) against shape (+0x25c), resolves wall (0x824)
// and floor/ceiling (0x41b) contacts, adjusts pitch (+0x54) and yaw (+0x58) from the displacement, and updates last (+0x48).
void Object_000C7910::func_000C9860()
{
    if (shape.count > 0 || shape.unknown_14 > 0) {
        Hit_00018260 hits;
        if (data_0022FCE8.func_0001BE50(&shape, &sphere.center, &sphere2.center, sphere.radius, &hits, 0xffff, 0, -1)) {
            Vector3 pos;
            pos.x = sphere2.center.x;
            pos.y = sphere2.center.y;
            pos.z = sphere2.center.z;
            float best = 10000.0f;
            for (unsigned int i = 0; i < hits.faceCount; i++) {
                if ((hits.faces[i].flags & 0x824) && best > hits.faces[i].distance) {
                    best = hits.faces[i].distance;
                    normal = hits.faces[i].normal;
                    func_0014C730(&pos, &hits.faces[i].normal, sphere.radius + 2.0f);
                }
            }
            for (unsigned int i = 0; i < hits.edgeCount; i++) {
                if ((hits.edges[i].flags & 0x824) && best > hits.edges[i].distance) {
                    best = hits.edges[i].distance;
                    normal = hits.edges[i].normal;
                    func_0014C730(&pos, &hits.edges[i].normal, sphere.radius + 2.0f);
                }
            }
            best = 10000.0f;
            for (unsigned int i = 0; i < hits.faceCount; i++) {
                Face_000C9860 *f = &hits.faces[i];
                if ((f->flags & 0x41b) && best > f->distance) {
                    Vector3 point = f->point;
                    func_0014C730(&point, &f->normal, sphere.radius);
                    pos.y = point.y;
                    best = f->distance;
                }
            }
            for (unsigned int i = 0; i < hits.edgeCount; i++) {
                Edge_000C9860 *e = &hits.edges[i];
                if ((e->flags & 0x41b) && best > e->distance) {
                    Vector3 point = e->point;
                    func_0014C730(&point, &e->normal, sphere.radius);
                    pos.y = point.y;
                    best = e->distance;
                }
            }
            sphere2.center.x = pos.x;
            sphere2.center.y = pos.y;
            sphere2.center.z = pos.z;
            Vector3 v1;
            func_0014C4C0(&v1, &pos, &position);
            float len = func_0014C6B0(&v1);
            Vector3 v2;
            func_0014C4C0(&v2, &pos, &sphere.center);
            pitch -= func_0014C7D0(v2.y, len);
            v2.y = 0.0f;
            Vector3 cross;
            func_0014C3B0(&cross, &v1, &v2);
            if (cross.y >= 0.0f) {
                yaw += func_0014C7D0(func_0014C6B0(&v2), len);
            } else {
                yaw -= func_0014C7D0(func_0014C6B0(&v2), len);
            }
        }
    }
    last = position;
}
