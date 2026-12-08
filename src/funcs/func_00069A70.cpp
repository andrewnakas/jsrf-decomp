struct Vector3 {
    float x, y, z;
};

// A source vertex (0x18 bytes): position and normal.
struct MeshVertex {
    Vector3 position;
    Vector3 normal;
};

// The vertex the merged buffer holds (0x24 bytes, format 0x1116): position, the index of the part it came from as
// its one blend weight, normal and one pair of texture coordinates.
struct MergedVertex {
    Vector3 position;
    int part;
    Vector3 normal;
    float uv[2];
};

// The geometry of one part: vertices, 16-bit indices and the primitive type (1: a strip).
struct Mesh {
    MeshVertex *vertices;
    unsigned int vertexCount;
    int unknown_08;
    int unknown_0C;
    unsigned short *indices;
    unsigned int indexCount;
    int type;
};

// One part (0x80 bytes) of the list 0x69A70 merges.
struct Part {
    Mesh *mesh;
    char unknown_04[0x7c];
};

// What the buffer is created from (8 words).
struct BufferDesc {
    int unknown_00;
    unsigned int vertexCount;
    unsigned long format;
    unsigned int stride;
    int unknown_10;
    unsigned int indexCount;
    int type;
    int unknown_1C;
};

// A frame (0x6c bytes): the buffer and the words cleared with it.
struct Frame_000479D0 {
    void *buffer;
    int unknown_04;
    int unknown_08;
    int unknown_0C;
    int unknown_10;
    char unknown_14[0x58];
};

// The renderer at +4 of Object_00069F00.
struct Renderer_00069A70 {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void *__stdcall slot3(unsigned long format, BufferDesc *desc, unsigned long flags);
    virtual void slot4();
    virtual void slot5();
    virtual long __stdcall slot6(void *buffer, MergedVertex **vertices, int unused1, int unused2);
    virtual void __stdcall slot7(void *buffer);
    virtual long __stdcall slot8(void *buffer, unsigned short **indices, int unused);
    virtual void __stdcall slot9(void *buffer);
};

// The class whose table is at 0x1CC12C (constructor 0x69A30, destructor 0x69F00), built on Object_00047470.
struct Object_00069F00 {
    virtual ~Object_00069F00();

    Renderer_00069A70 *renderer;
    void *frames;
    void *others;
    char unknown_10[0xc];
    unsigned int partCount;

    void func_00069A70(void *argument, Part *parts, Frame_000479D0 *frame);
};

// Merges the parts' geometry into one buffer for the frame: their vertices (tagged with the part's index) and
// indices, offset to the merged vertices; strips are joined with repeated indices.
void Object_00069F00::func_00069A70(void *argument, Part *parts, Frame_000479D0 *frame)
{
    BufferDesc desc;
    desc.format = 0x1116;
    desc.stride = 0x24;
    desc.type = parts->mesh->type;
    unsigned int vertexCount = 0;
    unsigned int indexCount = 0;
    desc.unknown_00 = 0;
    desc.unknown_10 = 0;
    Part *last = parts;
    for (unsigned int i = 0; i < partCount - 1; i++) {
        vertexCount += last->mesh->vertexCount;
        indexCount += last->mesh->indexCount;
        switch (desc.type) {
        case 1:  // strips are joined with two or three repeated indices
            if (last->mesh->indexCount & 1)
                indexCount += 3;
            else
                indexCount += 2;
            break;
        }
        last++;
    }
    desc.vertexCount = last->mesh->vertexCount + vertexCount;
    desc.indexCount = last->mesh->indexCount + indexCount;

    frame->buffer = renderer->slot3(0x1116, &desc, 0x100);
    MergedVertex *vertices;
    if (renderer->slot6(frame->buffer, &vertices, 0, 0) >= 0) {
        unsigned short *indices;
        if (renderer->slot8(frame->buffer, &indices, 0) >= 0) {
            unsigned int base = 0;
            Part *part = parts;
            for (unsigned int i = 0; i < partCount; i++, part++) {
                Mesh *mesh = part->mesh;
                MeshVertex *source = mesh->vertices;
                for (unsigned int j = 0; j < mesh->vertexCount; j++, vertices++, source++) {
                    vertices->position = source->position;
                    vertices->normal = source->normal;
                    vertices->part = i;
                }
                for (unsigned int k = 0; k < mesh->indexCount; k++)
                    *indices++ = mesh->indices[k] + base;
                base += mesh->vertexCount;
                if (i < partCount - 1) {
                    switch (desc.type) {
                    case 1:  // join the strip to the next part's
                        indices[0] = indices[-1];
                        if (mesh->indexCount & 1) {
                            indices++;
                            indices[0] = indices[-2];
                        }
                        indices++;
                        *indices++ = part[1].mesh->indices[0] + base;
                        break;
                    }
                }
            }
            renderer->slot9(frame->buffer);
        }
        renderer->slot7(frame->buffer);
    }
    frame->unknown_04 = 0;
    frame->unknown_0C = 0;
    frame->unknown_10 = 0;
}
