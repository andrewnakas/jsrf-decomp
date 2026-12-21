/* const: 0x20803 */
long __stdcall func_00159E90(void *first, void *second);

struct TextureDesc {
    unsigned long value_00;
    unsigned long size;
    unsigned long flags;
    unsigned long value_0C;
};

struct Vertex {
    float x;
    float y;
    float z;
    float rhw;
    unsigned long diffuse;
    unsigned long specular;
    float u;
    float v;
};

struct VertexBuffer {
    virtual void __stdcall slot0();
    virtual void __stdcall slot1();
    virtual void __stdcall slot2();
    virtual void __stdcall slot3();
    virtual long __stdcall slot4(void **data, unsigned long flags);
    virtual long __stdcall slot5();
};

struct Texture {
    virtual void __stdcall slot0();
    virtual void __stdcall slot1();
    virtual void __stdcall slot2();
    virtual void __stdcall slot3();
    virtual void __stdcall slot4();
    virtual void __stdcall slot5();
    virtual void __stdcall slot6();
    virtual long __stdcall slot7(unsigned long value);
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
    virtual unsigned long __stdcall slot13(unsigned long query);
    virtual long __stdcall slot14(unsigned long index, TextureDesc *desc);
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
    virtual float __stdcall slot34(float value);
    virtual float __stdcall slot35(float value);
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
    virtual void __stdcall slot55();
    virtual void __stdcall slot56();
    virtual void __stdcall slot57();
    virtual long __stdcall slot58(unsigned long a, unsigned long b, unsigned long c, unsigned long d, Texture **out);
};

extern Interface_00265110 *data_00265110;

// The class whose table is at 0x1E141C (12 slots, 0x1040 bytes; constructor 0x157680).
struct Object_001E141C {
    virtual void __stdcall slot0();

    long __stdcall func_00156E70(unsigned long first, unsigned long second, unsigned long third);

    unsigned long buffer[0x404];
    VertexBuffer *vertexBuffer;
    Texture *texture;
    unsigned long index;
    float size;
};

// Initialises the render-target quad object for texture slot `first` and dimension `second`, creates its quad vertex
// buffer and texture surface, and registers it via func_00159E90.
long __stdcall Object_001E141C::func_00156E70(unsigned long first, unsigned long second, unsigned long third)
{
    if (data_00265110->slot13(3)) {
        TextureDesc desc;
        desc.value_00 = 0;
        desc.size = second;
        desc.flags = 0x20803;
        desc.value_0C = 0;
        long hr = data_00265110->slot14(first, &desc);
        if (hr >= 0) {
            Texture *tex = 0;
            hr = data_00265110->slot58(0, 0, first, 2, &tex);
            if (hr >= 0) {
                VertexBuffer *vb = 0;
                hr = data_00265110->slot54(0x1c4, 4, 0, 0, &vb);
                if (hr < 0)
                    return hr;
                {
                    Vertex *verts = 0;
                    // FAKEMATCH: the Lock call runs inside a one-pass flag loop. With it the result is
                    // compared with the zero register as retail (0x156F29 `cmp eax, edi`, as the hr tests
                    // at 0x156EBD, 0x156EE3 and 0x156F0D); with a plain call ours tests it (`test eax, eax`).
                    long locked;
                    int once = 0;
                    while (!once) {
                        locked = vb->slot4((void **)&verts, 0);
                        once = 1;
                    }
                    if (locked >= 0) {
                        float z = data_00265110->slot34(1.0f);
                        float rhw = data_00265110->slot35(1.0f);

                        for (unsigned long i = 0; i < 4; ++i) {
                            verts->x = (i & 1) ? 0.0f : (float)second;
                            verts->y = (i & 2) ? 0.0f : (float)second;
                            verts->z = z;
                            verts->rhw = rhw;
                            verts->diffuse = 0xffffffff;
                            verts->specular = 0;
                            verts->u = (i & 1) ? 0.0f : (float)second;
                            verts->v = (i & 2) ? 0.0f : (float)second;
                            verts++;
                        }
                        vb->slot5();

                        vertexBuffer = vb;
                        texture = tex;
                        index = first;
                        size = (float)second;
                        tex->slot7(0);
                        func_00159E90(buffer, this);
                        return 0;
                    }
                }
            }
        }
        return hr;
    }
    return 0x80004002;
}
