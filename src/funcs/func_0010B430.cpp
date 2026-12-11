/* sym: ?func_00011C80@Object_0010AF00@@UAEXH@Z = 0x0010B430 */
struct Vector3 {
    float x;
    float y;
    float z;
};

struct Matrix_001BA950;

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

void __fastcall func_001BA8F0(Matrix_001BA950 *matrix);
void __fastcall func_001BA950(Matrix_001BA950 *matrix);
void __fastcall func_001BA9C0();
void func_001BAA00();
void __fastcall func_001BAA50();
void __fastcall func_001BAAA0(float *vector);
void __fastcall func_001BAAE0(float *matrix);
void func_001BB230(float x, float y, float z);
void func_001BB650(float distance);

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
    virtual void __stdcall slot81();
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

static __forceinline void setRenderState(int value)
{
    if (data_001FA1D0 != value) {
        data_001FA1D0 = value;
        data_00251D6C->slot73(value);
    }
}

struct Part_0010B430 {
    char unknown_00[0x10];
    unsigned int material;
};

struct Mesh_0010B430 {
    char unknown_00[0xc];
    Part_0010B430 *parts;
};

struct Sprite_0010B430 {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5(void *motion, int time);

    int unknown_04;
    Mesh_0010B430 *mesh;
};

struct Frame_0010FA60 {
    char unknown_00[0x14];
    float first[16];
    float second[16];
};

struct Object_00047470 {
    virtual ~Object_00047470();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6(Object_00047470 *model);

    int unknown_04;
    Frame_0010FA60 *frames;
    char unknown_0c[0x14];
    Matrix_001BA950 *matrices;

    void func_00047970(void *data, int argument);
};

struct Entry_0010B430 {
    Sprite_0010B430 *sprite;
    Object_00047470 *model;
    void *pose;
    void *motion;
    unsigned int color;
    int kind;
    int team;
    char unknown_1c[8];
    int time;
};

// A direct child of Node (table 0x1D20E0, constructor func_0010ABD0, destructor func_0010AF00).
struct Object_0010AF00 : Node {
    virtual ~Object_0010AF00();
    virtual void func_00011C80(int argument);

    int unknown_040;
    Entry_0010B430 entries[4];
    Sprite_0010B430 *firstModel;
    Sprite_0010B430 *secondModel;
    Vector3 position;
    int state;
    int unknown_0fc;
    int ownerId;
    float frameZ;
    char unknown_108[0x14];
    int secondTime;
};

// Slot 3: when state at 0xf8 is 2, on 0/3/5/8 draws firstModel at 0xe4, the 4 player HUD sprites and posed scaled-0.3
// character models, and secondModel at 0xe8 under a directional white light; on 2/7 sets depth 0.9.
void Object_0010AF00::func_00011C80(int argument)
{
    if (state != 2) {
        return;
    }
    switch (argument) {
    case 0:
    case 3:
    case 5:
    case 8: {
        int saved = data_001FA1D0;
        setRenderState(1);
        data_00251D6C->slot33(-24.9f);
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
        if (firstModel) {
            func_001BA9C0();
            func_001BB650(frameZ);
            firstModel->slot5(0, 0);
            func_001BAA50();
        }
        for (int i = 0; i < 4; i++) {
            if (entries[i].sprite && entries[i].model && entries[i].kind) {
                func_001BA9C0();
                unsigned int savedColor;
                data_00251D6C->slot111(entries[i].sprite->mesh->parts->material, 1, &savedColor);
                data_00251D6C->slot110(entries[i].sprite->mesh->parts->material, 1, entries[i].color);
                entries[i].sprite->slot5(entries[i].pose, entries[i].time);
                data_00251D6C->slot110(entries[i].sprite->mesh->parts->material, 1, savedColor);
                func_001BAA50();

                func_001BA9C0();
                entries[i].model->func_00047970(entries[i].motion, entries[i].time);
                func_001BA8F0(entries[i].model->matrices);
                func_001BAAE0(entries[i].model->frames->first);
                func_001BAAA0(entries[i].model->frames->second);
                func_001BAAA0(entries[i].model->frames->first);
                func_001BB230(0.3f, 0.3f, 0.3f);
                func_001BAAE0(entries[i].model->frames->first);
                func_001BAAE0(entries[i].model->frames->second);
                func_001BA950(entries[i].model->matrices);
                entries[i].model->slot6(entries[i].model);
                func_001BAA50();
            }
        }
        if (secondModel) {
            func_001BA9C0();
            secondModel->slot5(entries[0].pose, secondTime);
            func_001BAA50();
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
