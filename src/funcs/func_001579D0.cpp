long __stdcall func_00159E90(void *first, void *second);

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

struct Buffer {
    virtual void __stdcall slot0();
    virtual void __stdcall slot1();
    virtual void __stdcall slot2();
    virtual void __stdcall slot3();
    virtual long __stdcall slot4(void **data, unsigned long flags);
    virtual long __stdcall slot5();
    virtual long __stdcall slot6(void **data, unsigned long flags);
    virtual long __stdcall slot7();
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
                                  unsigned long flags, Buffer **out);
};

extern Interface_00265110 *data_00265110;

// The class whose table is at 0x1E144C (11 slots, 0x28 bytes; created by 0x157CB0).
struct Object_001E144C {
    virtual void __stdcall slot0();
    virtual void __stdcall slot1();
    virtual void __stdcall slot2();
    virtual void __stdcall slot3();
    virtual void __stdcall slot4();
    virtual void __stdcall slot5();
    virtual void __stdcall slot6();
    virtual void __stdcall slot7();
    virtual void __stdcall slot8(float first, float second);

    long __stdcall func_001579D0(unsigned long first, unsigned long second);

    Buffer *buffer;
    unsigned long count;
};

// Allocates a vertex/index buffer for `first` quads, initialises default quad vertices and triangle indices, and
// registers the object via func_00159E90.
long __stdcall Object_001E144C::func_001579D0(unsigned long first, unsigned long second)
{
    if (first) {
        unsigned long vertexCount = first * 4;
        unsigned long indexCount = first * 6;
        Buffer *buf = 0;
        long hr = data_00265110->slot54(0x1c4, vertexCount, indexCount, 0, &buf);
        if (hr < 0)
            return hr;

        void *data = 0;
        hr = buf->slot4(&data, 0);
        if (hr < 0)
            return hr;

        float z = data_00265110->slot34(1.0f);
        float rhw = data_00265110->slot35(1.0f);

        Vertex *verts = (Vertex *)data;
        for (unsigned long i = 0; i < vertexCount; ++i) {
            verts->x = (i & 1) ? 0.0f : 100.0f;
            verts->y = (i & 2) ? 0.0f : 100.0f;
            verts->z = z;
            verts->rhw = rhw;
            verts->diffuse = 0xffffffff;
            verts->specular = 0;
            verts->u = (i & 1) ? 0.0f : 1.0f;
            verts->v = (i & 2) ? 0.0f : 1.0f;
            verts++;
        }
        buf->slot5();

        hr = buf->slot6(&data, 0);
        if (hr < 0)
            return hr;

        unsigned short *indices = (unsigned short *)data;
        unsigned long v = 0;
        for (unsigned long j = 0; j < indexCount; j += 6) {
            indices[0] = (unsigned short)v;
            indices[1] = (unsigned short)(v + 1);
            indices[2] = (unsigned short)(v + 2);
            indices[3] = (unsigned short)(v + 1);
            indices[4] = (unsigned short)(v + 3);
            indices[5] = (unsigned short)(v + 2);
            indices += 6;
            v += 4;
        }
        buf->slot7();

        buffer = buf;
        count = first;
        slot8(1.0f, 0.01f);
        func_00159E90(&buffer, this);
        return 0;
    }
    return 0x80070057;
}
