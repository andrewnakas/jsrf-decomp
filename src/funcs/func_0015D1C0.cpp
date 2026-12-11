struct VertexBuffer {
    virtual void __stdcall slot0();
    virtual void __stdcall slot1();
    virtual void __stdcall slot2();
    virtual unsigned long __stdcall slot3(unsigned long query);
    virtual long __stdcall slot4(void **out, unsigned long flags);
    virtual long __stdcall slot5();
};

struct MeshTarget {
    VertexBuffer *buffer;
    void *vertices;
};

struct BlendSource {
    unsigned long unknown_00;
    void *data;
};

void __cdecl func_0015D0A0(void *dest, void *src, void *blend, unsigned long count, unsigned long stride,
                           unsigned long weight);
void __cdecl func_0015D100(void *dest, void *src, void *blend, unsigned long count, unsigned long stride,
                           unsigned long weight, unsigned long normalOffset);

// The class whose table is at 0x1E1640 (26 slots).
struct Object_001E1640 {
    virtual long __stdcall func_0015D1C0(unsigned long argument1, unsigned long argument2,
                                         unsigned long argument3);  // slot 17
};

// Locks the target's vertex buffer and blends vertex positions (and normals when FVF bit 0x10 is set) into it via
// func_0015D100 or func_0015D0A0.
long __stdcall Object_001E1640::func_0015D1C0(unsigned long argument1, unsigned long argument2,
                                              unsigned long argument3)
{
    MeshTarget *target = (MeshTarget *)argument1;
    VertexBuffer *buffer = target->buffer;
    {
        void *locked = 0;
        long result = buffer->slot4(&locked, 0);
        if (result < 0)
            return result;
        unsigned long count = buffer->slot3(3);
        unsigned long stride = buffer->slot3(2);
        unsigned long fvf = buffer->slot3(1);
        if (fvf & 0x10) {
            switch (fvf & 0xE) {
            case 6:
                func_0015D100(locked, target->vertices, ((BlendSource *)argument2)->data, count, stride, argument3, 0x10);
                break;
            case 8:
                func_0015D100(locked, target->vertices, ((BlendSource *)argument2)->data, count, stride, argument3, 0x14);
                break;
            default:
                func_0015D100(locked, target->vertices, ((BlendSource *)argument2)->data, count, stride, argument3, 0xC);
                break;
            }
        } else {
            func_0015D0A0(locked, target->vertices, ((BlendSource *)argument2)->data, count, stride, argument3);
        }
    }
    return buffer->slot5();
}
