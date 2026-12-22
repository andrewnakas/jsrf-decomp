extern "C" void *memcpy(void *destination, const void *source, unsigned int size);

struct Vector3 {
    float x;
    float y;
    float z;

    void setUnitX()
    {
        x = 1.0f;
        y = 0.0f;
        z = 0.0f;
    }
};

struct Vertex_000CFCE0 {
    Vector3 position;
    unsigned int colour;
    float u;
    float v;
};

// Scratch for the vertices. Aligned: with a global aligned to 8 or more in use the compiler keeps ebp free for a frame,
// as retail does (it never uses ebp and reloads `vertex` from [esp+0xc] each time, 0xCFDF2..0xCFF16).
extern __declspec(align(16)) unsigned char data_00231D40[];

struct Device_00251D6C {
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
    virtual void __stdcall slot28(int a, int b);
};

extern Device_00251D6C *data_00251D6C;

struct Buffer_000CFCE0 {
    virtual void __stdcall slot0();
    virtual void __stdcall slot1();
    virtual void __stdcall slot2();
    virtual void __stdcall slot3();
    virtual int __stdcall lock(void **out, int flags);
    virtual void __stdcall unlock();
    virtual void __stdcall slot6();
    virtual void __stdcall slot7();
    virtual void __stdcall slot8(int value);
    virtual void __stdcall slot9();
    virtual void __stdcall slot10();
    virtual void __stdcall slot11();
    virtual void __stdcall slot12();
    virtual void __stdcall slot13(unsigned int count);
};

struct Object_000D01A0 {
    char unknown_00[0x68];
    unsigned int timer;
    float fade;
};

void __fastcall func_0014C300(Vector3 *out, const Vector3 *a, const Vector3 *b);
void __fastcall func_0014C370(Vector3 *out, const Vector3 *in, float scale);
void __fastcall func_0014C3B0(Vector3 *out, const Vector3 *a, const Vector3 *b);
void __fastcall func_0014C410(Vector3 *out, const Vector3 *in);
float __fastcall func_0014C460(Vector3 *out, const Vector3 *in);
void __fastcall func_0014C4C0(Vector3 *out, const Vector3 *from, const Vector3 *to);
void __fastcall func_001BA9C0();
void func_001BAA00();
void __fastcall func_001BAA50();
void __fastcall func_001BAAA0(float *vector);
void __fastcall func_001BAB20(Vector3 *out, const Vector3 *in);

struct Object_000CFB70 {
    void *vtable;
    Vector3 points[600];
    char unknown_1c24[0x18];
    Object_000D01A0 *owner;
    char unknown_1c40[0x168];
    Buffer_000CFCE0 *buffer;

    void func_000CFCE0();
};

// Builds a camera-facing ribbon strip in data_00231D40 from the trail points, uploads it to the vertex buffer, and draws it.
void Object_000CFB70::func_000CFCE0()
{
    Vertex_000CFCE0 *vertex = (Vertex_000CFCE0 *)data_00231D40;
    unsigned int colour = ((unsigned int)(int)(owner->fade * 255.0f) << 24) | 0xffffff;

    Vector3 dir;
    Vector3 prev;
    Vector3 curr;
    Vector3 side;

    func_001BA9C0();
    func_001BAAA0(&points[0].x);
    func_001BAB20(&prev, 0);
    func_001BAA50();

    for (unsigned int i = 1; i < owner->timer; i++) {
        func_001BA9C0();
        func_001BAAA0(&points[i].x);
        func_001BAB20(&curr, 0);
        func_001BAA50();

        func_0014C4C0(&side, &curr, &prev);
        if (func_0014C460(&side, &side) > 0.0f) {
            func_0014C410(&dir, &prev);
            func_0014C3B0(&side, &side, &dir);
            func_0014C410(&side, &side);
        } else {
            side.setUnitX();
        }

        func_0014C370(&side, &side, 2.0f);

        func_0014C300(&vertex->position, &prev, &side);
        float u = (float)i;
        vertex->u = u;
        vertex->v = 0.0f;
        vertex->colour = colour;
        vertex++;

        func_0014C4C0(&vertex->position, &prev, &side);
        vertex->u = u;
        vertex->v = 1.0f;
        vertex->colour = colour;
        vertex++;

        if (i < owner->timer - 1) {
            prev = curr;
        } else {
            *(int *)&vertex->position.x = *(int *)&curr.x;
            *(int *)&vertex->position.y = *(int *)&curr.y;
            *(int *)&vertex->position.z = *(int *)&curr.z;
            vertex->u = u;
            vertex->v = 0.0f;
            vertex->colour = colour;
            vertex++;

            *(int *)&vertex->position.x = *(int *)&curr.x;
            *(int *)&vertex->position.y = *(int *)&curr.y;
            *(int *)&vertex->position.z = *(int *)&curr.z;
            vertex->u = u;
            vertex->v = 1.0f;
            vertex->colour = colour;
            vertex++;
        }
    }

    if (buffer->lock((void **)&vertex, 0) >= 0) {
        memcpy(vertex, data_00231D40, owner->timer * 0x30);
        buffer->unlock();
    }

    func_001BAA00();
    data_00251D6C->slot28(0, -1);
    buffer->slot9();
    buffer->slot8(0);
    buffer->slot13(owner->timer * 2 - 2);
    func_001BAA50();
}
