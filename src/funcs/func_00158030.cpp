/* sym: ?func_00157F10@Object_001E1498@@UAGJK@Z = 0x00158030 */
// func_00158030 with its two helpers, one source in each of the three units. func_00157E20 and func_00157E80 are static
// and called only from func_00158030 (one call and three; the position loop has func_00157E20 expanded in line), so the
// compiler picks their argument registers itself, as retail's link-time code generation did. Each unit is credited for
// its own function.
extern "C" void *memset(void *destination, int value, unsigned int size);

struct Vector3 {
    float x;
    float y;
    float z;
};

// One vertex unpacked from a flexible vertex buffer by func_00157E20: the position and the diffuse colour.
struct Vertex_00157E20 {
    unsigned long position[3];
    unsigned long unknown_0C;
    unsigned long diffuse;
};

// A 0x14-byte face record: its three vertex indices with the first repeated, then the face normal.
struct Face_00157E80 {
    unsigned short index[4];
    Vector3 normal;
};

// One 0x10-byte point of the position table: the position read by func_00186AD0.
struct Point_00158030 {
    Vector3 position;
    unsigned long unknown_0C;
};

// One 0x20-byte face record of the cleared block: doubled vertex indices (the first repeated), the faces
// across its three edges (func_00157E80), a zero word and the face normal.
struct Edge_00158030 {
    unsigned short index[4];
    unsigned short adjacent[3];
    unsigned short zero;
    Vector3 normal;
    unsigned long unknown_1C;
};

// What slot 3 builds from: a vertex stream in flexible vertex format, its count, format and stride, and a list
// of 16-bit indices (three per triangle) with their count. The word at +0x18 must be 0.
struct Mesh_00158030 {
    const unsigned char *vertices;
    unsigned long vertexCount;
    unsigned long fvf;
    unsigned long stride;
    const unsigned short *indices;
    unsigned long indexCount;
    unsigned long unknown_18;
};

struct VertexBuffer {
    virtual void __stdcall slot0();
    virtual void __stdcall slot1();
    virtual unsigned long __stdcall slot2();
    virtual void __stdcall slot3();
    virtual long __stdcall slot4(void **data, unsigned long flags);
    virtual long __stdcall slot5();
    virtual long __stdcall slot6(void **data, unsigned long flags);
    virtual long __stdcall slot7();
};

// An entry of the shadow table (0x14 bytes).
struct ShadowHolder {
    VertexBuffer *buffer;
    void *data_04;
    unsigned long count;
    void *data_0C;
    unsigned long drawn;
};

struct Interface_00265110 {
    virtual void __stdcall slot0();
    virtual void __stdcall slot1();
    virtual void __stdcall slot2();
    virtual void __stdcall slot3();
    virtual void __stdcall slot4();
    virtual void __stdcall slot5();
    virtual void __stdcall slot6();
    virtual void __stdcall slot7();
    virtual void __stdcall slot8();
    virtual void __stdcall slot9();
    virtual void __stdcall slot10();
    virtual void __stdcall slot11();
    virtual void __stdcall slot12();
    virtual void __stdcall slot13();
    virtual void __stdcall slot14();
    virtual void __stdcall slot15();
    virtual void __stdcall slot16();
    virtual void __stdcall slot17();
    virtual void __stdcall slot18();
    virtual void __stdcall slot19();
    virtual void __stdcall slot20();
    virtual void __stdcall slot21();
    virtual void __stdcall slot22();
    virtual void __stdcall slot23();
    virtual void __stdcall slot24();
    virtual void __stdcall slot25();
    virtual void __stdcall slot26();
    virtual void __stdcall slot27();
    virtual void __stdcall slot28();
    virtual void __stdcall slot29();
    virtual void __stdcall slot30();
    virtual void __stdcall slot31();
    virtual void __stdcall slot32();
    virtual void __stdcall slot33();
    virtual void __stdcall slot34();
    virtual void __stdcall slot35();
    virtual void __stdcall slot36();
    virtual void __stdcall slot37();
    virtual void __stdcall slot38();
    virtual void __stdcall slot39();
    virtual void __stdcall slot40();
    virtual void __stdcall slot41();
    virtual void __stdcall slot42();
    virtual void __stdcall slot43();
    virtual void __stdcall slot44();
    virtual void __stdcall slot45();
    virtual void __stdcall slot46();
    virtual void __stdcall slot47();
    virtual void __stdcall slot48();
    virtual void __stdcall slot49();
    virtual void __stdcall slot50();
    virtual void __stdcall slot51();
    virtual void __stdcall slot52();
    virtual void __stdcall slot53();
    virtual long __stdcall slot54(unsigned long format, unsigned long vertices, unsigned long indices,
                                  unsigned long flags, VertexBuffer **out);
};

extern Interface_00265110 *data_00265110;

void *__stdcall func_00145A2F(void *address, unsigned long size, unsigned long type, unsigned long protect);
void *__stdcall func_0014A83E(unsigned long flags, unsigned long size);
int __stdcall func_0014A85B(void *handle);
void __fastcall func_00186AD0(Vector3 *normal, const Vector3 *a, const Vector3 *b, const Vector3 *c);

// The base of the classes whose tables are at 0x1E1498 and 0x1E14B8 (created by 0x158490).
struct Object_001E1478 {
    virtual long __stdcall func_00157F00(const void *iid, void **object);  // slot 0
    virtual unsigned long __stdcall func_001532F0_2();  // slot 1: AddRef, folded
    virtual unsigned long __stdcall func_0014D080_5();  // slot 2: returns 0, folded
    virtual long __stdcall func_00157F10(unsigned long value);  // slot 3

    unsigned long references;
};

// Kind 0 (0x14 bytes).
struct Object_001E1498 : Object_001E1478 {
    virtual long __stdcall func_00157F10(unsigned long value);  // slot 3, at 0x158030

    ShadowHolder *value_08;
    unsigned long value_0C;
    unsigned long value_10;
};

static unsigned long func_00157E80(const Face_00157E80 *faces, unsigned long count, unsigned short b, unsigned short a,
                                   unsigned long skip);

// Unpacks one vertex: the position, and the diffuse colour or opaque black.
static void func_00157E20(Vertex_00157E20 *out, const void *source, unsigned long fvf)
{
    const unsigned long *src = (const unsigned long *)source;

    switch (fvf & 0xE) {
    case 6:
        out->position[0] = src[0];
        out->position[1] = src[1];
        out->position[2] = src[2];
        src += 4;
        break;
    case 8:
        out->position[0] = src[0];
        out->position[1] = src[1];
        out->position[2] = src[2];
        src += 5;
        break;
    default:
        out->position[0] = src[0];
        out->position[1] = src[1];
        out->position[2] = src[2];
        src += 3;
        break;
    }
    if (fvf & 0x10) {
        src += 3;
    }
    if (fvf & 0x40) {
        out->diffuse = *src;
    } else {
        out->diffuse = 0xFF000000;
    }
}

// Unpacks the positions. func_00157E20 writes 0x14 bytes into a 0x10-byte point: the diffuse colour lands on the
// next point's x and is overwritten by it (retail stores the same).
static __forceinline void UnpackPoints(Point_00158030 *points, const Mesh_00158030 *mesh)
{
    const unsigned char *src = mesh->vertices;
    for (unsigned long i = 0; i < mesh->vertexCount; i++) {
        func_00157E20((Vertex_00157E20 *)&points[i], src, mesh->fvf);
        src += mesh->stride;
    }
}

// Fills a free entry of the shadow table from `mesh`: a buffer from data_00265110 (slot 54, format 0x42) that gets
// each source vertex (func_00157E20, 0x20 apart) and cleared indices; a cleared block (func_00145A2F) with a 0x20-byte
// record per triangle (the doubled indices, the faces across each edge from func_00157E80 and the face normal) and then
// the positions, 0x10 apart; and the triangle count. Fails when the format is not one of 2, 6 or 8 in bits 1-3 or an
// allocation or lock fails (the buffer is then released down to 0). Expanded in line in func_00157F10. Retail orders
// the last loads (0x001583AC) as if `holder` could not point at `buffer`, which holds for a parameter.
static __forceinline long FillHolder(ShadowHolder *holder, const Mesh_00158030 *mesh)
{
    unsigned long i;
    void *data;
    switch (mesh->fvf & 0xE) {
    case 2:
    case 6:
    case 8:
        break;
    default:
        return 0x80070057;
    }
    long vertexBytes = mesh->vertexCount * 2;
    long indexBytes = mesh->indexCount * 3 * 4;
    unsigned long triangles = mesh->indexCount / 3;
    VertexBuffer *buffer = 0;
    if (data_00265110->slot54(0x42, vertexBytes, indexBytes, 0, &buffer) < 0)
        return 0x80004005;
    data = 0;
    long result = buffer->slot4(&data, 0);
    if (result >= 0) {
        Vertex_00157E20 *out = (Vertex_00157E20 *)data;
        const unsigned char *src = mesh->vertices;
        for (i = 0; i < mesh->vertexCount; i++) {
            func_00157E20(out, src, mesh->fvf);
            out = (Vertex_00157E20 *)((unsigned char *)out + 0x20);
            src += mesh->stride;
        }
        buffer->slot5();
    }
    if (result >= 0) {
        result = buffer->slot6(&data, 0);
        if (result >= 0) {
            memset(data, 0, indexBytes * 2);
            buffer->slot7();
            unsigned long size = (vertexBytes + triangles * 2) * 16;
            unsigned char *memory = (unsigned char *)func_00145A2F(0, size, 0x3000, 4);
            if (memory) {
                memset(memory, 0, size);
                Point_00158030 *points = (Point_00158030 *)(memory + triangles * 32);
                UnpackPoints(points, mesh);
                Face_00157E80 *faces = (Face_00157E80 *)func_0014A83E(0x40, triangles * 0x14);
                if (faces) {
                    const unsigned short *indices = mesh->indices;
                    for (i = 0; i < triangles; i++) {
                        faces[i].index[0] = indices[0];
                        faces[i].index[1] = indices[1];
                        faces[i].index[2] = indices[2];
                        faces[i].index[3] = indices[0];
                        func_00186AD0(&faces[i].normal, &points[indices[0]].position, &points[indices[1]].position,
                                      &points[indices[2]].position);
                        indices += 3;
                    }
                    Edge_00158030 *edge = (Edge_00158030 *)memory;
                    for (i = 0; i < triangles; i++) {
                        edge[i].index[0] = faces[i].index[0] * 2;
                        edge[i].index[1] = faces[i].index[1] * 2;
                        edge[i].index[2] = faces[i].index[2] * 2;
                        edge[i].index[3] = faces[i].index[0] * 2;
                        edge[i].adjacent[0] =
                            (unsigned short)func_00157E80(faces, triangles, faces[i].index[0], faces[i].index[1], i);
                        edge[i].adjacent[1] =
                            (unsigned short)func_00157E80(faces, triangles, faces[i].index[1], faces[i].index[2], i);
                        edge[i].adjacent[2] =
                            (unsigned short)func_00157E80(faces, triangles, faces[i].index[2], faces[i].index[3], i);
                        edge[i].zero = 0;
                        edge[i].normal.x = faces[i].normal.x;
                        edge[i].normal.y = faces[i].normal.y;
                        edge[i].normal.z = faces[i].normal.z;
                    }
                    func_0014A85B(faces);
                    holder->buffer = buffer;
                    holder->data_04 = memory;
                    holder->count = triangles;
                    holder->data_0C = points;
                    return 0;
                }
            }
        }
    }
    while (buffer->slot2())
        ;
    return 0x80004005;
}

// Slot 3: takes the first free entry of the shadow table and fills it from the mesh at `value`. Returns the entry, or 0
// when there is no free entry or it could not be filled.
long __stdcall Object_001E1498::func_00157F10(unsigned long value)
{
    const Mesh_00158030 *mesh = (const Mesh_00158030 *)value;
    unsigned long i;
    if (!mesh || mesh->unknown_18)
        return 0;
    ShadowHolder *holder = 0;
    for (i = 0; i < value_0C; i++) {
        if (!value_08[i].buffer) {
            holder = &value_08[i];
            break;
        }
    }
    if (!holder)
        return 0;
    if (FillHolder(holder, mesh) < 0)
        return 0;
    return (long)holder;
}

// Returns the first face other than `skip` with the edge a-b in either direction, or `count`.
static unsigned long func_00157E80(const Face_00157E80 *faces, unsigned long count, unsigned short b, unsigned short a,
                                   unsigned long skip)
{
    unsigned long i;
    for (i = 0; i < count; faces++, i++) {
        if (i == skip)
            continue;
        if (faces->index[0] == a && faces->index[1] == b)
            break;
        if (faces->index[1] == a && faces->index[2] == b)
            break;
        if (faces->index[2] == a && faces->index[3] == b)
            break;
        if (faces->index[0] == b && faces->index[1] == a)
            break;
        if (faces->index[1] == b && faces->index[2] == a)
            break;
        if (faces->index[2] == b && faces->index[3] == a)
            break;
    }
    return i;
}
