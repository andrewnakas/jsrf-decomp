/* fuzzy: 96.7 */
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

struct Object_00046670 {
    void func_000466D0();
    void func_00046740(Light_00046920 *light);
    void func_00046920(Light_00046920 *light);
    void func_00046940(int enable);
    void func_00046A30();
};

struct Object_00043700 {
    int func_00043700();
};

// A camera along a path: eye, target, roll, then the projection (slot 31 of the device).
struct View_00050860 {
    Vector3 eye;
    Vector3 target;
    int roll;
    unsigned int value_1c;
    float near_20;
    float far_24;
    char unknown_28[0x18];
};
struct Path_00050860;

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
    virtual void __stdcall slot31(unsigned int value, float first, float second);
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
    virtual void __stdcall slot81();
    virtual void __stdcall slot82(int stage, int value);
};

// An animation.
struct Animation_0012A640 {
    short unknown_0;
    short frames;
};

// A model with a colour (func_00047F40) and an alpha (+0x58); its slot 5 poses it with an animation at a frame.
struct Model_00133370 {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5(Animation_0012A640 *animation, float frame);

    void *effect;
    char unknown_08[8];
    int mode;
    char unknown_14[0x10];
    unsigned int flags;
    char unknown_28[0x30];
    float alpha;

    void func_00047F40(int value);
};

// Object 0x1de2.
struct Object_00120420 {
    char unknown_0000[0x1d4];
    int state;
    char unknown_01d8[8];
    int value_1e0;
    char unknown_01e4[0x254];
    unsigned int value_438;
    char unknown_043c[0x28];
    float value_464;
    float value_468;
    float value_46c;
    char unknown_0470[0x1c];
    float value_48c;
    char unknown_0490[0x2210];
    Animation_0012A640 *animation;
    char unknown_26a4[0x5d4];
    Model_00133370 *models[0x89];
    char unknown_2e9c[0x352];
    unsigned char shown[0x89];
    char unknown_3277[0xed1];
    View_00050860 *view;
    Path_00050860 *path;
    float time;
    char unknown_4154[4];
    float alpha;

    void func_0012DE40(int mode);
    void func_00134490();
};

// The class whose table is at 0x1DA350 (destructor 0x127E60).
struct Object_00127E60 {
    char unknown_00[0x48];
    int cursor;

    void func_0012F4D0(int value, float x, float y);
    void func_0012F600();
};

extern Game *data_0022FCE0;
extern Object_00046670 data_001F93C8;
extern Object_00043700 data_001FC724;
extern Device_00251D6C *data_00251D6C;
extern int data_001FA1CC;
extern int data_001FA1D0;
extern int data_00251D44;
extern int data_00251D48;
extern float data_0025B11C;
extern int data_00228694[];
extern int *data_00227B48[];
extern int *data_00227BA8[];
extern char data_001DDB68[];
extern char data_001DDB80[];
extern char data_001DDBAC[];
extern char data_001DDBDC[];
extern char data_001DDC10[];
extern char data_001DDC3C[];
extern char data_001DDC6C[];
extern char data_001DDC9C[];
extern char data_001DDCC4[];
extern char data_001DDCE0[];
extern char data_001DDD14[];
extern char data_001DDD4C[];
extern char data_001DDD6C[];
extern char data_001DDD90[];
extern char data_001DDDB8[];
extern char data_001DDDDC[];
extern char data_001DDE08[];
extern char data_001DDE24[];
extern char data_001DDE50[];
extern char data_001DDE84[];
extern char data_001DDEB0[];
extern char data_001DDEDC[];
extern char data_001DDF0C[];
extern char data_001DDF20[];
extern char data_001DDF54[];
extern char data_001DDF60[];
extern char data_001DDF94[];
extern char data_001DDFC4[];
extern char data_001DDFE0[];
extern char data_001DE00C[];
extern char data_001DE028[];
extern char data_001DE05C[];
extern char data_001DE080[];
extern char data_001DE0B8[];
extern char data_001DE0F0[];

void func_0003D610(float x, float y, float scale, unsigned int color, float width, float height, int text);
void func_0005DC90(const View_00050860 *view, Path_00050860 *path, float time, View_00050860 *out);
void __fastcall func_001BA9C0();
void __fastcall func_001BAA50();
void __fastcall func_001BAF70(Vector3 *eye, Vector3 *target, int roll);
void func_001BB630(float distance);
void func_001BB650(float distance);
void func_001BB670(float angle);

void Object_00127E60::func_0012F600()
{
    View_00050860 view;
    Light_00046920 light;
    Object_00120420 *menu = (Object_00120420 *)data_0022FCE0->func_000128C0(0x1de2);
    if (menu->state == 4) {
        func_0005DC90(menu->view, menu->path, menu->time, &view);
        data_00251D6C->slot31(view.value_1c, view.near_20, view.far_24);
        func_001BAF70(&view.eye, &view.target, view.roll);
    }
    menu->shown[10] = 1;
    menu->shown[0] = 1;
    menu->shown[1] = 1;
    menu->shown[0x7c] = 1;
    menu->shown[0x7d] = 1;
    menu->shown[0x7e] = 1;
    menu->shown[0x7f] = 1;
    menu->shown[0x80] = 1;
    if (menu->state == 5) {
        menu->shown[20] = 1;
        menu->shown[19] = 1;
        menu->shown[17] = 1;
        menu->shown[15] = 1;
        menu->shown[23] = 1;
    }
    if (menu->shown[0x79] == 0) {
        menu->shown[0x7b] = 1;
        menu->value_464 = -24.0f;
        menu->value_468 = 5.4f;
        menu->value_46c = 100.0f;
    }
    Animation_0012A640 *animation = menu->animation;
    if (animation) {
        float frame = data_0025B11C;
        frame += 1.0f;
        int frames = animation->frames;
        data_0025B11C = frame;
        if (frame >= frames) {
            data_0025B11C = 0.0f;
        }
    }
    if (data_001FA1D0 != 1) {
        data_001FA1D0 = 1;
        data_00251D6C->slot73(1);
    }
    if (data_001FA1CC != 0) {
        data_001FA1CC = 0;
        data_00251D6C->slot71(0);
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
    int i;
    for (i = 0; i < 0x89; i++) {
        if (menu->shown[i]) {
            func_001BA9C0();
            switch (i) {
            case 0x7c:
            case 0x7d:
            case 0x7e:
            case 0x7f:
            case 0x80:
                if (cursor == 0 && i == 0x7c || cursor == 1 && i == 0x7d || cursor == 2 && i == 0x7e ||
                    cursor == 3 && i == 0x7f || cursor == 4 && i == 0x80) {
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
                    menu->models[i]->func_00047F40(0xffffff00);
                    menu->models[i]->mode = 0;
                    func_001BB670(menu->value_48c);
                    menu->models[i]->slot5(0, 0);
                    data_001F93C8.func_00046A30();
                } else {
                    menu->models[i]->flags &= ~1;
                    menu->models[i]->func_00047F40(-1);
                    menu->models[i]->mode = 0;
                    func_001BB670(menu->value_48c);
                    menu->models[i]->slot5(0, 0);
                }
                break;
            case 0:
            case 1:
                menu->models[i]->mode = 0;
                func_001BB670(menu->value_48c);
                menu->models[i]->slot5(0, 0);
                break;
            case 0x7a:
            case 0x7b:
                if (menu->state != 4) {
                    if (menu->alpha >= 1.0f) {
                        menu->models[i]->mode = 2;
                    } else {
                        menu->models[i]->mode = 0;
                    }
                    func_001BB630(menu->value_464);
                    func_001BB650(menu->value_468);
                    func_001BB670(menu->value_46c);
                    menu->models[i]->flags &= ~1;
                    menu->models[i]->flags |= 1;
                    menu->models[i]->alpha = menu->alpha;
                    menu->models[i]->slot5(menu->animation, data_0025B11C);
                }
                menu->models[i]->slot5(0, 0);
                break;
            case 0x79:
                if (menu->state != 4) {
                    menu->models[i]->mode = 0;
                    menu->models[i]->flags &= ~1;
                    func_001BB670(100.0f);
                }
                menu->models[i]->slot5(0, 0);
                break;
            default:
                if (menu->state != 4) {
                    if (menu->alpha >= 1.0f) {
                        menu->models[i]->mode = 2;
                    } else {
                        menu->models[i]->mode = 0;
                    }
                    menu->models[i]->flags &= ~1;
                    menu->models[i]->flags |= 1;
                    menu->models[i]->alpha = menu->alpha;
                    func_001BB670(100.0f);
                }
                menu->models[i]->slot5(0, 0);
                break;
            }
            func_001BAA50();
        }
    }
    if (menu->state != 4) {
        unsigned int color;
        if (menu->alpha >= 1.0f) {
            color = 0xffffffff;
        } else {
            color = (int)(menu->alpha * 255.0f) << 24 | 0xffffff;
        }
        if (menu->shown[0x79] == 1) {
            if (menu->value_1e0 == 0) {
                menu->func_0012DE40(8);
                int value = data_00228694[cursor] - (menu->value_438 >> 14);
                switch (data_001FC724.func_00043700()) {
        case 0:
                func_0003D610(65.0f, 140.0f, 1.0f, 0xff000000, 0.8f, 0.8f, (int)data_001DE0F0);
                func_0003D610(65.0f, 162.0f, 1.0f, 0xff000000, 0.8f, 0.8f, (int)data_001DE0B8);
                func_0003D610(65.0f, 184.0f, 1.0f, 0xff000000, 0.8f, 0.8f, (int)data_001DE080);
                func_0003D610(65.0f, 206.0f, 1.0f, 0xff000000, 0.8f, 0.8f, (int)data_001DE05C);
                func_0003D610(65.0f, 228.0f, 1.0f, 0xff000000, 0.8f, 0.8f, (int)data_001DE028);
                func_0003D610(65.0f, 250.0f, 1.0f, 0xff000000, 0.8f, 0.8f, (int)data_001DE00C);
                func_0012F4D0(value, 259.0f, 162.0f);
            break;
        case 1:
                func_0003D610(65.0f, 140.0f, 1.0f, 0xff000000, 0.8f, 0.8f, (int)data_001DDFE0);
                func_0003D610(65.0f, 162.0f, 1.0f, 0xff000000, 0.8f, 0.8f, (int)data_001DDFC4);
                func_0003D610(65.0f, 184.0f, 1.0f, 0xff000000, 0.8f, 0.8f, (int)data_001DDF94);
                func_0003D610(65.0f, 206.0f, 1.0f, 0xff000000, 0.8f, 0.8f, (int)data_001DDF60);
                func_0003D610(65.0f, 228.0f, 1.0f, 0xff000000, 0.8f, 0.8f, (int)data_001DDF54);
                func_0003D610(65.0f, 250.0f, 1.0f, 0xff000000, 0.8f, 0.8f, (int)data_001DDF20);
                func_0003D610(65.0f, 272.0f, 1.0f, 0xff000000, 0.8f, 0.8f, (int)data_001DDF0C);
                func_0012F4D0(value, 155.0f, 140.0f);
            break;
        case 2:
                func_0003D610(65.0f, 140.0f, 1.0f, 0xff000000, 0.8f, 0.8f, (int)data_001DDEDC);
                func_0003D610(65.0f, 162.0f, 1.0f, 0xff000000, 0.8f, 0.8f, (int)data_001DDEB0);
                func_0003D610(65.0f, 184.0f, 1.0f, 0xff000000, 0.8f, 0.8f, (int)data_001DDE84);
                func_0003D610(65.0f, 206.0f, 1.0f, 0xff000000, 0.8f, 0.8f, (int)data_001DDE50);
                func_0003D610(65.0f, 228.0f, 1.0f, 0xff000000, 0.8f, 0.8f, (int)data_001DDE24);
                func_0003D610(65.0f, 250.0f, 1.0f, 0xff000000, 0.8f, 0.8f, (int)data_001DDE08);
                func_0012F4D0(value, 153.0f, 140.0f);
            break;
        case 3:
                func_0003D610(65.0f, 140.0f, 1.0f, 0xff000000, 0.8f, 0.8f, (int)data_001DDDDC);
                func_0003D610(65.0f, 162.0f, 1.0f, 0xff000000, 0.8f, 0.8f, (int)data_001DDDB8);
                func_0003D610(65.0f, 184.0f, 1.0f, 0xff000000, 0.8f, 0.8f, (int)data_001DDD90);
                func_0003D610(65.0f, 206.0f, 1.0f, 0xff000000, 0.8f, 0.8f, (int)data_001DDD6C);
                func_0003D610(65.0f, 228.0f, 1.0f, 0xff000000, 0.8f, 0.8f, (int)data_001DDD4C);
                func_0003D610(65.0f, 250.0f, 1.0f, 0xff000000, 0.8f, 0.8f, (int)data_001DDD14);
                func_0012F4D0(value, 105.0f, 162.0f);
            break;
        case 4:
                func_0003D610(65.0f, 140.0f, 1.0f, 0xff000000, 0.8f, 0.8f, (int)data_001DDCE0);
                func_0003D610(65.0f, 162.0f, 1.0f, 0xff000000, 0.8f, 0.8f, (int)data_001DDCC4);
                func_0003D610(65.0f, 184.0f, 1.0f, 0xff000000, 0.8f, 0.8f, (int)data_001DDC9C);
                func_0003D610(65.0f, 206.0f, 1.0f, 0xff000000, 0.8f, 0.8f, (int)data_001DDC6C);
                func_0012F4D0(value, 159.0f, 140.0f);
            break;
        case 5:
                func_0003D610(65.0f, 140.0f, 1.0f, 0xff000000, 0.8f, 0.8f, (int)data_001DDC3C);
                func_0003D610(65.0f, 162.0f, 1.0f, 0xff000000, 0.8f, 0.8f, (int)data_001DDC10);
                func_0003D610(65.0f, 184.0f, 1.0f, 0xff000000, 0.8f, 0.8f, (int)data_001DDBDC);
                func_0003D610(65.0f, 206.0f, 1.0f, 0xff000000, 0.8f, 0.8f, (int)data_001DDBAC);
                func_0003D610(65.0f, 228.0f, 1.0f, 0xff000000, 0.8f, 0.8f, (int)data_001DDB80);
                func_0003D610(65.0f, 250.0f, 1.0f, 0xff000000, 0.8f, 0.8f, (int)data_001DDB68);
                func_0012F4D0(value, 205.0f, 140.0f);
            break;
                }
            }
        } else if (menu->value_1e0 == 0) {
            func_0003D610(48.0f, 378.0f, 1.0f, color, 0.8f, 0.8f, *data_00227B48[data_001FC724.func_00043700()]);
            func_0003D610(90.0f, 173.0f, 1.0f, color, 0.8f, 0.8f, *data_00227BA8[data_001FC724.func_00043700()]);
        }
    }
    if (menu->value_1e0) {
        menu->func_00134490();
    }
}
