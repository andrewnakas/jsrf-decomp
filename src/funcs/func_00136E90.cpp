struct Object_0006E130 {
    int func_0006E130(int id);
};

extern Object_0006E130 data_00252790;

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
    virtual void __stdcall slot79();
    virtual void __stdcall slot80();
    virtual void __stdcall slot81(int first, int second);
    virtual void __stdcall slot82();
    virtual void __stdcall slot83();
    virtual void __stdcall slot84();
    virtual void __stdcall slot85(int first, int second);
};

extern Device_00251D6C *data_00251D6C;
extern int data_00251D54;

#define SET_STAGE(cache, stage, value) \
    if (cache != (value)) { \
        cache = (value); \
        data_00251D6C->slot81(stage, (value)); \
    }

// A screen vertex (0x18 bytes).
struct Vertex_00136E90 {
    float x;
    float y;
    int color;
    float z;
    float u;
    float v;
};

// A sprite batch (an interface in data_0025E360).
struct Interface_00136690 {
    virtual long __stdcall slot0();
    virtual long __stdcall slot1();
    virtual long __stdcall slot2();
    virtual long __stdcall slot3();
    virtual long __stdcall slot4();
    virtual long __stdcall slot5(Vertex_00136E90 *vertices, int flags);
    virtual long __stdcall slot6();
    virtual long __stdcall slot7();
    virtual long __stdcall slot8(float depth, float bias);
    virtual long __stdcall slot9();
    virtual long __stdcall slot10(int value);
};

struct Point_00136E90 {
    float x;
    float y;
};

struct Size_00136E90 {
    float width;
    float height;
    float u;
    float v;
};

// The icons of one player: a texture (or -1 for the digits) and a count for each of six slots.
struct Icons_00136E90 {
    int textures[6];
    int counts[6];
};

struct Object_00134880 {
    char unknown_0000[0x62c];
    Icons_00136E90 icons[4];

    void func_00136E90(int player);
};

void *func_00025700(unsigned int kind, int a, int b, int c);
int func_001354A0();

extern Interface_00136690 *data_0025E360[4][5];
extern int data_0025EB98[4][5];
extern Vertex_00136E90 data_0025E410[4][5][4];
extern Point_00136E90 data_0022CA30[5];
extern Size_00136E90 data_0022CA58[5];
extern Point_00136E90 data_0022CAA8[5];
extern Point_00136E90 data_0022CAD0[5];

// Draws the icons of player `player` (all five, or only the first when func_001354A0 gives a value), 102 pixels
// apart per player: a slot without a texture shows its count as a cell of the digit sheet (func_00025700 (0x12,
// 1, 1, 4)), the others their texture data_0025EB98 with render state 0 off.
void Object_00134880::func_00136E90(int player)
{
    int count = func_001354A0() != -1 ? 1 : 5;
    for (int i = 0; i < count; i++) {
        float x;
        float y;
        if (icons[player].textures[i] < 0) {
            if (data_0025E360[player][i]->slot3() >= 0) {
                x = data_0022CA30[i].x;
                y = data_0022CA30[i].y;
                y += player * 0x66;
                float digit = icons[player].counts[i];
                float u = digit * data_0022CAD0[i].x;
                u += data_0022CAA8[i].x;
                float v = digit * data_0022CAD0[i].y;
                v += data_0022CAA8[i].y;
                int texture = data_00252790.func_0006E130((int)func_00025700(0x12, 1, 1, 4));
                SET_STAGE(data_00251D54, 0, texture);
                data_0025E410[player][i][0].x = x;
                data_0025E410[player][i][0].y = y;
                data_0025E410[player][i][0].color = -1;
                data_0025E410[player][i][0].z = 0.0f;
                data_0025E410[player][i][0].u = u;
                data_0025E410[player][i][0].v = v;
                data_0025E410[player][i][1].x = x + data_0022CA58[i].width;
                data_0025E410[player][i][1].y = y;
                data_0025E410[player][i][1].color = -1;
                data_0025E410[player][i][1].z = 0.0f;
                data_0025E410[player][i][1].u = u + data_0022CA58[i].u;
                data_0025E410[player][i][1].v = v;
                data_0025E410[player][i][2].x = x;
                data_0025E410[player][i][2].y = y + data_0022CA58[i].height;
                data_0025E410[player][i][2].color = -1;
                data_0025E410[player][i][2].z = 0.0f;
                data_0025E410[player][i][2].u = u;
                data_0025E410[player][i][2].v = v + data_0022CA58[i].v;
                data_0025E410[player][i][3].x = x + data_0022CA58[i].width;
                data_0025E410[player][i][3].y = y + data_0022CA58[i].height;
                data_0025E410[player][i][3].color = -1;
                data_0025E410[player][i][3].z = 0.0f;
                data_0025E410[player][i][3].u = u + data_0022CA58[i].u;
                data_0025E410[player][i][3].v = v + data_0022CA58[i].v;
                data_0025E360[player][i]->slot8(10.0f, -0.1f);
                data_0025E360[player][i]->slot5(data_0025E410[player][i], 0);
            }
            data_0025E360[player][i]->slot4();
            data_0025E360[player][i]->slot10(-1);
        } else {
            data_00251D6C->slot85(0, 0);
            if (data_0025E360[player][i]->slot3() >= 0) {
                x = data_0022CA30[i].x;
                y = data_0022CA30[i].y;
                y += player * 0x66;
                SET_STAGE(data_00251D54, 0, data_00252790.func_0006E130(data_0025EB98[player][i]));
                data_0025E410[player][i][0].x = x;
                data_0025E410[player][i][0].y = y;
                data_0025E410[player][i][0].color = -1;
                data_0025E410[player][i][0].z = 0.0f;
                data_0025E410[player][i][0].u = 0.0f;
                data_0025E410[player][i][0].v = 0.0f;
                data_0025E410[player][i][1].x = x + data_0022CA58[i].width;
                data_0025E410[player][i][1].y = y;
                data_0025E410[player][i][1].color = -1;
                data_0025E410[player][i][1].z = 0.0f;
                data_0025E410[player][i][1].u = data_0022CA58[i].width;
                data_0025E410[player][i][1].v = 0.0f;
                data_0025E410[player][i][2].x = x;
                data_0025E410[player][i][2].y = y + data_0022CA58[i].height;
                data_0025E410[player][i][2].color = -1;
                data_0025E410[player][i][2].z = 0.0f;
                data_0025E410[player][i][2].u = 0.0f;
                data_0025E410[player][i][2].v = data_0022CA58[i].height;
                data_0025E410[player][i][3].x = x + data_0022CA58[i].width;
                data_0025E410[player][i][3].y = y + data_0022CA58[i].height;
                data_0025E410[player][i][3].color = -1;
                data_0025E410[player][i][3].z = 0.0f;
                data_0025E410[player][i][3].u = data_0022CA58[i].width;
                data_0025E410[player][i][3].v = data_0022CA58[i].height;
                data_0025E360[player][i]->slot8(10.0f, -0.1f);
                data_0025E360[player][i]->slot5(data_0025E410[player][i], 0);
            }
            data_0025E360[player][i]->slot4();
            data_0025E360[player][i]->slot10(-1);
            SET_STAGE(data_00251D54, 0, -1);
            data_00251D6C->slot85(0, 1);
        }
    }
}
