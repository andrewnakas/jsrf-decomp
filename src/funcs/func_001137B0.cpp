/* sym: ?func_00011C80_2@Object_00113700@@UAEXH@Z = 0x001137B0 */
struct Vector3 {
    float x;
    float y;
    float z;
};

void __fastcall func_001BA9C0();
void func_001BAA00();
void __fastcall func_001BAA50();
void __fastcall func_001BAAA0(float *vector);
void __fastcall func_001BAC50(int *angles, int order);
void __fastcall func_001BAF70(Vector3 *eye, Vector3 *target, int roll);
void __fastcall func_001BAB20(Vector3 *out, const Vector3 *in);
void func_001BB630(float distance);
void func_001BB650(float distance);
unsigned int func_0014C690(float value);

// The screen rectangle device slot 30 takes.
struct Rect_001137B0 {
    int x;
    int y;
    int width;
    int height;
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
    virtual void __stdcall slot30(Rect_001137B0 *rect);
    virtual void __stdcall slot31(int angle, float aspect, float range);
    virtual void __stdcall slot32();
    virtual void __stdcall slot33(float value);
    virtual void __stdcall slot34();
    virtual void __stdcall slot35();
    virtual void __stdcall slot36(float *screen, Vector3 *point);
};

extern Device_00251D6C *data_00251D6C;

struct Light_00046920 {
    int unknown_00;
    unsigned int color_04;
    unsigned int color_08;
    int unknown_0c;
    Vector3 direction;
    char unknown_1c[0x34];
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

struct Game {
    void func_00012750();
    void *func_000128C0(int id);
};

extern Game *data_0022FCE0;

struct Frame_001137B0 {
    char unknown_00[0x14];
    Vector3 position;
};

// A model: its frame at 0x8.
struct Model_001137B0 {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5(int first, int second);

    char unknown_04[4];
    Frame_001137B0 *frame;
};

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

// The class whose slot 7 is 0x113710.
struct Object_00113700 : Node {
    virtual ~Object_00113700();
    virtual void func_00011C90_4();
    virtual void func_00011C80_2(int argument);

    char unknown_044[0x54];
    Model_001137B0 *models[23];
    Model_001137B0 *markers[23];
    float phase;
    float speed;
    char unknown_158[0x80];
    Vector3 position;
    int angles[3];
    Vector3 eye;
    Vector3 offset;
};

// Slot 9: func_0014C690 of 255 x the phase (at most 1); full-screen rectangle (slot 30) and projection (slot 31:
// 0x3555, 1, 4000) on the device and func_00012750; if object 0x1167 exists, on passes 0, 8 and 19 draws at the
// point at 0x1d8 turned by the angles at 0x1e4 and seen from the point at 0x1f0 under a white light from +z: each
// of the 23 models from 0x98 and, for each marker from 0xf4, the marker on screen at its model's frame point
// (offset by 0x1fc). Pass 7 sets the depth to 5.
void Object_00113700::func_00011C80_2(int argument)
{
    Vector3 up;
    up.x = 0.0f;
    up.y = 0.0f;
    up.z = 0.0f;
    float level = phase;
    if (level > 1.0f) {
        level = 1.0f;
    }
    func_0014C690(level * 255.0f);
    Rect_001137B0 rect;
    rect.x = 0;
    rect.y = 0;
    rect.width = 640;
    rect.height = 480;
    data_00251D6C->slot33(0.0f);
    data_00251D6C->slot30(&rect);
    data_00251D6C->slot31(0x3555, 1.0f, 4000.0f);
    data_0022FCE0->func_00012750();
    if (data_0022FCE0->func_000128C0(0x1167) == 0) {
        return;
    }
    switch (argument) {
    case 0:
    case 8:
    case 19: {
        func_001BAA00();
        func_001BAAA0(&position.x);
        func_001BAC50(angles, 0);
        func_001BAF70(&eye, &up, 0);
        Light_00046920 light = *data_001F963C;
        light.direction.x = 0.0f;
        light.direction.y = 0.0f;
        light.direction.z = 1.0f;
        light.value_50 = 0;
        light.color_04 = 0xffffff;
        light.color_08 = 0xffffff;
        data_001F93C8.func_000466D0();
        data_001F93C8.func_00046740(&light);
        data_001F93C8.func_00046940(0);
        for (int i = 0; i < 23; i++) {
            if (models[i]) {
                models[i]->slot5(0, 0);
            }
            if (markers[i]) {
                Vector3 world;
                float screen[2];
                func_001BA9C0();
                func_001BAB20(&world, &models[i]->frame->position);
                data_00251D6C->slot36(screen, &world);
                func_001BAA50();
                func_001BAA00();
                func_001BAAA0(&offset.x);
                func_001BB630(screen[0] * 0.1f);
                func_001BB650(screen[1] * -0.1f);
                markers[i]->slot5(0, 0);
                func_001BAA50();
            }
        }
        data_001F93C8.func_00046A30();
        func_001BAA50();
        data_00251D6C->slot33(0.0f);
        break;
    }
    case 7:
        depth = 5.0f;
        break;
    }
}
