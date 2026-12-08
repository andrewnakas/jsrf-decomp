/* sym: ?func_00011C80@Object_0007E2F0@@UAEXH@Z = 0x0007E550 */
struct Node {
    virtual ~Node();
    virtual void func_00011C90();
    virtual void func_00011C90_1();
    virtual void func_00011C80(int argument);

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

struct Object_00012170 : Node {
    char unknown_44[0x50];
    int unknown_94;
};

struct Texture_0007E550;

// A Direct3D resource: slot 6 binds a texture, slot 8 sets two values, slot 10 draws.
struct Resource_0007E2F0 {
    virtual void __stdcall slot0();
    virtual void __stdcall slot1();
    virtual void __stdcall slot2();
    virtual void __stdcall slot3();
    virtual void __stdcall slot4();
    virtual void __stdcall slot5();
    virtual void __stdcall slot6(Texture_0007E550 *texture, int first, int second);
    virtual void __stdcall slot7();
    virtual void __stdcall slot8(float first, float second);
    virtual void __stdcall slot9();
    virtual void __stdcall slot10(int value);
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
    virtual void __stdcall slot24(int value);
    virtual void __stdcall slot25(int value);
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
    virtual void __stdcall slot71(int value);
    virtual void __stdcall slot72();
    virtual void __stdcall slot73();
    virtual void __stdcall slot74();
    virtual void __stdcall slot75();
    virtual void __stdcall slot76();
    virtual void __stdcall slot77();
    virtual void __stdcall slot78();
    virtual void __stdcall slot79();
    virtual void __stdcall slot80();
    virtual void __stdcall slot81(int stage, int texture);
};

extern Device_00251D6C *data_00251D6C;
extern int data_0020D498[];
extern int data_001FA1CC;
extern int data_00251D54;
extern Texture_0007E550 data_0020D4B0;
extern Texture_0007E550 data_0020D510;
extern Texture_0007E550 data_0020D570;
extern Texture_0007E550 data_0020D6F0;
extern Texture_0007E550 *data_0020D810[];
extern Texture_0007E550 *data_0020D81C[];

struct Object_0006E130 {
    int func_0006E130(int handle);
};

extern Object_0006E130 data_00252790;

// The node class whose table is at 0x1CCFB8 (constructor 0x7E6A0, destructor 0x7E2F0).
struct Object_0007E2F0 : Object_00012170 {
    virtual void func_00011C80(int argument);

    unsigned int unknown_98;
    int unknown_9c;
    int unknown_a0;
    int unknown_a4;
    int handle_a8;
    int handle_ac;
    int unknown_b0;
    int unknown_b4;
    Resource_0007E2F0 *resource;
};

// Slot 3: picks the texture for page +0x98 / 3 (by the values at 0xb0 and 0xb4; page 4 also uses the second handle),
// sets the device's state for that page and binds the texture to the resource, selects the handle's texture on the
// device when it changed and draws the resource.
void Object_0007E2F0::func_00011C80(int argument)
{
    int handle = handle_a8;
    Texture_0007E550 *texture;
    switch (unknown_98 / 3) {
    case 0:
        if (!unknown_b0) {
            texture = &data_0020D4B0;
        } else {
            texture = &data_0020D510;
        }
        break;
    case 1:
        texture = &data_0020D570;
        break;
    case 2:
        texture = data_0020D810[unknown_b4];
        break;
    case 3:
        texture = &data_0020D6F0;
        break;
    case 4:
        texture = data_0020D81C[unknown_b0];
        handle = handle_ac;
        break;
    }
    data_00251D6C->slot24(data_0020D498[unknown_98 / 3]);
    data_00251D6C->slot25(0xf0);
    resource->slot8(2.0f, 1.0f);
    resource->slot6(texture, 1, 0);
    if (data_001FA1CC) {
        data_001FA1CC = 0;
        data_00251D6C->slot71(0);
    }
    if (data_00251D54 != data_00252790.func_0006E130(handle)) {
        data_00251D54 = data_00252790.func_0006E130(handle);
        data_00251D6C->slot81(0, data_00252790.func_0006E130(handle));
    }
    resource->slot10(1);
}
