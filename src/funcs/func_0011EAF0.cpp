/* sym: ?func_00011C80@Object_0011E9D0@@UAEXH@Z = 0x0011EAF0 */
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
};

extern Device_00251D6C *data_00251D6C;

struct Game {
    void *func_000128C0(int id);
};

extern Game *data_0022FCE0;

struct Object_00043700 {
    int func_00043700();
};

extern Object_00043700 data_001FC724;
extern int *data_001FBB68[];

struct Frame_0010FA60 {
    char unknown_00[0x14];
    float first[16];
    float second[16];
};

struct Model_00133370 {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5(void *motion, float time);

    void *surface;
    Frame_0010FA60 *frames;
    char unknown_0c[0x4c];
    float alpha;

    void func_00047F40(int value);
};

void __fastcall func_001BA9C0();
void func_001BAA00();
void __fastcall func_001BAA50();
void __fastcall func_001BAAA0(float *vector);
void __fastcall func_001BAAE0(float *matrix);
void func_001BB230(float x, float y, float z);
void func_001BB670(float angle);
unsigned int func_0014C690(float value);
void func_0003D5D0(float x, float y, float scale, unsigned int color, float first, float second, int text);

struct Node {
    Node(Node *owner, int id, unsigned int flags);
    virtual ~Node();
    virtual void func_00011C90();
    virtual void func_00011C90_1();
    virtual void func_00011C80(int argument);
    virtual void func_00011C90_2();
    virtual void func_00011C90_3();
    virtual void func_00011C80_1(int argument);
    virtual void func_00011C90_4();
    virtual void func_00011C90_5();
    virtual void func_00011C80_2(int argument);
    virtual void func_00011C90_6();
    virtual void func_00011C90_7();
    virtual void func_00011C80_3(int argument);
    virtual void func_00011C90_8();
    virtual void func_00011C90_9();
    virtual void func_00011C80_4(int argument);

    unsigned int flags;
    int id;
    unsigned int mask;
    float depth;
    int sortKey;
    char unknown_18[0xc];
    Node *parent;
    Node *child;
    Node *previous;
    Node *next;
    char unknown_34[0x10];
};

struct Object_0011E9D0 : Node {
    virtual void func_00011C80(int argument);

    int unknown_44;
    int selected;
    int unknown_4c;
    Model_00133370 *models[2];
    char unknown_58[8];
    Vector3 position;
    char unknown_6c[8];
    float fade;
    int unknown_78;
    float alpha;
    int labelIndex;
};

// Slot 3 of Object_0011E9D0: draws its two menu icon models with highlight pulse and label text for
// passes 0 and 8, and sets depth to 1.0f for passes 0, 7, and 8 when object 0x12af exists.
void Object_0011E9D0::func_00011C80(int argument)
{
    if (!data_0022FCE0->func_000128C0(0x12af))
        return;

    switch (argument) {
    case 0:
    case 8: {
        data_00251D6C->slot33(-25.0f);
        func_001BAA00();
        func_001BAAA0(&position.x);
        func_001BB670(-1.0f);
        Light_00046920 light = *data_001F963C;
        light.direction.x = 0.0f;
        light.direction.y = 0.0f;
        light.direction.z = 1.0f;
        light.value_50 = 0;
        light.color_04 = 0xffffff;
        light.color_08 = 0x644600;
        data_001F93C8.func_000466D0();
        data_001F93C8.func_00046740(&light);
        data_001F93C8.func_00046940(0);

        for (int i = 0; i < 2; i++) {
            if (models[i]) {
                if (selected == i) {
                    float scale = (0.5f - alpha) + 1.0f;
                    unsigned int shade = func_0014C690(255.0f - fade * 155.0f);
                    func_001BA9C0();
                    func_001BB670(0.5f);
                    if (scale > 1.0f) {
                        func_001BAAA0(models[i]->frames->second);
                        func_001BAAA0(models[i]->frames->first);
                        func_001BB230(scale, scale, 0.0f);
                        func_001BAAE0(models[i]->frames->first);
                        func_001BAAE0(models[i]->frames->second);
                    }
                    if (alpha < 1.0f)
                        models[i]->alpha = alpha;
                    models[i]->slot5(0, 0.0f);
                    if (alpha < 1.0f)
                        models[i]->alpha = -1.0f;
                    func_001BAA50();
                    models[i]->func_00047F40(0xffff0000 | (shade << 8) | shade);
                    models[i]->slot5(0, 0.0f);
                    models[i]->func_00047F40(-1);
                } else {
                    models[i]->slot5(0, 0.0f);
                }
            }
        }

        data_001F93C8.func_00046A30();
        func_001BAA50();
        data_00251D6C->slot33(0.0f);
        if (labelIndex != -1) {
            func_0003D5D0(232.0f, 374.0f, 1.1f, 0xffffffff, 0.8f, 0.8f,
                          data_001FBB68[data_001FC724.func_00043700()][labelIndex]);
        }
        depth = 1.0f;
        break;
    }
    case 7:
        depth = 1.0f;
        break;
    }
}
