struct Vector3 {
    float x;
    float y;
    float z;
};

struct Vector4 {
    Vector3 v;
    float w;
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
    virtual void __stdcall slot79(int value);
    virtual void __stdcall slot80(int first, int second, int third);
};

extern Device_00251D6C *data_00251D6C;

struct Light_00046920 {
    int unknown_00;
    unsigned int color_04;
    unsigned int color_08;
    float height;
    Vector4 direction;
    Vector4 worldDirection;
    Vector3 shadowDir;
    int unknown_3c;
    unsigned int color_40;
    int unknown_44;
    unsigned int color_48;
    int unknown_4c;
    int value_50;
    int value_54;
    int value_58;
    int value_5c;
    int value_60;
    int value_64;
    int value_68;
    int value_6c;
};

extern Light_00046920 data_0020C650;

struct VecRamp_0006BBA0 {
    Vector3 origin;
    float start;
    float end;
    Vector3 from;
    Vector3 to;
    int unknown_2c;
};

struct ColorRamp_0006BBA0 {
    Vector3 origin;
    float start;
    float end;
    float from[4];
    float to[4];
    char unknown_34[0xc];
};

struct LightRamp_0006BBA0 {
    Vector3 origin;
    float start;
    float end;
    Vector3 dirFrom;
    Vector3 dirTo;
    float heightFrom;
    float heightTo;
    float col1From[3];
    float unknown_40;
    float col1To[3];
    float unknown_50;
    float col2From[3];
    float unknown_60;
    float col2To[3];
    char unknown_70[0x10];
};

struct Zone_0006A970 {
    char unknown_00[0xa0];
    Vector3 shadowDir;
    unsigned int color_ac;
    int value_b0;
    unsigned int color_b4;
    int value_b8;
    Vector3 direction;
    unsigned int color_c8;
    unsigned int color_cc;
    float height;
    int value_d4;
    int value_d8;
    int value_dc;
    int value_e0;
    int value_e4;
    int value_e8;
    int value_ec;
    VecRamp_0006BBA0 *vecRamps;
    unsigned int vecRampCount;
    ColorRamp_0006BBA0 *colorRamps0;
    unsigned int colorRamp0Count;
    ColorRamp_0006BBA0 *colorRamps1;
    unsigned int colorRamp1Count;
    LightRamp_0006BBA0 *lightRamps;
    unsigned int lightRampCount;
    int value_110;
    char unknown_114[0x40];
};

struct Map_0006A970 {
    char unknown_00[4];
    Zone_0006A970 *zones;
    int count;
};

float __fastcall func_0014C530(const Vector3 *a, const Vector3 *b);
void __fastcall func_0014C410(Vector3 *out, const Vector3 *in);
void __fastcall func_001BAC00(Vector3 *out, const Vector3 *in);

struct Object_0006A960 {
    char unknown_00[4];
    Map_0006A970 *map;

    int func_0006AAA0(Vector3 *position, int hint);
    unsigned int func_0006AD20(float *colour);
    unsigned int func_0006AE30(float *colour);
    void func_0006BBA0(Vector3 *position, Light_00046920 *light);
};

// Evaluates the lighting and fog parameters for a world position from its map zone and ramps, copying the default
// light at data_0020C650 when outside every zone, and pushes the fog state to device slots 79 and 80.
// Retail was built with link-time code generation and this function saw its callees func_0006AD20 and
// func_0006AE30: with plain declarations `this` lands in edi instead of esi. Their bodies ride along below, copied
// unchanged from their own matched units (src/funcs/func_0006AD20.cpp, src/funcs/func_0006AE30.cpp).

float func_0014C850(float a, float b);
float func_0014C870(float a, float b);
unsigned int func_0014C690(float value);

void Object_0006A960::func_0006BBA0(Vector3 *position, Light_00046920 *light)
{
    int zone = func_0006AAA0(position, -1);
    if (zone < 0) {
        *light = data_0020C650;
        return;
    }

    float color[4];
    float color1[3];

    light->unknown_44 = map->zones[zone].value_b0;
    light->unknown_4c = map->zones[zone].value_b8;

    color[0] = ((map->zones[zone].color_ac >> 24) & 0xff) / 255.0f;
    color[1] = ((map->zones[zone].color_ac >> 16) & 0xff) / 255.0f;
    color[2] = ((map->zones[zone].color_ac >> 8) & 0xff) / 255.0f;
    color[3] = (map->zones[zone].color_ac & 0xff) / 255.0f;

    unsigned int i;
    for (i = 0; i < map->zones[zone].colorRamp0Count; i++) {
        ColorRamp_0006BBA0 *ramp = &map->zones[zone].colorRamps0[i];
        float d = func_0014C530(position, &ramp->origin);
        if (d < ramp->start) {
            color[0] = ramp->from[0];
            color[1] = ramp->from[1];
            color[2] = ramp->from[2];
            color[3] = ramp->from[3];
            break;
        }
        if (d < ramp->end) {
            float t = (d - ramp->start) / (ramp->end - ramp->start);
            color[0] = (ramp->to[0] - ramp->from[0]) * t + ramp->from[0];
            color[1] = (ramp->to[1] - ramp->from[1]) * t + ramp->from[1];
            color[2] = (ramp->to[2] - ramp->from[2]) * t + ramp->from[2];
            color[3] = (ramp->to[3] - ramp->from[3]) * t + ramp->from[3];
            break;
        }
    }
    light->color_40 = func_0006AD20(color);

    color[0] = ((map->zones[zone].color_b4 >> 24) & 0xff) / 255.0f;
    color[1] = ((map->zones[zone].color_b4 >> 16) & 0xff) / 255.0f;
    color[2] = ((map->zones[zone].color_b4 >> 8) & 0xff) / 255.0f;
    color[3] = (map->zones[zone].color_b4 & 0xff) / 255.0f;

    for (i = 0; i < map->zones[zone].colorRamp1Count; i++) {
        ColorRamp_0006BBA0 *ramp = &map->zones[zone].colorRamps1[i];
        float d = func_0014C530(position, &ramp->origin);
        if (d < ramp->start) {
            color[0] = ramp->from[0];
            color[1] = ramp->from[1];
            color[2] = ramp->from[2];
            color[3] = ramp->from[3];
            break;
        }
        if (d < ramp->end) {
            float t = (d - ramp->start) / (ramp->end - ramp->start);
            color[0] = (ramp->to[0] - ramp->from[0]) * t + ramp->from[0];
            color[1] = (ramp->to[1] - ramp->from[1]) * t + ramp->from[1];
            color[2] = (ramp->to[2] - ramp->from[2]) * t + ramp->from[2];
            color[3] = (ramp->to[3] - ramp->from[3]) * t + ramp->from[3];
            break;
        }
    }
    light->color_48 = func_0006AD20(color);

    light->shadowDir.x = map->zones[zone].shadowDir.x;
    light->shadowDir.y = map->zones[zone].shadowDir.y;
    light->shadowDir.z = map->zones[zone].shadowDir.z;

    for (i = 0; i < map->zones[zone].vecRampCount; i++) {
        VecRamp_0006BBA0 *ramp = &map->zones[zone].vecRamps[i];
        float d = func_0014C530(position, &ramp->origin);
        if (d < ramp->start) {
            light->shadowDir.x = ramp->from.x;
            light->shadowDir.y = ramp->from.y;
            light->shadowDir.z = ramp->from.z;
            break;
        }
        if (d < ramp->end) {
            float t = (d - ramp->start) / (ramp->end - ramp->start);
            light->shadowDir.x = (ramp->to.x - ramp->from.x) * t + ramp->from.x;
            light->shadowDir.y = (ramp->to.y - ramp->from.y) * t + ramp->from.y;
            light->shadowDir.z = (ramp->to.z - ramp->from.z) * t + ramp->from.z;
            break;
        }
    }
    func_001BAC00(&light->shadowDir, &light->shadowDir);

    light->direction.v.x = map->zones[zone].direction.x;
    light->direction.v.y = map->zones[zone].direction.y;
    light->direction.v.z = map->zones[zone].direction.z;
    light->height = map->zones[zone].height;

    color1[0] = ((map->zones[zone].color_c8 >> 16) & 0xff) / 255.0f;
    color1[1] = ((map->zones[zone].color_c8 >> 8) & 0xff) / 255.0f;
    color1[2] = (map->zones[zone].color_c8 & 0xff) / 255.0f;

    color[0] = ((map->zones[zone].color_cc >> 16) & 0xff) / 255.0f;
    color[1] = ((map->zones[zone].color_cc >> 8) & 0xff) / 255.0f;
    color[2] = (map->zones[zone].color_cc & 0xff) / 255.0f;

    for (i = 0; i < map->zones[zone].lightRampCount; i++) {
        LightRamp_0006BBA0 *ramp = &map->zones[zone].lightRamps[i];
        float d = func_0014C530(position, &ramp->origin);
        if (d < ramp->start) {
            light->direction.v.x = ramp->dirFrom.x;
            light->direction.v.y = ramp->dirFrom.y;
            light->direction.v.z = ramp->dirFrom.z;
            light->height = ramp->heightFrom;
            color1[0] = ramp->col1From[0];
            color1[1] = ramp->col1From[1];
            color1[2] = ramp->col1From[2];
            color[0] = ramp->col2From[0];
            color[1] = ramp->col2From[1];
            color[2] = ramp->col2From[2];
            break;
        }
        if (d < ramp->end) {
            float t = (d - ramp->start) / (ramp->end - ramp->start);
            light->direction.v.x = (ramp->dirTo.x - ramp->dirFrom.x) * t + ramp->dirFrom.x;
            light->direction.v.y = (ramp->dirTo.y - ramp->dirFrom.y) * t + ramp->dirFrom.y;
            light->direction.v.z = (ramp->dirTo.z - ramp->dirFrom.z) * t + ramp->dirFrom.z;
            func_0014C410(&light->direction.v, &light->direction.v);
            light->height = (ramp->heightTo - ramp->heightFrom) * t + ramp->heightFrom;
            color1[0] = (ramp->col1To[0] - ramp->col1From[0]) * t + ramp->col1From[0];
            color1[1] = (ramp->col1To[1] - ramp->col1From[1]) * t + ramp->col1From[1];
            color1[2] = (ramp->col1To[2] - ramp->col1From[2]) * t + ramp->col1From[2];
            color[0] = (ramp->col2To[0] - ramp->col2From[0]) * t + ramp->col2From[0];
            color[1] = (ramp->col2To[1] - ramp->col2From[1]) * t + ramp->col2From[1];
            color[2] = (ramp->col2To[2] - ramp->col2From[2]) * t + ramp->col2From[2];
            break;
        }
    }

    light->worldDirection = light->direction;
    func_001BAC00(&light->direction.v, &light->direction.v);
    light->color_04 = func_0006AE30(color1);
    light->color_08 = func_0006AE30(color);

    light->value_50 = map->zones[zone].value_d4;
    light->value_54 = map->zones[zone].value_d8;
    light->value_58 = map->zones[zone].value_dc;
    light->value_5c = map->zones[zone].value_e0;
    light->value_60 = map->zones[zone].value_e4;
    data_00251D6C->slot79(light->value_54);
    data_00251D6C->slot80(light->value_58, light->value_5c, light->value_60);
    light->value_64 = map->zones[zone].value_e8;
    light->value_68 = map->zones[zone].value_ec;
    light->value_6c = map->zones[zone].value_110;
}

// Rides along: the body of src/funcs/func_0006AD20.cpp. Packs four colour channels, each held between 0 and 1
// (func_0014C870, func_0014C850), into a 32-bit colour with the first in the top byte. Does not use this.
unsigned int Object_0006A960::func_0006AD20(float *colour)
{
    float first = colour[0];
    first = func_0014C870(first, 1.0f);
    first = func_0014C850(first, 0.0f);
    float second = colour[1];
    second = func_0014C870(second, 1.0f);
    second = func_0014C850(second, 0.0f);
    float third = colour[2];
    third = func_0014C870(third, 1.0f);
    third = func_0014C850(third, 0.0f);
    float fourth = colour[3];
    fourth = func_0014C870(fourth, 1.0f);
    fourth = func_0014C850(fourth, 0.0f);
    return ((func_0014C690(first * 255.0f) << 8 | func_0014C690(second * 255.0f)) << 8 |
            func_0014C690(third * 255.0f)) << 8 |
           func_0014C690(fourth * 255.0f);
}

// Rides along: the body of src/funcs/func_0006AE30.cpp. Packs three colour channels, each held between 0 and 1
// (func_0014C870, func_0014C850), into the low 24 bits of a colour with the first in the top one. Does not use this.
unsigned int Object_0006A960::func_0006AE30(float *colour)
{
    float first = colour[0];
    first = func_0014C870(first, 1.0f);
    first = func_0014C850(first, 0.0f);
    float second = colour[1];
    second = func_0014C870(second, 1.0f);
    second = func_0014C850(second, 0.0f);
    float third = colour[2];
    third = func_0014C870(third, 1.0f);
    third = func_0014C850(third, 0.0f);
    return (func_0014C690(first * 255.0f) << 8 | func_0014C690(second * 255.0f)) << 8 | func_0014C690(third * 255.0f);
}
