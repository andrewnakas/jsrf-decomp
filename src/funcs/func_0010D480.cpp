/* sym: ?func_00011C80@Object_0010CF70@@UAEXH@Z = 0x0010D480 */
struct Game {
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
    virtual void slot82();
    virtual void slot83();
    virtual void slot84();
    virtual void slot85();
    virtual void slot86();
    virtual void slot87();
    virtual void slot88();
    virtual void slot89();
    virtual void slot90();
    virtual void slot91();
    virtual void slot92();
    virtual void slot93();
    virtual void slot94();
    virtual void slot95();
    virtual void slot96();
    virtual void slot97();
    virtual void slot98();
    virtual void slot99();
    virtual void slot100();
    virtual void slot101();
    virtual void slot102();
    virtual void slot103();
    virtual void slot104();
    virtual void slot105();
    virtual void slot106();
    virtual void slot107();
    virtual void slot108();
    virtual void slot109();
    virtual void slot110();
    virtual void slot111();
    virtual void slot112();
    virtual void __stdcall slot113(int value);
};

extern Device_00251D6C *data_00251D6C;
extern int data_001FA1D0;
extern int data_00251D54;
extern int data_00251D58;

extern float data_00220D68;
extern float data_00220D6C;
extern float data_00220D70;
extern float data_00220D74;
extern float data_00220D78;
extern float data_00220D7C;
extern float data_00220D80;
extern float data_00220D84;
extern float data_00220E28;
extern float data_00220E2C;
extern float data_00220E30;
extern float data_00220E34;
extern float data_00220E38;
extern float data_00220E3C;
extern float data_00220E40;
extern float data_00220E44;

struct Corner_0010CF70 {
    float x;
    float y;
    unsigned int color;
    unsigned int tint;
    float u;
    float v;
};

struct Interface_0010CF70 {
    virtual long __stdcall slot0();
    virtual long __stdcall slot1();
    virtual long __stdcall slot2();
    virtual long __stdcall slot3();
    virtual int __stdcall slot4();
    virtual long __stdcall slot5(Corner_0010CF70 *corners, int flags);
    virtual long __stdcall slot6();
    virtual long __stdcall slot7();
    virtual long __stdcall slot8(float depth, float offset);
    virtual long __stdcall slot9();
    virtual long __stdcall slot10(int count);
};

struct Owner_0010D480 {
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

// The child of Node whose table is at 0x1D2328 (constructor func_0010CF70, destructor func_0010D300).
struct Object_0010CF70 : Node {
    virtual ~Object_0010CF70();
    virtual void func_00011C80(int argument);

    int unknown_040;
    Interface_0010CF70 *first;
    Corner_0010CF70 quad0[4];
    Corner_0010CF70 quad1[4];
    Corner_0010CF70 quad2[4];
    Interface_0010CF70 *second;
    Corner_0010CF70 quad3[4];
    int texture;
    float level;
    float limit;
    int ownerId;
};

// Slot 3: on 0/3/5/8 with owner flag 0x2000000 set, draws quad3 through `second` (depth 1.4) and two dynamic quads
// plus quad0/quad1 through `first` (depth 1.6, offset -0.001) under device slot 113 = 0 and cached render state 1;
// on 2/7 sets depth 0.9.
void Object_0010CF70::func_00011C80(int argument)
{
    Owner_0010D480 *owner = (Owner_0010D480 *)data_0022FCE0->func_000128C0(ownerId);
    switch (argument) {
    case 0:
    case 3:
    case 5:
    case 8: {
        if (!(owner->flags & 0x2000000)) {
            break;
        }
        data_00251D6C->slot113(0);
        int saved = data_001FA1D0;
        if (saved != 1) {
            data_001FA1D0 = 1;
            data_00251D6C->slot73(1);
        }
        if (data_00251D58 != -1) {
            data_00251D58 = -1;
            data_00251D6C->slot81(1, -1);
        }
        if (data_00251D54 != texture) {
            data_00251D54 = texture;
            data_00251D6C->slot81(0, texture);
        }
        int count;
        if (second) {
            if (second->slot3() >= 0) {
                second->slot5(quad3, 2);
                count = second->slot4();
            }
            second->slot8(1.4f, 0.0f);
            second->slot10(count);
        }
        if (first) {
            if (first->slot3() >= 0) {
                quad2[0].x = data_00220D68;
                quad2[0].y = data_00220D6C;
                quad2[1].x = quad2[0].x + data_00220D80;
                quad2[1].y = quad2[0].y;
                quad2[2].x = quad2[0].x;
                quad2[2].y = quad2[0].y + data_00220D84;
                quad2[3].x = quad2[1].x;
                quad2[3].y = quad2[2].y;
                quad2[0].u = data_00220D70;
                quad2[0].v = data_00220D74;
                quad2[1].u = data_00220D78;
                quad2[1].v = data_00220D74;
                quad2[2].u = data_00220D70;
                quad2[2].v = data_00220D7C;
                quad2[3].u = data_00220D78;
                quad2[3].v = data_00220D7C;
                first->slot5(quad2, 0);

                quad2[0].x = data_00220E28;
                quad2[0].y = data_00220E2C;
                quad2[1].x = quad2[0].x + data_00220E40;
                quad2[1].y = quad2[0].y;
                quad2[2].x = quad2[0].x;
                quad2[2].y = quad2[0].y + data_00220E44;
                quad2[3].x = quad2[1].x;
                quad2[3].y = quad2[2].y;
                quad2[0].u = data_00220E30;
                quad2[0].v = data_00220E34;
                quad2[1].u = data_00220E38;
                quad2[1].v = data_00220E34;
                quad2[2].u = data_00220E30;
                quad2[2].v = data_00220E3C;
                quad2[3].u = data_00220E38;
                quad2[3].v = data_00220E3C;
                first->slot5(quad2, 0);

                first->slot5(quad0, 0);
                first->slot5(quad1, 0);
                count = first->slot4();
            }
            first->slot8(1.6f, -0.001f);
            first->slot10(count);
        }
        if (data_001FA1D0 != saved) {
            data_001FA1D0 = saved;
            data_00251D6C->slot73(saved);
        }
        data_00251D6C->slot113(1);
        break;
    }
    case 2:
    case 7:
        depth = 0.9f;
        break;
    }
}
