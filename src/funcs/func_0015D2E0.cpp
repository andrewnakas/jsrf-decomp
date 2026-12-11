struct VertexBuffer {
    virtual void __stdcall slot0();
    virtual void __stdcall slot1();
    virtual void __stdcall slot2();
    virtual unsigned long __stdcall slot3(unsigned long query);
    virtual long __stdcall slot4(void **data, unsigned long flags);
    virtual long __stdcall slot5();
};

struct MeshHolder {
    VertexBuffer *buffer;
    char *source;
};

// The class whose table is at 0x1E1640 (26 slots).
struct Object_001E1640 {
    virtual long __stdcall func_0015D2E0(unsigned long argument1);
};

// Locks the holder's vertex buffer and copies the source positions (and normals when FVF bit 0x10 is set, at
// offset 0x10, 0x14 or 0xC by the FVF's position bits) into it, one stride at a time.
long __stdcall Object_001E1640::func_0015D2E0(unsigned long argument1)
{
    MeshHolder *holder = (MeshHolder *)argument1;
    VertexBuffer *buffer = holder->buffer;
    unsigned long stride = buffer->slot3(2);
    unsigned long count = buffer->slot3(3);
    {
        unsigned char *dst = 0;
        long hr = buffer->slot4((void **)&dst, 0);
        if (hr < 0)
            return hr;

        unsigned long format = buffer->slot3(1);
        if (format & 0x10) {
            unsigned long normalOffset;
            switch (format & 0xe) {
            case 6:
                normalOffset = 0x10;
                break;
            case 8:
                normalOffset = 0x14;
                break;
            default:
                normalOffset = 0xc;
                break;
            }
            unsigned char *src = (unsigned char *)holder->source;
            do {
                ((unsigned long *)dst)[0] = ((unsigned long *)src)[0];
                ((unsigned long *)dst)[1] = ((unsigned long *)src)[1];
                ((unsigned long *)dst)[2] = ((unsigned long *)src)[2];
                ((unsigned long *)(dst + normalOffset))[0] = ((unsigned long *)(src + normalOffset))[0];
                ((unsigned long *)(dst + normalOffset))[1] = ((unsigned long *)(src + normalOffset))[1];
                ((unsigned long *)(dst + normalOffset))[2] = ((unsigned long *)(src + normalOffset))[2];
                src += stride;
                dst += stride;
            } while (--count);
            return buffer->slot5();
        } else {
            unsigned char *src = (unsigned char *)holder->source;
            do {
                ((unsigned long *)dst)[0] = ((unsigned long *)src)[0];
                ((unsigned long *)dst)[1] = ((unsigned long *)src)[1];
                ((unsigned long *)dst)[2] = ((unsigned long *)src)[2];
                src += stride;
                dst += stride;
            } while (--count);
            return buffer->slot5();
        }
    }
}
