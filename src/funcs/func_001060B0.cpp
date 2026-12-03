/* sym: ?func_00011C80@Object_001052D0@@UAEXH@Z = 0x001060B0 */
struct Vector3 {
    float x;
    float y;
    float z;
};

struct Game {
    int func_000127E0(int index);
    void *func_000128C0(int id);
};

extern Game *data_0022FCE0;

struct Device_00251D6C {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual void slot16();
    virtual void slot17();
    virtual void slot18();
    virtual void slot19();
    virtual void slot20();
    virtual void slot21();
    virtual void slot22();
    virtual void slot23();
    virtual void slot24();
    virtual void slot25();
    virtual void slot26();
    virtual void slot27();
    virtual void slot28();
    virtual void slot29();
    virtual void slot30();
    virtual void slot31();
    virtual void slot32();
    virtual void slot33();
    virtual void slot34();
    virtual void slot35();
    virtual void slot36();
    virtual void slot37();
    virtual void slot38();
    virtual void slot39();
    virtual void slot40();
    virtual void slot41();
    virtual void slot42();
    virtual void slot43();
    virtual void slot44();
    virtual void slot45();
    virtual void slot46();
    virtual void slot47();
    virtual void slot48();
    virtual void slot49();
    virtual void slot50();
    virtual void slot51();
    virtual void slot52();
    virtual void slot53();
    virtual void slot54();
    virtual void slot55();
    virtual void slot56();
    virtual void slot57();
    virtual void slot58();
    virtual void slot59();
    virtual void slot60();
    virtual void slot61();
    virtual void slot62();
    virtual void slot63();
    virtual void slot64();
    virtual void slot65();
    virtual void slot66();
    virtual void slot67();
    virtual void slot68();
    virtual void slot69();
    virtual void slot70();
    virtual void slot71();
    virtual void slot72();
    virtual void __stdcall slot73(int value);
    virtual void slot74();
    virtual void slot75();
    virtual void slot76();
    virtual void slot77();
    virtual void slot78();
    virtual void slot79();
    virtual void slot80();
    virtual void __stdcall slot81(int stage, int texture);
};

extern Device_00251D6C *data_00251D6C;
extern int data_001FA1D0;
extern int data_00251D54;
extern int data_00251D58;

struct Layout_001060B0 {
    float x;
    float y;
    char unknown_08[0x14];
    float height;
};

extern Layout_001060B0 data_002204B8[];
extern Vector3 data_00220558[][4];

struct Corner_001060B0 {
    float x;
    float y;
    unsigned int color;
    unsigned int tint;
    float u;
    float v;
};

struct Interface_001052D0 {
    virtual long __stdcall slot0();
    virtual long __stdcall slot1();
    virtual long __stdcall slot2();
    virtual long __stdcall slot3();
    virtual int __stdcall slot4();
    virtual long __stdcall slot5(Corner_001060B0 *corners, int flags);
    virtual long __stdcall slot6();
    virtual long __stdcall slot7();
    virtual long __stdcall slot8(float depth, float offset);
    virtual long __stdcall slot9();
    virtual long __stdcall slot10(int count);
};

struct Owner_001060B0 {
    char unknown_0000[0x16ac];
    unsigned int flags;
};

struct Node {
    virtual ~Node();
    virtual void func_00011C90();
    virtual void func_00011C90_1();
    virtual void func_00011C80(int argument);

    unsigned int flags;
    int id;
    unsigned int mask;
    float depth;
    char unknown_14[0x2c];
};

// The child of Node whose destructor is func_00105A00.
struct Object_001052D0 : Node {
    virtual ~Object_001052D0();
    virtual void func_00011C80(int argument);

    int unknown_040;
    Interface_001052D0 *resource;
    Corner_001060B0 quads[6][4];
    int texture;
    char unknown_28c[0x18];
    int view;
    int unknown_2a8;
    int kind;
    unsigned int pips;
    int ownerId;
};

// Slot 3: on 0/3/5/8 with the owner's sign bit at 0x16ac set, draws five fixed quads and `pips` stepped 4-pixel
// pip quads through the resource at 0x44 under cached render state 1; on 2/7 sets depth to 0.9.
void Object_001052D0::func_00011C80(int argument)
{
    Owner_001060B0 *owner = (Owner_001060B0 *)data_0022FCE0->func_000128C0(ownerId);
    switch (argument) {
    case 0:
    case 3:
    case 5:
    case 8: {
        if (!(owner->flags & 0x80000000)) {
            break;
        }
        int saved = data_001FA1D0;
        if (saved != 1) {
            data_001FA1D0 = 1;
            data_00251D6C->slot73(1);
        }
        if (resource) {
            if (data_00251D58 != -1) {
                data_00251D58 = -1;
                data_00251D6C->slot81(1, -1);
            }
            if (data_00251D54 != texture) {
                data_00251D54 = texture;
                data_00251D6C->slot81(0, texture);
            }
            int count;
            if (resource->slot3() >= 0) {
                resource->slot5(quads[0], 0);
                resource->slot5(quads[1], 0);
                resource->slot5(quads[2], 0);
                resource->slot5(quads[4], 0);
                resource->slot5(quads[5], 0);
                float top = data_00220558[data_0022FCE0->func_000127E0(12)][view].y + data_002204B8[kind].y;
                quads[3][0].y = top;
                quads[3][1].y = top;
                float bottom = data_00220558[data_0022FCE0->func_000127E0(12)][view].y + data_002204B8[kind].height +
                               data_002204B8[kind].y;
                quads[3][2].y = bottom;
                quads[3][3].y = bottom;
                for (unsigned int i = 0; i < pips; i++) {
                    quads[3][0].x = ((float)i * 4.0f + data_00220558[data_0022FCE0->func_000127E0(12)][view].x) +
                                    data_002204B8[kind].x;
                    quads[3][1].x = quads[3][0].x + 4.0f;
                    quads[3][2].x = quads[3][0].x;
                    quads[3][3].x = quads[3][1].x;
                    resource->slot5(quads[3], 0);
                }
                count = resource->slot4();
            }
            resource->slot8(1.4f, -0.001f);
            resource->slot10(count);
        }
        if (data_001FA1D0 != saved) {
            data_001FA1D0 = saved;
            data_00251D6C->slot73(saved);
        }
        break;
    }
    case 2:
    case 7:
        depth = 0.9f;
        break;
    }
}
