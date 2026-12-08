struct Rect {
    long left;
    long top;
    long right;
    long bottom;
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
    virtual void __stdcall slot6();
    virtual void __stdcall slot7();
    virtual long __stdcall slot8(unsigned long value);
    virtual long __stdcall slot9();
    virtual void __stdcall slot10();
    virtual void __stdcall slot11();
    virtual void __stdcall slot12();
    virtual long __stdcall slot13(unsigned long count);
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
    virtual void __stdcall slot54();
    virtual void __stdcall slot55();
    virtual void __stdcall slot56();
    virtual void __stdcall slot57();
    virtual void __stdcall slot58();
    virtual void __stdcall slot59();
    virtual void __stdcall slot60();
    virtual void __stdcall slot61();
    virtual void __stdcall slot62();
    virtual void __stdcall slot63();
    virtual void __stdcall slot64();
    virtual void __stdcall slot65();
    virtual void __stdcall slot66();
    virtual void __stdcall slot67();
    virtual void __stdcall slot68();
    virtual void __stdcall slot69();
    virtual void __stdcall slot70();
    virtual void __stdcall slot71();
    virtual void __stdcall slot72();
    virtual void __stdcall slot73();
    virtual void __stdcall slot74();
    virtual void __stdcall slot75();
    virtual void __stdcall slot76();
    virtual void __stdcall slot77();
    virtual void __stdcall slot78();
    virtual void __stdcall slot79();
    virtual void __stdcall slot80();
    virtual void __stdcall slot81(unsigned long stage, unsigned long texture);
    virtual void __stdcall slot82();
    virtual void __stdcall slot83();
    virtual void __stdcall slot84();
    virtual void __stdcall slot85(unsigned long stage, unsigned long mode);
};

extern Interface_00265110 *data_00265110;

// The class whose table is at 0x1E141C (12 slots, 0x1040 bytes; constructor 0x157680).
struct Object_001E141C {
    virtual long __stdcall func_001574C0(unsigned long first, unsigned long second, unsigned long third);  // slot 11

    unsigned long buffer[0x404];
    VertexBuffer *vertexBuffer;
    unsigned long value_1018;
    unsigned long texture;
    float defaultUv;
};

// Slot 11: updates the quad vertex buffer at position (first, second) with size from source rect (third), then draws.
long __stdcall Object_001E141C::func_001574C0(unsigned long first, unsigned long second, unsigned long third)
{
    Vertex *verts = 0;
    long hr = vertexBuffer->slot4((void **)&verts, 0);
    if (hr < 0)
        return hr;

    Rect *src = (Rect *)third;
    float u0, v0, u1, v1;
    if (src) {
        u0 = (float)src->left;
        v0 = (float)src->top;
        u1 = (float)src->right;
        v1 = (float)src->bottom;
    } else {
        u0 = v0 = 0.0f;
        u1 = v1 = defaultUv;
    }

    float x0 = (float)(long)first;
    float y0 = (float)(long)second;
    float x1 = (float)(src->right - src->left + (long)first);
    float y1 = (float)(src->bottom - src->top + (long)second);

    verts[0].x = x0;
    verts[0].y = y0;
    verts[0].u = u0;
    verts[0].v = v0;
    verts[1].x = x1;
    verts[1].y = y0;
    verts[1].u = u1;
    verts[1].v = v0;
    verts[2].x = x0;
    verts[2].y = y1;
    verts[2].u = u0;
    verts[2].v = v1;
    verts[3].x = x1;
    verts[3].y = y1;
    verts[3].u = u1;
    verts[3].v = v1;

    vertexBuffer->slot5();
    data_00265110->slot85(0, 0);
    data_00265110->slot81(0, texture);
    vertexBuffer->slot8(0);
    vertexBuffer->slot9();
    vertexBuffer->slot13(2);
    data_00265110->slot81(0, (unsigned long)-1);
    data_00265110->slot85(0, 1);
    return 0;
}
