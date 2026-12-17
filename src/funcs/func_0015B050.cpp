extern "C" void *memcpy(void *destination, const void *source, unsigned int size);

// One vertex unpacked from a flexible vertex buffer: the position and the normal.
struct Vertex_0015B050 {
    unsigned long position[3];
    unsigned long normal[3];
};

// What slot 3 builds from: a vertex stream in flexible vertex format, its count, format and stride, a list of
// 16-bit indices with their count, and the value the entry keeps.
struct Mesh_0015B0B0 {
    const unsigned char *vertices;
    unsigned long vertexCount;
    unsigned long fvf;
    unsigned long stride;
    const unsigned short *indices;
    unsigned long indexCount;
    unsigned long value;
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

// An entry of the table (0x10 bytes): the buffer and the mesh's value.
struct Entry_0015B0B0 {
    VertexBuffer *buffer;
    unsigned long value;
    unsigned long unknown_08;
    unsigned long unknown_0C;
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

static void func_0015B050(Vertex_0015B050 *out, const unsigned long *src, unsigned long fvf);

// The base of the classes whose tables are at 0x1E1498 and 0x1E14B8 (created by 0x158490).
struct Object_001E1478 {
    virtual long __stdcall func_00157F00(const void *iid, void **object);  // slot 0
    virtual unsigned long __stdcall func_001532F0_2();  // slot 1: AddRef, folded
    virtual unsigned long __stdcall func_0014D080_5();  // slot 2: returns 0, folded
    virtual long __stdcall func_00157F10(unsigned long value);  // slot 3

    unsigned long references;
};

// Kind 1 (0x10 bytes).
struct Object_001E14B8 : Object_001E1478 {
    virtual long __stdcall func_00157F10(unsigned long value);  // slot 3, at 0x15B0B0

    Entry_0015B0B0 *value_08;
    unsigned long value_0C;
};

// Rides along: the body of src/funcs/func_0015B0B0.cpp, the only caller. The function below is static, so it needs
// the caller in view.
// Slot 3: takes the first free entry of the table and fills it from the mesh at `value`: a buffer from
// data_00265110 (slot 54, format 0x12, flags 0x100) whose vertices get each source vertex's position and normal
// (func_0015B050, 0x18 apart) and whose indices are copied. Returns the entry, or 0 when there is no free entry,
// the format is not one of 2, 6 or 8 in bits 1-3 or has no normal (0x10), or the buffer cannot be made or locked
// (it is then released down to 0).
long __stdcall Object_001E14B8::func_00157F10(unsigned long value)
{
    const Mesh_0015B0B0 *mesh = (const Mesh_0015B0B0 *)value;
    long result;
    if (mesh) {
        Entry_0015B0B0 *entry = 0;
        for (unsigned long i = 0; i < value_0C; i++) {
            if (!value_08[i].buffer) {
                entry = &value_08[i];
                break;
            }
        }
        if (entry) {
            switch (mesh->fvf & 0xE) {
            case 2:
            case 6:
            case 8:
                break;
            default:
                return 0;
            }
            if (!(mesh->fvf & 0x10))
                return 0;
            VertexBuffer *buffer = 0;
            if (data_00265110->slot54(0x12, mesh->vertexCount, mesh->indexCount, 0x100, &buffer) < 0)
                return 0;
            void *data = 0;
            result = buffer->slot4(&data, 0);
            if (result >= 0) {
                const unsigned char *src = mesh->vertices;
                for (unsigned long j = 0; j < mesh->vertexCount; j++) {
                    func_0015B050((Vertex_0015B050 *)data, (const unsigned long *)src, mesh->fvf);
                    data = (Vertex_0015B050 *)data + 1;
                    src += mesh->stride;
                }
                buffer->slot5();
            }
            if (result >= 0) {
                void *indices = 0;
                result = buffer->slot6(&indices, 0);
                if (result >= 0) {
                    memcpy(indices, mesh->indices, mesh->indexCount * 2);
                    buffer->slot7();
                    entry->buffer = buffer;
                    entry->value = mesh->value;
                }
            }
            if (result < 0) {
                while (buffer->slot2())
                    ;
                entry = 0;
            }
            return (long)entry;
        }
    }
    return 0;
}

// Reads the position and, when bit 0x10 of `fvf` is set, the normal of the vertex at `src`, laid out by the
// vertex format `fvf`: the position is 12 bytes (+4 when (fvf & 0xE) == 6, +8 when it is 8), then the normal.
// Without the normal bit `out->normal` is left as it is.
// Static with one caller: the compiler passes `fvf` in ebx, as retail does.
static void func_0015B050(Vertex_0015B050 *out, const unsigned long *src, unsigned long fvf)
{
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
        out->normal[0] = src[0];
        out->normal[1] = src[1];
        out->normal[2] = src[2];
    }
}
