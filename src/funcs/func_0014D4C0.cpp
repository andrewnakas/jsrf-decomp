// The vertex statistics part at +4: func_001563A0 gives the vertex size of an FVF.
struct Stats {
    unsigned int func_001563A0(unsigned long fvf);
};
// Create a vertex buffer and an index buffer.
long __stdcall func_00199760(unsigned int length, unsigned long usage, unsigned long fvf, unsigned long pool,
                             void **buffer);
// Inline forms of the two create calls: the copies of their arguments show in the registers retail uses after the
// first call.
static inline long CreateVertexBuffer(unsigned int length, unsigned long usage, unsigned long fvf,
                                      unsigned long pool, void **buffer)
{
    return func_00199760(length, usage, fvf, pool, buffer);
}
long __stdcall func_00199720(unsigned int length, unsigned long usage, unsigned long format, unsigned long pool,
                             void **buffer);
static inline long CreateIndexBuffer(unsigned int length, unsigned long usage, unsigned long format,
                                     unsigned long pool, void **buffer)
{
    return func_00199720(length, usage, format, pool, buffer);
}
unsigned long __stdcall func_00192990(void *object);
struct Object_001E0F00 {
    long func_00154EE0(void *resource);
};
extern Object_001E0F00 *data_002650D8;
struct Object_001E10E8 : Stats {
    virtual long __stdcall func_0014D490(const void *iid, void **object);
    void *object;
    void *resource;
    unsigned long shader;
    unsigned long extra;
    unsigned int vertexCount;
    unsigned long value_18;
    unsigned long value_1C;
    unsigned long references;
};
struct Object_001E1150 : Object_001E10E8 {
    long func_0014D4C0(unsigned long fvf, unsigned long vertices, unsigned long indices, unsigned long flags);
};

// The usage word of the two buffers: 8 with indices, 0x200 for flag 1, 0x40 for flag 8.
static inline unsigned long Usage(unsigned long flags, unsigned long indices)
{
    unsigned long usage = indices ? 8 : 0;
    if (flags & 1)
        usage |= 0x200;
    if (flags & 8)
        usage |= 0x40;
    return usage;
}

// Creates the vertex buffer (vertices of the FVF) and the index buffer (indices, 16-bit, size rounded up to 0x20),
// usage from the flags (1: 0x200, 8: 0x40; 8 with indices, none for a pretransformed FVF), and registers the
// object with the device (func_00154EE0). On a failure both buffers are released. Nothing to create:
// E_INVALIDARG.
long Object_001E1150::func_0014D4C0(unsigned long fvf, unsigned long vertices, unsigned long indices,
                                    unsigned long flags)
{
    if (vertices | indices) {
        unsigned long usage = Usage(flags, indices);
        long result = 0x80004005;
        if (vertices) {
            shader = fvf;
            extra = func_001563A0(fvf);
            if ((fvf & 0xE) == 4)
                usage = 0;
            void *vb = 0;
            result = CreateVertexBuffer(extra * vertices, usage, shader, 0, &vb);
            if (result >= 0) {
                object = vb;
                vertexCount = vertices;
            }
        }
        if (indices) {
            void *ib = 0;
            result |= CreateIndexBuffer((indices * 2 + 0x1F) & ~0x1F, usage, 0x65, 0, &ib);
            if (result < 0)
                goto failed;
            resource = ib;
            value_18 = indices;
            value_1C = indices / 3;
        }
        if (result >= 0) {
            data_002650D8->func_00154EE0(this);
            return 0;
        }
    failed:
        if (object) {
            func_00192990(object);
            object = 0;
        }
        if (resource) {
            func_00192990(resource);
            resource = 0;
        }
        return result;
    }
    return 0x80070057;
}
