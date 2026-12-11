struct Vector3 {
    float x;
    float y;
    float z;
};

struct Triangle_0014BE70 {
    char unknown_00[0x30];
};

void func_0014BE70(Triangle_0014BE70 *out, const Vector3 *a, const Vector3 *b, const Vector3 *c);

struct Quad_00066BB0 {
    Vector3 v0;
    Vector3 v1;
    Vector3 v2;
    Vector3 v3;
    Vector3 normal;
    int unknown_3c;
};

struct Source_00066BB0 {
    Quad_00066BB0 *quads;
    unsigned int count;
};

struct Face_00066D80 {
    Triangle_0014BE70 front;
    Triangle_0014BE70 back;
    Vector3 normal;
};

struct Mesh_00066D80 {
    Face_00066D80 *faces;
    unsigned int count;
    int enabled;
    Mesh_00066D80 **link;
    Mesh_00066D80 *next;
};

struct Object_00065730 {
    int unknown_00;
    Mesh_00066D80 *head;
    Mesh_00066D80 **tail;

    Mesh_00066D80 *func_00066BB0(Source_00066BB0 *src, int enabled);
};

// Allocates a Mesh_00066D80 from `src`'s quads (splitting each quad into two triangles via func_0014BE70 and copying
// its normal) and appends it to the object's mesh list.
Mesh_00066D80 *Object_00065730::func_00066BB0(Source_00066BB0 *src, int enabled)
{
    Mesh_00066D80 *mesh = new Mesh_00066D80;
    mesh->faces = new Face_00066D80[src->count];
    for (unsigned int i = 0; i < src->count; i++) {
        Quad_00066BB0 *quad = &src->quads[i];
        func_0014BE70(&mesh->faces[i].front, &quad->v0, &quad->v3, &quad->v2);
        func_0014BE70(&mesh->faces[i].back, &quad->v0, &quad->v2, &quad->v1);
        mesh->faces[i].normal = quad->normal;
    }
    mesh->count = src->count;
    mesh->enabled = enabled;
    mesh->next = 0;
    // Retail walks the list with an empty loop body when enabled != 0 (0x00066C7A-0x00066C88).
    if (enabled) {
        for (Mesh_00066D80 *m = head; m; m = m->next) {
        }
    }
    *tail = mesh;
    mesh->link = tail;
    tail = &mesh->next;
    return mesh;
}
