struct Vector3 {
    float x;
    float y;
    float z;
};

struct Node {
    Node *func_00011BD0();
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
    virtual void __stdcall slot28(int first, int second);
    virtual void __stdcall slot29();
    virtual void __stdcall slot30();
    virtual void __stdcall slot31();
    virtual void __stdcall slot32();
    virtual void __stdcall slot33();
    virtual void __stdcall slot34();
    virtual void __stdcall slot35();
    virtual void __stdcall slot36();
    virtual void __stdcall slot37(Vector3 *out, Vector3 *in, float depth);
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
    virtual void __stdcall slot74(int first, int second);
    virtual void __stdcall slot75();
    virtual void __stdcall slot76();
    virtual void __stdcall slot77();
    virtual void __stdcall slot78();
    virtual void __stdcall slot79();
    virtual void __stdcall slot80();
    virtual void __stdcall slot81(int first, int second);
};

extern Device_00251D6C *data_00251D6C;

struct Object_0006E130 {
    int func_0006E130(int id);
};

extern Object_0006E130 data_00252790;
extern int data_00251D54;

void func_001BA8A0();

struct Buffer_00045220 {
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
    virtual void __stdcall slot10(int value);
};

// The camera this node hangs under: its eye at +0x20c.
struct Owner_00045220 : Node {
    char unknown_044[0x1c8];
    Vector3 eye;
};

#define SET_STAGE(cache, stage, value) \
    if (cache != (value)) { \
        cache = (value); \
        data_00251D6C->slot81(stage, (value)); \
    }

// The node class whose table is at 0x1CA788 (constructor 0x44940, destructor 0x44AE0).
struct Object_00044AE0 : Node {
    virtual ~Object_00044AE0();

    int unknown_44;
    int shown;
    int mode;
    char unknown_050[0x1c];
    float size;
    char unknown_070[0xc];
    Buffer_00045220 *buffer;
    char unknown_080[4];
    Vector3 position;
    char unknown_090[0x18];
    Vector3 view;
    char unknown_0b4[0x20];
    unsigned char parts;
    char unknown_0d5[0xf];
    int firstTexture;
    int secondTexture;

    void func_00044F00(unsigned int *first, unsigned int *second);
    void func_00045040(int index, Vector3 *position, int colour, float size, int b);
    void func_00045220();
};

// Kind 0 of the draw (slot 3): in mode 0, the first part (texture +0xe4, flag 1, shown as 1, 3 or 4) and the second
// (texture +0xe8, flag 2, shown as 2, 3 or 4) at the screen place of +0xa8 projected to depth 10, size 9, in the two
// colours of func_00044F00; otherwise one white sprite of size +0x6c at +0x84 moved by the owner's eye.
void Object_00044AE0::func_00045220()
{
    if (!mode) {
        func_001BA8A0();
        unsigned int first;
        unsigned int second;
        func_00044F00(&first, &second);
        Vector3 place;
        data_00251D6C->slot37(&place, &view, 10.0f);
        if (parts & 1) {
            if (shown == 4 || shown == 3 || shown == 1) {
                func_00045040(0, &place, first, 9.0f, 0);
                SET_STAGE(data_00251D54, 0, data_00252790.func_0006E130(firstTexture));
                buffer->slot10(1);
            }
        }
        if (parts & 2) {
            if (shown == 4 || shown == 3 || shown == 2) {
                func_00045040(0, &place, second, 9.0f, 0);
                SET_STAGE(data_00251D54, 0, data_00252790.func_0006E130(secondTexture));
                buffer->slot10(1);
            }
        }
    } else {
        Owner_00045220 *owner = (Owner_00045220 *)func_00011BD0();
        Vector3 place = position;
        place.x += owner->eye.x;
        place.y += owner->eye.y;
        place.z += owner->eye.z;
        func_00045040(0, &place, -1, size, 0);
        SET_STAGE(data_00251D54, 0, data_00252790.func_0006E130(firstTexture));
        buffer->slot10(1);
    }
}
