/* sym: ?func_00011C80@Object_0011E2A0@@UAEXH@Z = 0x0011E420 */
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

struct Game {
    void *func_000128C0(int id);
};

struct Object_00043700 {
    int func_00043700();
};

// A block of object 0x12af (0x50 bytes): set, and its name (wide) at +0x10.
struct Block_00067A20 {
    int set;
    char unknown_04[0xc];
    unsigned short name[32];
};

struct Object_00067380 {
    int func_000673A0(int list, int index);
    Block_00067A20 *func_00067A20(int index);
};

// The models at +0x54..: slot 5 draws one, +0x58 is its alpha (-1 for none).
struct Model_0011E420 {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5(int first, int second);

    char unknown_04[0x54];
    float alpha;
};

struct Animated_0011E420 {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5(void *motion, float time);
};

// The class whose table is at 0x1D8E88.
struct Object_0011E2A0 : Node {
    virtual void func_00011C80(int argument);

    int kind;
    int unknown_48;
    int current;
    int unknown_50;
    Model_0011E420 *model_54;
    Model_0011E420 *model_58;
    Model_0011E420 *model_5c;
    Model_0011E420 *model_60;
    char unknown_64[0x24];
    Vector3 position;
    Animated_0011E420 *model_94;
    void *motion;
    float time;
    char unknown_a0[0x8];
    float fade;
};

void __fastcall func_001BA9C0();
void func_001BAA00();
void __fastcall func_001BAA50();
void __fastcall func_001BAAA0(float *vector);
void func_001BB230(float x, float y, float z);
void func_001BB670(float angle);
void func_0003D5D0(float x, float y, float scale, unsigned int color, float first, float second, int text);

extern Game *data_0022FCE0;
extern Device_00251D6C *data_00251D6C;
extern Object_00046670 data_001F93C8;
extern Light_00046920 *data_001F963C;
extern Object_00043700 data_001FC724;
extern Vector3 data_002259F0[];
extern int *data_002259D8[];
extern int *data_001F9754[];

// Slot 3 (nothing without object 0x12af): on passes 0 and 8 draws, under a white light from +z at +0x88, the
// animated model at +0x94, the model at +0x54 turned by -1, the model at +0x58 at spot 0 and the one at +0x5c at
// spots 1-8 of data_002259F0 (plain when list 0 of object 0x12af has the spot, the current one also fading in by
// +0xa8; else at alpha 0.7 when its block is set) and the one at +0x60 at spots 9-12; then the caption of kind +0x44
// and the current spot's name (its block's wide name in bytes, else the default text); passes 0, 7 and 8 set the
// depth to 1.
void Object_0011E2A0::func_00011C80(int pass)
{
    Light_00046920 light;
    Object_00067380 *list = (Object_00067380 *)data_0022FCE0->func_000128C0(0x12af);
    if (!list) {
        return;
    }
    switch (pass) {
    case 0:
    case 8: {
        data_00251D6C->slot33(-25.0f);
        func_001BAA00();
        func_001BAAA0(&position.x);
        light = *data_001F963C;
        light.direction.x = 0.0f;
        light.direction.y = 0.0f;
        light.direction.z = 1.0f;
        light.value_50 = 0;
        light.color_04 = 0xffffff;
        light.color_08 = 0x644600;
        data_001F93C8.func_000466D0();
        data_001F93C8.func_00046740(&light);
        data_001F93C8.func_00046940(0);
        if (model_94) {
            model_94->slot5(motion, time);
        }
        if (model_54) {
            func_001BA9C0();
            func_001BB670(-1.0f);
            model_54->slot5(0, 0);
            func_001BAA50();
        }
        if (model_58) {
            func_001BA9C0();
            func_001BAAA0(&data_002259F0[0].x);
            if (list->func_000673A0(0, 0)) {
                if (current == 0) {
                float scale = 0.5f - fade + 1.0f;
                func_001BA9C0();
                func_001BB670(0.5f);
                if (scale > 1.0f) {
                    func_001BB230(scale, scale, 0.0f);
                }
                if (fade < 1.0f) {
                    model_58->alpha = fade;
                }
                model_58->slot5(0, 0);
                if (fade < 1.0f) {
                    model_58->alpha = -1.0f;
                }
                func_001BAA50();
            }
                model_58->slot5(0, 0);
            } else {
                model_58->alpha = 0.7f;
                model_58->slot5(0, 0);
                model_58->alpha = -1.0f;
            }
            func_001BAA50();
        }
        if (model_5c) {
            for (int i = 1; i < 9; i++) {
                func_001BA9C0();
                func_001BAAA0(&data_002259F0[i].x);
                if (list->func_000673A0(0, i)) {
                    if (current == i) {
                    float scale = 0.5f - fade + 1.0f;
                    func_001BA9C0();
                    func_001BB670(0.5f);
                    if (scale > 1.0f) {
                        func_001BB230(scale, scale, 0.0f);
                    }
                    if (fade < 1.0f) {
                        model_5c->alpha = fade;
                    }
                    model_5c->slot5(0, 0);
                    if (fade < 1.0f) {
                        model_5c->alpha = -1.0f;
                    }
                    func_001BAA50();
                }
                    model_5c->slot5(0, 0);
                } else if (list->func_00067A20(i)->set != 0) {
                    model_5c->alpha = 0.7f;
                    model_5c->slot5(0, 0);
                    model_5c->alpha = -1.0f;
                }
                func_001BAA50();
            }
        }
        if (model_60) {
            for (int k = 9; k < 13; k++) {
                func_001BA9C0();
                func_001BAAA0(&data_002259F0[k].x);
                model_60->slot5(0, 0);
                func_001BAA50();
            }
        }
        data_001F93C8.func_00046A30();
        func_001BAA50();
        data_00251D6C->slot33(0.0f);
        func_0003D5D0(86.0f, 90.0f, 1.1f, 0xffffffff, 0.8f, 0.8f, data_002259D8[data_001FC724.func_00043700()][kind]);
        if (current == 0) {
            func_0003D5D0(240.0f, 374.0f, 1.1f, 0xffffffff, 0.8f, 0.8f, data_001F9754[data_001FC724.func_00043700()][8]);
        } else {
            Block_00067A20 *item = list->func_00067A20(current);
            unsigned short *p = item->name;
            if (*p == 0) {
                func_0003D5D0(240.0f, 374.0f, 1.1f, 0xffffffff, 0.8f, 0.8f, data_001F9754[data_001FC724.func_00043700()][current - 1]);
            } else {
                char buffer[64];
                unsigned int j = 0;
                int length = 0;
                if (*p > 0) {
                    char *bytes = (char *)item->name;
                    do {
                        if (*p > 0xff) {
                            buffer[length++] = *p >> 8;
                            buffer[length++] = *bytes;
                        } else {
                            buffer[length++] = *bytes;
                        }
                        if (j >= 31) {
                            break;
                        }
                        p++;
                        j++;
                        bytes = (char *)p;
                    } while (*p > 0);
                }
                buffer[length] = 0;
                func_0003D5D0(240.0f, 374.0f, 1.1f, 0xffffffff, 0.8f, 0.8f, (int)buffer);
            }
        }
    }
    case 7:
        depth = 1.0f;
        break;
    }
}
