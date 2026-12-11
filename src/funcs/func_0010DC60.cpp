/* sym: ?func_00011C80@Object_0010D820@@UAEXH@Z = 0x0010DC60 */
struct Vector3 {
    float x;
    float y;
    float z;
};

struct Node {
    virtual ~Node();
    virtual void func_00011C90();
    virtual void func_00011C90_1();
    virtual void func_00011C80(int argument);

    unsigned int flags;
    int id;
    unsigned int mask;
    float depth;
    char unknown_14[0x2c];
};

struct Game {
    void *func_000128C0(int id);
    int func_000127E0(int index);
};

extern Game *data_0022FCE0;

struct Light_00046920 {
    int unknown_00;
    unsigned int color_04;
    unsigned int color_08;
    int unknown_0c;
    Vector3 direction;
    char unknown_1c[0x24];
    unsigned int color_40;
    int unknown_44;
    unsigned int color_48;
    int unknown_4c;
    int value_50;
    char unknown_54[0x1c];
};

struct Object_00046670 {
    void func_000466D0();
    void func_00046740(Light_00046920 *light);
    void func_00046940(int enable);
    void func_00046A30();
};

extern Object_00046670 data_001F93C8;
extern Light_00046920 *data_001F963C;

void __fastcall func_001BA9C0();
void func_001BAA00();
void __fastcall func_001BAA50();
void __fastcall func_001BAAA0(float *vector);
void __fastcall func_001BAAE0(float *matrix);
void func_001BB230(float x, float y, float z);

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
    virtual void __stdcall slot28();
    virtual void __stdcall slot29();
    virtual void __stdcall slot30();
    virtual void __stdcall slot31();
    virtual void __stdcall slot32();
    virtual void __stdcall slot33(float value);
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
    virtual void __stdcall slot73(int value);
    virtual void __stdcall slot74();
    virtual void __stdcall slot75();
    virtual void __stdcall slot76();
    virtual void __stdcall slot77();
    virtual void __stdcall slot78();
    virtual void __stdcall slot79();
    virtual void __stdcall slot80();
    virtual void __stdcall slot81(int stage, int texture);
};

extern Device_00251D6C *data_00251D6C;
extern int data_001FA1D0;
extern int data_00251D54;
extern int data_00251D58;

static __forceinline void setRenderState(int value)
{
    if (data_001FA1D0 != value) {
        data_001FA1D0 = value;
        data_00251D6C->slot73(value);
    }
}

struct Rect_00101F20 {
    float u0;
    float v0;
    float u1;
    float v1;
};

extern Rect_00101F20 data_002206A8[];
extern float data_00221248;
extern float data_0022124C;
extern Vector3 data_00221250[][4];
extern Vector3 data_00221340[][4];

struct Vertex_0010D820 {
    float x;
    float y;
    int index;
    unsigned int color;
    float u;
    float v;
};

struct Interface_0010D820 {
    virtual long __stdcall slot0();
    virtual long __stdcall slot1();
    virtual long __stdcall slot2();
    virtual long __stdcall slot3();
    virtual int __stdcall slot4();
    virtual long __stdcall slot5(Vertex_0010D820 *corners, int flags);
    virtual long __stdcall slot6();
    virtual long __stdcall slot7();
    virtual long __stdcall slot8(float depth, float offset);
    virtual long __stdcall slot9();
    virtual long __stdcall slot10(int count);
};

struct Surface_0010DC60 {
    virtual long __stdcall slot0();
    virtual long __stdcall slot1();
    virtual long __stdcall slot2();
    virtual long __stdcall slot3();
    virtual long __stdcall slot4();
    virtual long __stdcall slot5();
    virtual long __stdcall slot6();
    virtual long __stdcall slot7();
    virtual long __stdcall slot8();
    virtual long __stdcall slot9();
    virtual long __stdcall slot10();
    virtual long __stdcall slot11();
    virtual long __stdcall slot12();
    virtual long __stdcall slot13(int value);
};

struct Frame_0010FA60 {
    char unknown_00[0x14];
    float first[16];
};

struct Model_00133370 {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5(void *motion, int time);

    Surface_0010DC60 *surface;
    Frame_0010FA60 *frames;

    void func_00047F40(int value);
};

struct Owner_0010DC60 {
    char unknown_0000[0x16ac];
    unsigned int flags;
};

// A direct child of Node (table 0x1D2370, constructor func_0010D820, destructor func_0010D9D0).
struct Object_0010D820 : Node {
    virtual ~Object_0010D820();
    virtual void func_00011C80(int argument);

    int unknown_040;
    Model_00133370 *model;
    void *motion;
    int time;
    Interface_0010D820 *resource;
    int quadCount;
    Vertex_0010D820 vertices[4];
    int count;
    char unknown_bc[0x14];
    int digits[2];
    int maxCount;
    int view;
    float scale;
    int texture;
    char unknown_e8[0xc];
    Vector3 position;
    int ownerId;
};

// Slot 3: on 0/3/5/8 while owner flag 0x4000000 is set, draws the two spray-can digit quads via the resource at 0x50
// and the 3D can model at 0x44 (red when empty, green when full, scaled when scale > 1) under a directional white
// light; on 2/7 sets depth 0.9.
void Object_0010D820::func_00011C80(int argument)
{
    Owner_0010DC60 *owner = (Owner_0010DC60 *)data_0022FCE0->func_000128C0(ownerId);
    switch (argument) {
    case 0:
    case 3:
    case 5:
    case 8: {
        if (!(owner->flags & 0x4000000)) {
            break;
        }
        int saved = data_001FA1D0;
        setRenderState(1);
        if (resource) {
            if (data_00251D58 != -1) {
                data_00251D58 = -1;
                data_00251D6C->slot81(1, -1);
            }
            if (data_00251D54 != texture) {
                data_00251D54 = texture;
                data_00251D6C->slot81(0, texture);
            }
            if (resource->slot3() >= 0) {
                for (int i = 0; i < 2; i++) {
                    vertices[0].x = data_00221248 + data_00221250[data_0022FCE0->func_000127E0(0xc)][view].x + i * 16.0f;
                    vertices[0].y = data_0022124C + data_00221250[data_0022FCE0->func_000127E0(0xc)][view].y;
                    vertices[1].x = vertices[0].x + 16.0f;
                    vertices[1].y = vertices[0].y;
                    vertices[2].x = vertices[0].x;
                    vertices[2].y = vertices[0].y + 19.0f;
                    vertices[3].x = vertices[1].x;
                    vertices[3].y = vertices[2].y;
                    vertices[0].u = data_002206A8[digits[i]].u0;
                    vertices[0].v = data_002206A8[digits[i]].v0;
                    vertices[1].u = data_002206A8[digits[i]].u1;
                    vertices[1].v = data_002206A8[digits[i]].v0;
                    vertices[2].u = data_002206A8[digits[i]].u0;
                    vertices[2].v = data_002206A8[digits[i]].v1;
                    vertices[3].u = data_002206A8[digits[i]].u1;
                    vertices[3].v = data_002206A8[digits[i]].v1;
                    resource->slot5(vertices, 0);
                }
                resource->slot8(1.4f, 0.0f);
                quadCount = resource->slot4();
                resource->slot10(quadCount);
            }
        }
        if (model) {
            model->surface->slot13(0);
            data_00251D6C->slot33(-24.9f);
            func_001BAA00();
            Light_00046920 light = *data_001F963C;
            light.direction.x = 0.0f;
            light.direction.y = 0.0f;
            light.direction.z = 1.0f;
            light.value_50 = 0;
            light.color_04 = 0xffffff;
            light.color_08 = 0;
            data_001F93C8.func_000466D0();
            data_001F93C8.func_00046740(&light);
            data_001F93C8.func_00046940(0);
            func_001BAAA0(&position.x);
            if (count <= 0) {
                model->func_00047F40(0xffff0000);
            } else if (count >= maxCount) {
                model->func_00047F40(0xff32ff64);
            } else {
                model->func_00047F40(-1);
            }
            func_001BA9C0();
            if (scale > 1.0f) {
                func_001BAAA0(&data_00221340[data_0022FCE0->func_000127E0(0xc)][view].x);
                func_001BAAA0(model->frames->first);
                func_001BB230(scale, scale, scale);
                func_001BAAE0(model->frames->first);
            }
            model->slot5(motion, time);
            func_001BAA50();
            if (count <= 0) {
                model->func_00047F40(-1);
            }
            data_001F93C8.func_00046A30();
            func_001BAA50();
            data_00251D6C->slot33(0.0f);
        }
        setRenderState(saved);
        break;
    }
    case 2:
    case 7:
        depth = 0.9f;
        break;
    }
}
