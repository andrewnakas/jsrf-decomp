struct Vector3 {
    float x;
    float y;
    float z;
};

struct Triangle_000881C0 {
    Vector3 v[3];
};

struct Object_000A1C50 {
    void func_000881C0(Vector3 *out, const Triangle_000881C0 *a, const Triangle_000881C0 *b, const Vector3 *point);
};

void Object_000A1C50::func_000881C0(Vector3 *out, const Triangle_000881C0 *a, const Triangle_000881C0 *b, const Vector3 *point)
{
    Vector3 e1;
    e1.x = a->v[1].x - a->v[0].x;
    e1.y = a->v[1].y - a->v[0].y;
    e1.z = a->v[1].z - a->v[0].z;

    Vector3 e2;
    e2.x = a->v[2].x - a->v[0].x;
    e2.y = a->v[2].y - a->v[0].y;
    e2.z = a->v[2].z - a->v[0].z;

    Vector3 p;
    p.x = point->x - a->v[0].x;
    p.y = point->y - a->v[0].y;
    p.z = point->z - a->v[0].z;

    float u;
    float v;
    float det = e2.z * e1.x - e2.x * e1.z;
    if ((det < 0.0f ? -det : det) > 1.0f) {
        float inv = 1.0f / det;
        u = (p.x * e2.z - p.z * e2.x) * inv;
        v = (p.z * e1.x - p.x * e1.z) * inv;
    } else {
        det = e2.y * e1.x - e2.x * e1.y;
        if ((det < 0.0f ? -det : det) > 1.0f) {
            float inv = 1.0f / det;
            u = (p.x * e2.y - p.y * e2.x) * inv;
            v = (p.y * e1.x - p.x * e1.y) * inv;
        } else {
            det = e2.z * e1.y - e2.y * e1.z;
            if ((det < 0.0f ? -det : det) > 1.0f) {
                float inv = 1.0f / det;
                u = (p.y * e2.z - p.z * e2.y) * inv;
                v = (p.z * e1.y - p.y * e1.z) * inv;
            }
        }
    }

    Vector3 be1;
    be1.x = b->v[1].x - b->v[0].x;
    be1.y = b->v[1].y - b->v[0].y;
    be1.z = b->v[1].z - b->v[0].z;

    Vector3 be2;
    be2.x = b->v[2].x - b->v[0].x;
    be2.y = b->v[2].y - b->v[0].y;
    be2.z = b->v[2].z - b->v[0].z;

    Vector3 mapped;
    mapped.x = b->v[0].x + (be1.x * u + be2.x * v);
    mapped.y = b->v[0].y + (be1.y * u + be2.y * v);
    mapped.z = b->v[0].z + (be1.z * u + be2.z * v);

    out->x = mapped.x - point->x;
    out->y = mapped.y - point->y;
    out->z = mapped.z - point->z;
}
