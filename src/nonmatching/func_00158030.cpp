/* fuzzy: 31.1 */
/* sym: ?func_00157F10@Object_001E1498@@UAGJK@Z = 0x00158030 */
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

// One 0x20-byte face written to the index buffer: doubled vertex indices (the first repeated), the faces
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
void func_00157E20(Vertex_00157E20 *out, const unsigned long *src, unsigned long fvf);
unsigned long func_00157E80(const Face_00157E80 *faces, unsigned short a, unsigned long count, unsigned short b,
                            unsigned long skip);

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

// Slot 3: takes the first free entry of the shadow table and fills it from the mesh at `value`: a buffer from
// data_00265110 (slot 54, format 0x42) whose vertices get each source vertex (func_00157E20, 0x20 apart) and
// whose 0x20-byte faces get the doubled indices, the faces across each edge (func_00157E80) and the face
// normal; a cleared block (func_00145A2F) holding the positions (0x10 apart, after 0x20 bytes per triangle);
// and the triangle count. Returns the entry, or 0 when there is no free entry, the format is not one of 2, 6
// or 8 in bits 1-3, or an allocation or lock fails (the buffer is then released down to 0).
// Retail calls func_00157E20 and func_00157E80 with arguments in registers (custom convention from link-time
// code generation; see those units) and inlines func_00157E20 in the position loop; here they are ordinary
// calls with stack parameters.
long __stdcall Object_001E1498::func_00157F10(unsigned long value)
{
    const Mesh_00158030 *mesh = (const Mesh_00158030 *)value;
    ShadowHolder *holder;
    VertexBuffer *buffer;
    unsigned long triangles;
    unsigned long indexBytes;
    unsigned long size;
    unsigned char *memory;
    Point_00158030 *points;
    Face_00157E80 *faces;
    void *data;
    unsigned long i;

    if (!mesh || mesh->unknown_18) {
        return 0;
    }
    for (i = 0; i < value_0C; i++) {
        if (!value_08[i].buffer) {
            break;
        }
    }
    if (i >= value_0C) {
        return 0;
    }
    holder = &value_08[i];
    if (!holder) {
        return 0;
    }
    switch (mesh->fvf & 0xE) {
    case 2:
    case 6:
    case 8:
        break;
    default:
        return 0;
    }
    triangles = mesh->indexCount / 3;
    indexBytes = mesh->indexCount * 12;
    buffer = 0;
    if (data_00265110->slot54(0x42, mesh->vertexCount * 2, indexBytes, 0, &buffer) < 0) {
        return 0;
    }
    data = 0;
    if (buffer->slot4(&data, 0) >= 0) {
        const unsigned char *src = mesh->vertices;
        Vertex_00157E20 *out = (Vertex_00157E20 *)data;
        for (i = 0; i < mesh->vertexCount; i++) {
            func_00157E20(out, (const unsigned long *)src, mesh->fvf);
            out = (Vertex_00157E20 *)((unsigned char *)out + 0x20);
            src += mesh->stride;
        }
        buffer->slot5();
        if (buffer->slot6(&data, 0) >= 0) {
            memset(data, 0, indexBytes * 2);
            buffer->slot7();
            size = (mesh->vertexCount * 2 + triangles * 2) * 16;
            memory = (unsigned char *)func_00145A2F(0, size, 0x3000, 4);
            if (memory) {
                const unsigned char *src;
                memset(memory, 0, size);
                points = (Point_00158030 *)(memory + triangles * 32);
                src = mesh->vertices;
                for (i = 0; i < mesh->vertexCount; i++) {
                    // 0x14 bytes into a 0x10-byte point: the diffuse colour lands on the next point's x and
                    // is overwritten by it (retail stores the same).
                    func_00157E20((Vertex_00157E20 *)&points[i], (const unsigned long *)src, mesh->fvf);
                    src += mesh->stride;
                }
                faces = (Face_00157E80 *)func_0014A83E(0x40, triangles * 0x14);
                if (faces) {
                    const unsigned short *indices = mesh->indices;
                    Edge_00158030 *edge;
                    for (i = 0; i < triangles; i++) {
                        faces[i].index[0] = indices[0];
                        faces[i].index[1] = indices[1];
                        faces[i].index[2] = indices[2];
                        faces[i].index[3] = indices[0];
                        func_00186AD0(&faces[i].normal, &points[indices[0]].position,
                                      &points[indices[1]].position, &points[indices[2]].position);
                        indices += 3;
                    }
                    edge = (Edge_00158030 *)data;
                    for (i = 0; i < triangles; i++) {
                        const Face_00157E80 *face = &faces[i];
                        edge->index[0] = face->index[0] * 2;
                        edge->index[1] = face->index[1] * 2;
                        edge->index[2] = face->index[2] * 2;
                        edge->index[3] = face->index[0] * 2;
                        edge->adjacent[0] = (unsigned short)func_00157E80(faces, face->index[1], triangles,
                                                                          face->index[0], i);
                        edge->adjacent[1] = (unsigned short)func_00157E80(faces, face->index[2], triangles,
                                                                          face->index[1], i);
                        edge->adjacent[2] = (unsigned short)func_00157E80(faces, face->index[3], triangles,
                                                                          face->index[2], i);
                        edge->zero = 0;
                        edge->normal = face->normal;
                        edge++;
                    }
                    func_0014A85B(faces);
                    holder->buffer = buffer;
                    holder->data_0C = points;
                    holder->data_04 = memory;
                    holder->count = triangles;
                    return (long)holder;
                }
            }
        }
    }
    while (buffer->slot2()) {
    }
    return 0;
}
