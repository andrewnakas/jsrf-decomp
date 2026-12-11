/* sym: ?func_00011C80@Object_0011AC40@@UAEXH@Z = 0x0011AC50 */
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

struct Vector3 {
    float x;
    float y;
    float z;
};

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

struct Object_00043700 {
    int func_00043700();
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

// A frame of a model: its matrix at +0x14.
struct Frame_0011AC50 {
    char unknown_00[0x14];
    float local[16];
};

// A model with a colour (func_00047F40); slot 5 draws it.
struct Model_00133370 {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5(int first, int second);

    int unknown_04;
    Frame_0011AC50 *frame;

    void func_00047F40(int value);
};

// An entry of the 24-entry menu (0x20 bytes): its model and text index, and whether it can be chosen.
struct Entry_0011AC50 {
    int index;
    int unknown_04;
    int enabled;
    char unknown_0c[0x14];
};

// The class whose table is at 0x1D7D00.
struct Object_0011AC40 : Node {
    virtual void func_00011C80(int argument);

    unsigned int state;
    char unknown_48[0x4];
    Vector3 position;
    char unknown_58[0x4];
    int current;
    Model_00133370 *models[24];
    Model_00133370 *parts[7];
    Model_00133370 *model_dc;
    float *values;
    Entry_0011AC50 entries[24];
};

void __fastcall func_001BA9C0();
void func_001BAA00();
void __fastcall func_001BAA50();
void func_001BAA60(float x, float y, float z);
void __fastcall func_001BAAA0(float *vector);
void __fastcall func_001BAAE0(float *matrix);
void func_001BB230(float x, float y, float z);
void func_001BB960(float value);
float func_0003D750(float scale, int text);
void func_0003D5D0(float x, float y, float scale, unsigned int color, float first, float second, int text);

extern Device_00251D6C *data_00251D6C;
extern Object_00046670 data_001F93C8;
extern Light_00046920 *data_001F963C;
extern Object_00043700 data_001FC724;
extern const char **data_0021BC60[];
extern unsigned int data_0021C450[];
extern int *data_0022549C[];

// Slot 3: on passes 0 and 8 in states 3, 5 and 6 draws, under a light from +z at +0x4c, the model at +0xdc, the
// previous and next enabled entries' models (shrunk, at 13 and 51) and the current one's (at 32) with their names,
// and the seven parts at +0xc0 turned by the current entry's values (+0xe0, seven a model) with their captions;
// pass 7 sets the depth to 1.
void Object_0011AC40::func_00011C80(int pass)
{
    switch (pass) {
    case 0:
    case 8: {
        if (state != 3 && (state <= 4 || state > 6)) {
            break;
        }
        data_00251D6C->slot33(-25.0f);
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
        if (model_dc) {
            model_dc->slot5(0, 0);
        }
        int k = current - 1;
        if (k < 0) {
            k = 23;
        }
        while (entries[k].enabled != 1) {
            k--;
            if (k < 0) {
                k = 23;
            }
        }
        Entry_0011AC50 *entry = &entries[k];
        if (models[entry->index]) {
            func_001BA9C0();
            func_001BAAE0(models[entry->index]->frame->local);
            func_001BAA60(13.0f, -39.0f, -2.0f);
            func_001BAAA0(models[entry->index]->frame->local);
            func_001BB230(0.6f, 0.6f, 1.0f);
            func_001BAAE0(models[entry->index]->frame->local);
            models[entry->index]->func_00047F40(0xff323232);
            models[entry->index]->slot5(0, 0);
            models[entry->index]->func_00047F40(0xff94ffdb);
            func_001BAA50();
        }
        float width = func_0003D750(0.6f, (int)data_0021BC60[data_001FC724.func_00043700()][data_0021C450[entry->index]]) * 0.5f;
        func_0003D5D0(130.0f - width, 416.0f, 1.1f, 0xff000064, 0.6f, 0.6f,
                      (int)data_0021BC60[data_001FC724.func_00043700()][data_0021C450[entry->index]]);
        if (models[entries[current].index]) {
            func_001BA9C0();
            func_001BAAE0(models[entries[current].index]->frame->local);
            func_001BAA60(32.0f, -39.0f, -2.0f);
            models[entries[current].index]->func_00047F40(0xff323232);
            models[entries[current].index]->slot5(0, 0);
            models[entries[current].index]->func_00047F40(0xff94ffdb);
            func_001BAA50();
        }
        for (int i = 0; i < 7; i++) {
            if (parts[i]) {
                func_001BA9C0();
                func_001BAAA0(parts[i]->frame->local);
                func_001BB960(values[entries[current].index * 7 + i]);
                func_001BAAE0(parts[i]->frame->local);
                parts[i]->slot5(0, 0);
                func_001BAA50();
            }
            func_0003D5D0(340.0f, (i * 16.0f) + 230.0f, 1.1f, 0xff000064, 0.53f, 0.53f,
                          data_0022549C[data_001FC724.func_00043700()][i]);
        }
        width = func_0003D750(0.8f, (int)data_0021BC60[data_001FC724.func_00043700()][data_0021C450[entries[current].index]]) * 0.5f;
        func_0003D5D0(320.0f - width, 416.0f, 1.1f, 0xff000064, 0.8f, 0.8f,
                      (int)data_0021BC60[data_001FC724.func_00043700()][data_0021C450[entries[current].index]]);
        k = current + 1;
        if (k >= 24) {
            k = 0;
        }
        while (entries[k].enabled != 1) {
            k++;
            if (k >= 24) {
                k = 0;
            }
        }
        entry = &entries[k];
        if (models[entry->index]) {
            func_001BA9C0();
            func_001BAAE0(models[entry->index]->frame->local);
            func_001BAA60(51.0f, -39.0f, -2.0f);
            func_001BAAA0(models[entry->index]->frame->local);
            func_001BB230(0.6f, 0.6f, 1.0f);
            func_001BAAE0(models[entry->index]->frame->local);
            models[entry->index]->func_00047F40(0xff323232);
            models[entry->index]->slot5(0, 0);
            models[entry->index]->func_00047F40(0xff94ffdb);
            func_001BAA50();
        }
        width = func_0003D750(0.6f, (int)data_0021BC60[data_001FC724.func_00043700()][data_0021C450[entry->index]]) * 0.5f;
        func_0003D5D0(510.0f - width, 416.0f, 1.1f, 0xff000064, 0.6f, 0.6f,
                      (int)data_0021BC60[data_001FC724.func_00043700()][data_0021C450[entry->index]]);
        data_001F93C8.func_00046A30();
        func_001BAA50();
        data_00251D6C->slot33(0.0f);
        break;
    }
    case 7:
        depth = 1.0f;
        break;
    }
}
