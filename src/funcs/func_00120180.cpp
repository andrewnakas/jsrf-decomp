/* sym: ?func_00011C80@Object_00120170@@UAEXH@Z = 0x00120180 */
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
    virtual void __stdcall slot20(const Vector3 *direction);
    virtual void __stdcall slot21();
    virtual void __stdcall slot22();
    virtual void __stdcall slot23();
    virtual void __stdcall slot24();
    virtual void __stdcall slot25();
    virtual void __stdcall slot26();
    virtual void __stdcall slot27();
    virtual void __stdcall slot28();
    virtual void __stdcall slot29();
    virtual void __stdcall slot30(const void *settings);
    virtual void __stdcall slot31(unsigned int value, float first, float second);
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
    void func_00046670(Vector3 *position);
    void func_00046740(Light_00046920 *light);
    void func_00046920(Light_00046920 *light);
    void func_00046940(int enable);
};

struct Game {
    void *func_000128C0(int id);
    void func_00012750();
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
    char unknown_34[0x60];
};

struct Object_00120420 {
    char unknown_000[0x1c0];
    int stage;
};

// The class whose table is at 0x1D90D0: overrides slot 3 of Node.
struct Object_00120170 : Node {
    virtual ~Object_00120170();
    virtual void func_00011C80(int argument);

    char unknown_094[0x58];
    Vector3 eye;
    Vector3 target;
};

extern Device_00251D6C *data_00251D6C;
extern unsigned char data_00225B18[];
extern Object_00046670 data_001F93C8;
extern Game *data_0022FCE0;
void __fastcall func_001BAF70(Vector3 *eye, Vector3 *target, int roll);

// Slot 3: sets the light (the default from func_00046920 with its colours and direction set) and the device
// for the stage of object 0x1de2 (stages 4 and 8 have their own), points the view through func_001BAF70 and
// calls func_00012750 of the game. The argument is not read.
void Object_00120170::func_00011C80(int)
{
    Light_00046920 light;
    Object_00120420 *scene = (Object_00120420 *)data_0022FCE0->func_000128C0(0x1de2);
    data_001F93C8.func_00046670(&target);
    data_001F93C8.func_00046920(&light);
    light.value_50 = 0;
    light.color_48 = 0xffffff;
    light.color_40 = 0xffffff;
    if (scene->stage == 4 || scene->stage == 8) {
        light.color_04 = 0xffffff;
        light.direction.x = 0;
        light.direction.y = 0;
        light.direction.z = 1.0f;
        light.color_08 = 0x644600;
        data_001F93C8.func_00046740(&light);
        data_001F93C8.func_00046940(0);
        data_00251D6C->slot30(data_00225B18);
        data_00251D6C->slot31(0x2d8, 1.0f, 4000.0f);
        func_001BAF70(&eye, &target, 0);
        data_0022FCE0->func_00012750();
    } else {
        light.color_04 = 0xffffff;
        light.direction.x = 1.0f;
        light.direction.y = -0.75f;
        light.direction.z = 0.3f;
        light.color_08 = 0x4d5e89;
        data_001F93C8.func_00046740(&light);
        data_001F93C8.func_00046940(0);
        data_00251D6C->slot30(data_00225B18);
        data_00251D6C->slot31(0x18e3, 1.0f, 20000.0f);
        func_001BAF70(&eye, &target, 0);
        data_0022FCE0->func_00012750();
    }
}
