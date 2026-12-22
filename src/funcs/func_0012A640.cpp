struct Game {
    void *func_000128C0(int id);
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

struct Transform_000704E0 {
    float scale;
    float unknown_04;
    float unknown_08;
    float unknown_0c;
    float unknown_10;
    float rate;
};

struct Object_00046670 {
    void func_000466D0();
    void func_00046740(Light_00046920 *light);
    void func_00046920(Light_00046920 *light);
    void func_00046940(int enable);
    void func_00046A30();
};

// The device at data_00251D6C: slot 33 takes a float.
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
    virtual void __stdcall slot30(const void *viewport);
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
    virtual long __stdcall slot42(int target);
    virtual void __stdcall slot43();
    virtual long __stdcall slot44();
    virtual long __stdcall slot45();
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
    virtual void __stdcall slot71(int value);
    virtual void __stdcall slot72();
    virtual void __stdcall slot73(int value);
    virtual void __stdcall slot74(int source, int destination);
    virtual void __stdcall slot75();
    virtual void __stdcall slot76();
    virtual void __stdcall slot77();
    virtual void __stdcall slot78();
    virtual void __stdcall slot79();
    virtual void __stdcall slot80();
    virtual void __stdcall slot81(int stage, int texture);
    virtual void __stdcall slot82(int stage, int value);
    virtual void __stdcall slot83();
    virtual void __stdcall slot84();
    virtual void __stdcall slot85(int first, int second);
};

// A model's effect: slot 12 sets a stage value, slot 13 ends it, slot 14 gives a stage its transform.
struct Interface_00128680 {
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
    virtual long __stdcall slot12(int stage, int value);
    virtual long __stdcall slot13(int stage);
    virtual long __stdcall slot14(int stage, Transform_000704E0 *transform);
};

// An animation: its frame count at +2.
struct Animation_0012A640 {
    short unknown_0;
    short frames;
};

// A texture binding of a model (+0x60): its texture at +4.
struct Binding_0012A640 {
    int value;
    int texture;
};

// A model with a colour (func_00047F40); its slot 5 poses it with an animation at a frame.
struct Model_00133370 {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5(Animation_0012A640 *animation, float frame);

    Interface_00128680 *effect;
    char unknown_08[8];
    int mode;
    char unknown_14[0x10];
    unsigned int flags;
    char unknown_28[0x38];
    Binding_0012A640 *binding;

    void func_00047F40(int value);
};

struct Object_00070850 {
    void func_00070960(int index);
};

// Object 0x1de2.
struct Object_00120420 {
    char unknown_0000[0x1c8];
    int scene;
    int step;
    char unknown_01d0[0xc];
    int layout;
    char unknown_01e0[0x2a0];
    float value_480;
    char unknown_0484[0xc];
    Vector3 position;
    char unknown_049c[0x40c];
    int target;
    char unknown_08ac[0x2bc];
    int red;
    int green;
    int blue;
    int mode;
    char unknown_0b78[4];
    int value_b7c;
    unsigned int timer;
    float value_b84;
    float value_b88;
    char unknown_0b8c[0x38];
    int value_bc4;
    char unknown_0bc8[8];
    float value_bd0;
    float value_bd4;
    char unknown_0bd8[0x1cc];
    int value_da4;
    char unknown_0da8[0x330];
    int selected;
    char unknown_10dc[0x2c];
    int cursor;
    char unknown_110c[0x138c];
    Model_00133370 *models[0x80];
    Animation_0012A640 *animations[0xe3];
    Model_00133370 *layers[12];
    char unknown_2a54[0x448];
    unsigned char shown[0x80];
    float frames[0x80];
    unsigned char kinds[0x80];
    char unknown_319c[0x46];
    unsigned char layerShown[12];

    float value480() const
    {
        return value_480;
    }
};

// Object 0x1de6.
struct Object_00120170 {
    char unknown_00[0xec];
    Vector3 eye;
    Vector3 target;

    void func_001202E0();
};

// The class whose table is at 0x1DA350 (destructor 0x127E60).
struct Object_00127E60 {
    char unknown_00[0x44];
    int value_44;
    char unknown_48[0x40];
    float value_88;
    char unknown_8c[0xa0];
    int value_12c;

    void func_00128680(float alpha);
    void func_0012A640();
};

struct Scale_0012A640 {
    float x;
    float y;
};

struct Layout_00130DD0 {
    int pitch;
    char unknown_04[8];
    float width;
    float height;
    char unknown_14[0x8];
    float view_width;
    float view_height;
    char unknown_24[0x8];
};

struct Pair_0012A640 {
    float first;
    float second;
};

extern Game *data_0022FCE0;
extern Object_00046670 data_001F93C8;
extern Device_00251D6C *data_00251D6C;
extern int data_001FA1CC;
extern int data_001FA1D0;
extern int data_00251D44;
extern int data_00251D48;
extern int data_00251D54;
extern unsigned int data_00227A70;
extern int data_00258FA0;
extern float data_00258FA4;
extern float data_001DA398;
extern unsigned char data_0022781C[][5];
extern Scale_0012A640 data_0022C128[];
extern Layout_00130DD0 data_0022C158[];
extern Pair_0012A640 data_00227870[];
extern Transform_000704E0 data_00227854;

void __fastcall func_001BA9C0();
void func_001BAA00();
void __fastcall func_001BAA50();
void func_001BAA60(float x, float y, float z);
void __fastcall func_001BAF70(Vector3 *eye, Vector3 *target, int roll);
void func_001BB670(float angle);

void Object_00127E60::func_0012A640()
{
    Binding_0012A640 binding = {1, 0};
    Object_00120420 *menu = (Object_00120420 *)data_0022FCE0->func_000128C0(0x1de2);
    Object_00120170 *view = (Object_00120170 *)data_0022FCE0->func_000128C0(0x1de6);
    if (data_00258FA0 == 0) {
        data_00227A70 -= 8;
        if (data_00227A70 <= 0x60) {
            data_00258FA0 = 1;
        }
    } else {
        data_00227A70 += 8;
        if (data_00227A70 >= 0xff) {
            data_00258FA0 = 0;
        }
    }
    Animation_0012A640 *animation = menu->animations[1];
    if (animation) {
        float frame = data_00258FA4;
        frame += 1.0f;
        int frames = animation->frames;
        data_00258FA4 = frame;
        if (frame >= frames) {
            data_00258FA4 = 0.0f;
        }
    }
    if (data_00251D6C->slot44() < 0) {
        return;
    }
    if (data_001FA1D0 != 1) {
        data_001FA1D0 = 1;
        data_00251D6C->slot73(1);
    }
    if (data_001FA1CC != 1) {
        data_001FA1CC = 1;
        data_00251D6C->slot71(1);
    }
    if (data_00251D44 != 2) {
        data_00251D44 = 2;
        data_00251D6C->slot82(0, 2);
    }
    if (data_00251D48 != 0) {
        data_00251D48 = 0;
        data_00251D6C->slot82(1, 0);
    }
    data_00251D6C->slot74(0x302, 0x303);
    data_00251D6C->slot42(-1);
    data_00251D6C->slot30(0);
    float x = 0.0f;
    float y = 0.0f;
    if (menu->scene != 3 && data_0022781C[menu->mode][menu->layout] != 0) {
        x = menu->value_b84 + 40.0f;
        y = menu->value_b88 + 48.0f;
        if (menu->mode == 1) {
            x *= 0.5f;
        }
        if (menu->mode == 2) {
            x *= 0.25f;
        }
        if (menu->mode == 1) {
            y *= 0.5f;
        }
        if (menu->mode == 2) {
            y *= 0.25f;
        }
        x -= data_0022C158[menu->layout].view_width * 0.5f;
        y -= data_0022C158[menu->layout].view_height * 0.5f;
    }
    x *= data_0022C128[menu->layout].x;
    y = -(y * data_0022C128[menu->layout].y);
    func_001BA9C0();
    view->eye.x = x;
    view->target.x = x;
    view->eye.y = y;
    view->target.y = y;
    func_001BAF70(&view->eye, &view->target, 0);
    int i;
    for (i = 0; i < 12; i++) {
        if (menu->layerShown[i]) {
            func_001BA9C0();
            menu->layers[i]->effect->slot12(0, 0);
            if (i != 0 && i != 1) {
                data_00251D6C->slot85(0, 0);
                binding.texture = menu->target;
                menu->layers[i]->binding = &binding;
                func_001BB670(menu->value_480);
                menu->layers[i]->flags &= ~1;
                menu->layers[i]->mode = 0;
                menu->layers[i]->slot5(0, 0);
                if (data_00251D54 != -1) {
                    data_00251D54 = -1;
                    data_00251D6C->slot81(0, -1);
                }
                data_00251D6C->slot85(0, 1);
            } else {
                func_001BB670(menu->value_480);
                menu->layers[i]->flags &= ~1;
                menu->layers[i]->flags |= 1;
                menu->layers[i]->mode = 0;
                menu->layers[i]->slot5(0, 0);
            }
            menu->layers[i]->effect->slot13(0);
            func_001BAA50();
        }
    }
    view->func_001202E0();
    func_001BAA50();
    for (i = 0; i < 0x80; i++) {
        if (menu->shown[i]) {
            menu->models[i]->effect->slot12(0, 0);
            menu->models[i]->mode = 0;
            menu->models[i]->func_00047F40(-1);
            menu->models[i]->flags &= ~1;
            switch (i) {
            case 19:
            case 20:
            case 21: {
                func_001BAA00();
                func_001BAA60(menu->value_bd0 - x, menu->value_bd4 - y, menu->value_480);
                Light_00046920 light;
                data_001F93C8.func_00046920(&light);
                light.value_50 = 0;
                light.direction.x = 0.0f;
                light.direction.y = 0.0f;
                light.direction.z = 1.0f;
                light.color_04 = 0xffffff;
                light.color_08 = 0;
                data_001F93C8.func_000466D0();
                data_001F93C8.func_00046740(&light);
                data_001F93C8.func_00046940(0);
                menu->models[i]->flags &= ~1;
                // FAKEMATCH: a volatile read keeps this load before the test, where retail has it (0x12AAD4 `mov ecx`,
                // then 0x12AADB `je`); a plain read is moved into the branch and takes edx away from the colour.
                Model_00133370 *model = *(Model_00133370 *volatile *)&menu->models[i];
                if (i != 19) {
                    model->func_00047F40(0xff000000 | menu->red << 16 | menu->green << 8 | menu->blue);
                }
                menu->models[i]->mode = 0;
                if (i == 20) {
                    if (menu->timer == 0x4bf) {
                        ((Object_00070850 *)menu)->func_00070960(7);
                    }
                    if (menu->timer >= 0x4b0 && menu->value_b7c == 0) {
                        menu->models[i]->slot5(menu->animations[1], data_00258FA4);
                        if (menu->timer >= 0x4ec) {
                            menu->timer = 0;
                        }
                    } else {
                        menu->models[i]->slot5(0, 0);
                    }
                } else {
                    menu->models[i]->slot5(0, 0);
                }
                data_001F93C8.func_00046A30();
                data_00251D6C->slot33(0.0f);
                break;
            }
            case 48:
                func_001BA9C0();
                data_00251D6C->slot33(-9.0f);
                data_00227854.unknown_08 = data_00227870[menu->value_bc4].first;
                data_00227854.rate = data_00227870[menu->value_bc4].second;
                menu->models[i]->flags &= ~1;
                menu->models[i]->effect->slot12(0, 7);
                menu->models[i]->effect->slot14(0, &data_00227854);
                func_001BAA60(menu->position.x, menu->position.y, menu->position.z);
                menu->models[i]->slot5(0, 0);
                menu->models[i]->effect->slot13(0);
                data_00251D6C->slot33(0.0f);
                break;
            case 84:
            case 85:
            case 93: {
                func_001BA9C0();
                float offset;
                if (menu->step == 8) {
                    offset = (float)menu->cursor;
                    data_00251D6C->slot33(-11.0f);
                } else {
                    offset = (float)menu->value_da4;
                    data_00251D6C->slot33(-9.0f);
                }
                if (offset < 0.0f) {
                    if (offset == -2.0f) {
                        offset = 0.0f;
                    } else {
                        offset = data_001DA398;
                    }
                }
                func_001BAA60(menu->position.x + offset * 2.0f, menu->position.y, (menu->position.z - 0.01f));
                menu->models[i]->slot5(0, 0);
                data_00251D6C->slot33(0.0f);
                break;
            }
            case 1:
            case 3:
            case 5:
            case 7:
            case 9:
            case 11:
            case 13:
            case 15: {
                func_001BA9C0();
                data_00251D6C->slot33(-9.0f);
                func_001BAA60(menu->position.x, menu->position.y, menu->position.z);
                menu->models[i]->mode = 0;
                menu->models[i]->flags &= ~1;
                Model_00133370 *model = menu->models[i];
                if (value_44 == 3) {
                    model->func_00047F40(0xff606060);
                } else {
                    model->func_00047F40(-1);
                }
                menu->models[i]->slot5(0, 0);
                data_00251D6C->slot33(0.0f);
                break;
            }
            case 64:
            case 66:
            case 68:
            case 70:
            case 74:
            case 76:
            case 78:
            case 80: {
                func_001BA9C0();
                data_00251D6C->slot33(-9.0f);
                func_001BAA60(menu->position.x, menu->position.y, menu->position.z);
                menu->models[i]->mode = 0;
                menu->models[i]->flags &= ~1;
                Model_00133370 *model = menu->models[i];
                if (menu->scene == 3) {
                    if (value_12c == 0 && i != 70) {
                        model->func_00047F40(0xff606060);
                    }
                } else {
                    model->func_00047F40(-1);
                }
                menu->models[i]->slot5(0, 0);
                data_00251D6C->slot33(0.0f);
                break;
            }
            case 4:
            case 6:
            case 8:
            case 10:
            case 12:
            case 14:
            case 16:
            case 17:
            case 18:
            case 24:
            case 28:
            case 31:
            case 35:
            case 38:
            case 42:
            case 65:
            case 67:
            case 69:
            case 71:
            case 75:
            case 77:
            case 79:
            case 81:
            case 82:
            case 83:
                func_001BA9C0();
                data_00251D6C->slot33(-9.0f);
                func_001BAA60(menu->position.x, menu->position.y, menu->position.z);
                menu->models[i]->mode = 2;
                menu->models[i]->flags &= ~1;
                menu->models[i]->flags |= 1;
                menu->models[i]->slot5(0, 0);
                data_00251D6C->slot33(0.0f);
                break;
            case 23:
            case 27:
            case 30:
            case 34:
            case 37:
            case 41:
                func_001BA9C0();
                data_00251D6C->slot33(-9.0f);
                func_001BAA60(menu->position.x, menu->position.y, menu->position.z);
                menu->models[i]->slot5(0, 0);
                data_00251D6C->slot33(0.0f);
                break;
            default:
                func_001BA9C0();
                data_00251D6C->slot33(-9.0f);
                func_001BAA60(menu->position.x, menu->position.y, menu->position.z);
                if (menu->frames[i] == 0.0f) {
                    menu->models[i]->slot5(0, 0);
                } else {
                    menu->models[i]->slot5(menu->animations[menu->kinds[i]], menu->frames[i]);
                }
                data_00251D6C->slot33(0.0f);
                break;
            }
            func_001BAA50();
            menu->models[i]->effect->slot13(0);
        }
    }
    if (menu->selected >= 0x58 && menu->selected <= 0x5c) {
        func_001BA9C0();
        func_001BB670(menu->value_480);
        menu->models[menu->selected]->mode = 0;
        menu->models[menu->selected]->flags &= ~1;
        menu->models[menu->selected]->func_00047F40(0xff000000 | data_00227A70 << 16);
        menu->models[menu->selected]->slot5(0, 0);
        func_001BAA50();
    }
    if (value_44 == 3 && menu->step == 8) {
        func_00128680(value_88);
    }
    data_00251D6C->slot45();
}
