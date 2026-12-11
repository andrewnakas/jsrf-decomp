/* fuzzy: 96.0 */
/* sym: ?func_00011C80@Object_0010C2B0@@UAEXH@Z = 0x0010CA60 */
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

struct Vector3 {
    float x;
    float y;
    float z;
};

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
void func_001BAA60(float x, float y, float z);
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
    virtual void __stdcall slot82();
    virtual void __stdcall slot83();
    virtual void __stdcall slot84();
    virtual void __stdcall slot85();
    virtual void __stdcall slot86();
    virtual void __stdcall slot87();
    virtual void __stdcall slot88();
    virtual void __stdcall slot89();
    virtual void __stdcall slot90();
    virtual void __stdcall slot91();
    virtual void __stdcall slot92();
    virtual void __stdcall slot93();
    virtual void __stdcall slot94();
    virtual void __stdcall slot95();
    virtual void __stdcall slot96();
    virtual void __stdcall slot97();
    virtual void __stdcall slot98();
    virtual void __stdcall slot99();
    virtual void __stdcall slot100();
    virtual void __stdcall slot101();
    virtual void __stdcall slot102();
    virtual void __stdcall slot103();
    virtual void __stdcall slot104();
    virtual void __stdcall slot105();
    virtual void __stdcall slot106();
    virtual void __stdcall slot107();
    virtual void __stdcall slot108();
    virtual void __stdcall slot109();
    virtual void __stdcall slot110(unsigned int stage, int kind, unsigned int value);
    virtual void __stdcall slot111(unsigned int stage, int kind, unsigned int *value);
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

struct Part_0010CA60 {
    char unknown_00[0x10];
    unsigned int material;
};

struct Mesh_0010CA60 {
    char unknown_00[0xc];
    Part_0010CA60 *parts;
};

struct Frame_0010CA60 {
    char unknown_00[0x14];
    float first[16];
};

// A model func_00025700 loads: slot 5 draws it.
struct Model_0010CA60 {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5(void *motion, int time);

    int unknown_04;
    Mesh_0010CA60 *mesh;
};

// A character model: its frame matrix at +0x14 of the block at +8.
struct Character_0010CA60 {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5(void *motion, int time);

    int unknown_04;
    Frame_0010CA60 *frames;
};

struct Vertex_0010C610 {
    float x;
    float y;
    int index;
    unsigned int color;
    float u;
    float v;
};

// The texture coordinates of a digit glyph.
struct Rect_00101F20 {
    float u0;
    float v0;
    float u1;
    float v1;
};

extern Rect_00101F20 data_002206A8[];

// The two-digit score quads of a player.
struct Batch_0010CA60 {
    virtual long __stdcall slot0();
    virtual long __stdcall slot1();
    virtual long __stdcall slot2();
    virtual long __stdcall slot3();
    virtual long __stdcall slot4();
    virtual long __stdcall slot5(Vertex_0010C610 *quad, int flags);
    virtual long __stdcall slot6();
    virtual long __stdcall slot7();
    virtual long __stdcall slot8(float depth, int flags);
    virtual long __stdcall slot9();
    virtual long __stdcall slot10(long value);
};

struct Entry_0010C610 {
    Vector3 pos1;
    Vector3 pos2;
    char unknown_18[0xc];
    Vertex_0010C610 quad1[4];
    Vertex_0010C610 quad2[4];
    Model_0010CA60 *spriteModel;
    Character_0010CA60 *charModel;
    int charIndex;
    unsigned int color;
    int score;
    int kind;
    int team;
    int teamKey;
};

// A direct child of Node (table 0x1D22E0, constructor func_0010C2B0, destructor func_0010C5B0).
struct Object_0010C2B0 : Node {
    virtual ~Object_0010C2B0();
    virtual void func_00011C80(int argument);

    int func_0010C280(int value);

    int unknown_040;
    Batch_0010CA60 *batch;
    int unknown_048;
    Entry_0010C610 entries[4];
    int texture;
    int unknown_460;
    int value_464;
    int value_468;
    int state;
    int value_470;
    int value_474;
    unsigned int mode;
    int unknown_47c;
    Vector3 position;
};

// Slot 3: when the state at 0x46c is 2, on 0/3/5/8 draws each player's sprite (tinted by its colour) and character
// model (scaled 0.3) under a directional white light, then the two digits of its score; on 2/7 sets depth 0.9.
void Object_0010C2B0::func_00011C80(int argument)
{
    if (state != 2)
    {
        return;
    }
    switch (argument)
    {
    case 0:
    case 3:
    case 5:
    case 8: {
        int saved = data_001FA1D0;
        setRenderState(1);
        data_00251D6C->slot33(-22.0f);
        func_001BAA00();
        func_001BAAA0(&position.x);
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
        for (int i = 0; i < 4; i++)
        {
            Entry_0010C610 *entry = &entries[i];
            if (entry->spriteModel && entry->charModel && entry->kind)
            {
                func_001BA9C0();
                unsigned int savedColor;
                data_00251D6C->slot111(entry->spriteModel->mesh->parts->material, 1, &savedColor);
                data_00251D6C->slot110(entry->spriteModel->mesh->parts->material, 1, entry->color);
                func_001BAA60(entry->pos1.x, entry->pos1.y, entry->pos1.z + 0.5f);
                entry->spriteModel->slot5(0, 0);
                data_00251D6C->slot110(entry->spriteModel->mesh->parts->material, 1, savedColor);
                func_001BAA50();

                func_001BA9C0();
                func_001BAAE0(entry->charModel->frames->first);
                func_001BAA60(entry->pos2.x, entry->pos2.y, entry->pos2.z);
                func_001BAAA0(entry->charModel->frames->first);
                func_001BB230(0.3f, 0.3f, 0.3f);
                func_001BAAE0(entry->charModel->frames->first);
                entry->charModel->slot5(0, 0);
                func_001BAA50();

                if (batch)
                {
                    if (data_00251D58 != -1)
                    {
                        data_00251D58 = -1;
                        data_00251D6C->slot81(1, -1);
                    }
                    if (data_00251D54 != texture)
                    {
                        data_00251D54 = texture;
                        data_00251D6C->slot81(0, texture);
                    }
                    if (batch->slot3() >= 0)
                    {
                        float left = entry->pos1.x * 10.0f + 16.0f;
                        entry->quad1[0].x = left;
                        float top = -(entry->pos1.y * 10.0f) - 4.0f;
                        entry->quad1[0].y = top;
                        entry->quad1[1].x = 16.0f + left;
                        entry->quad1[1].y = top;
                        entry->quad1[2].x = left;
                        top += 19.0f;
                        entry->quad1[2].y = top;
                        entry->quad1[3].x = 16.0f + left;
                        entry->quad1[3].y = top;
                        entry->quad1[0].u = data_002206A8[entry->score / 10].u0;
                        entry->quad1[0].v = data_002206A8[entry->score / 10].v0;
                        entry->quad1[1].u = data_002206A8[entry->score / 10].u1;
                        entry->quad1[1].v = data_002206A8[entry->score / 10].v0;
                        entry->quad1[2].u = data_002206A8[entry->score / 10].u0;
                        entry->quad1[2].v = data_002206A8[entry->score / 10].v1;
                        entry->quad1[3].u = data_002206A8[entry->score / 10].u1;
                        entry->quad1[3].v = data_002206A8[entry->score / 10].v1;
                        batch->slot5(entry->quad1, 0);

                        left = entry->pos1.x * 10.0f + 32.0f;
                        entry->quad2[0].x = left;
                        top = -(entry->pos1.y * 10.0f) - 4.0f;
                        entry->quad2[0].y = top;
                        entry->quad2[1].x = 16.0f + left;
                        entry->quad2[1].y = top;
                        entry->quad2[2].x = left;
                        top += 19.0f;
                        entry->quad2[2].y = top;
                        entry->quad2[3].x = 16.0f + left;
                        entry->quad2[3].y = top;
                        int ones = func_0010C280(entry->score);
                        entry->quad2[0].u = data_002206A8[ones].u0;
                        entry->quad2[0].v = data_002206A8[ones].v0;
                        entry->quad2[1].u = data_002206A8[ones].u1;
                        entry->quad2[1].v = data_002206A8[ones].v0;
                        entry->quad2[2].u = data_002206A8[ones].u0;
                        entry->quad2[2].v = data_002206A8[ones].v1;
                        entry->quad2[3].u = data_002206A8[ones].u1;
                        entry->quad2[3].v = data_002206A8[ones].v1;
                        batch->slot5(entry->quad2, 0);
                    }
                    batch->slot8(1.4f, 0);
                    long count = batch->slot4();
                    batch->slot10(count);
                }
            }
        }
        data_001F93C8.func_00046A30();
        func_001BAA50();
        data_00251D6C->slot33(0.0f);
        setRenderState(saved);
        break;
    }
    case 2:
    case 7:
        depth = 0.9f;
        break;
    }
}
