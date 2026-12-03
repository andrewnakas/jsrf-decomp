/* sym: ?func_00011C80@Object_0010A390@@UAEXH@Z = 0x0010A750 */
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
};

extern Device_00251D6C *data_00251D6C;
extern int data_001FA1D0;
extern int data_00251D54;
extern int data_00251D58;

static __forceinline void setRenderState(int value)
{
    if (data_001FA1D0 != value) {
        data_001FA1D0 = value;
        data_00251D6C->slot73(value);
    }
}

struct Place_00220B18 {
    float x;
    float y;
};

struct Rect_00101F20 {
    float u0;
    float v0;
    float u1;
    float v1;
};

struct View_0010A750 {
    float values[4];
};

extern Place_00220B18 data_00220C80[7];
extern View_0010A750 data_00220CB8[];
extern Rect_00101F20 data_002206A8[];

struct Vertex_0010A390 {
    float x;
    float y;
    int index;
    unsigned int color;
    float u;
    float v;
};

struct Interface_0010A390 {
    virtual long __stdcall slot0();
    virtual long __stdcall slot1();
    virtual long __stdcall slot2();
    virtual long __stdcall slot3();
    virtual int __stdcall slot4();
    virtual long __stdcall slot5(Vertex_0010A390 *corners, int flags);
    virtual long __stdcall slot6();
    virtual long __stdcall slot7();
    virtual long __stdcall slot8(float depth, float offset);
    virtual long __stdcall slot9();
    virtual long __stdcall slot10(int count);
};

// The objects with ids 0x115e to 0x1162 (table 0x1D2020).
struct Object_00107FE0 {
    char unknown_0000[0x16ac];
    unsigned int flags;

    int func_00107AB0();
    void func_00107AE0();
    void func_00107B00(const void *settings);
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

// A direct child of Node (table 0x1D20A0, constructor func_0010A390, destructor func_0010A580).
struct Object_0010A390 : Node {
    virtual ~Object_0010A390();
    virtual void func_00011C80(int argument);

    int unknown_040;
    Interface_0010A390 *resource;
    int count;
    int digits[7];
    int nextDigits[7];
    char unknown_84[0x24];
    Vertex_0010A390 label[4];
    Vertex_0010A390 digitQuad[4];
    int texture;
    char unknown_16c[8];
    float offset;
    int ownerId;
};

// Slot 3: on 0/3/5/8 applies viewport data_00220CB8[owner->func_00107AB0()] and while owner flag 0x40000000 is set
// draws seven rolling-odometer digit quads (splitting any digit with nextDigits[i] != -1 by offset) and the label
// quad through the resource at 0x44 under cached render state 1; on 2/7 sets depth 0.9.
void Object_0010A390::func_00011C80(int argument)
{
    Object_00107FE0 *owner = (Object_00107FE0 *)data_0022FCE0->func_000128C0(ownerId);
    switch (argument) {
    case 0:
    case 3:
    case 5:
    case 8: {
        owner->func_00107B00(&data_00220CB8[owner->func_00107AB0()]);
        if (owner->flags & 0x40000000) {
            int saved = data_001FA1D0;
            setRenderState(1);
            if (data_00251D54 != texture) {
                data_00251D54 = texture;
                data_00251D6C->slot81(0, texture);
            }
            if (data_00251D58 != -1) {
                data_00251D58 = -1;
                data_00251D6C->slot81(1, -1);
            }
            if (resource->slot3() >= 0) {
                for (int i = 0; i < 7; i++) {
                    if (nextDigits[i] == -1) {
                        digitQuad[0].x = data_00220C80[i].x;
                        digitQuad[0].y = data_00220C80[i].y;
                        digitQuad[1].x = digitQuad[0].x + 16.0f;
                        digitQuad[1].y = digitQuad[0].y;
                        digitQuad[2].x = digitQuad[0].x;
                        digitQuad[2].y = digitQuad[0].y + 19.0f;
                        digitQuad[3].x = digitQuad[1].x;
                        digitQuad[3].y = digitQuad[2].y;
                        digitQuad[0].u = data_002206A8[digits[i]].u0;
                        digitQuad[0].v = data_002206A8[digits[i]].v0;
                        digitQuad[1].u = data_002206A8[digits[i]].u1;
                        digitQuad[1].v = data_002206A8[digits[i]].v0;
                        digitQuad[2].u = data_002206A8[digits[i]].u0;
                        digitQuad[2].v = data_002206A8[digits[i]].v1;
                        digitQuad[3].u = data_002206A8[digits[i]].u1;
                        digitQuad[3].v = data_002206A8[digits[i]].v1;
                        resource->slot5(digitQuad, 0);
                    } else {
                        digitQuad[0].x = data_00220C80[i].x;
                        digitQuad[0].y = data_00220C80[i].y - offset;
                        digitQuad[1].x = digitQuad[0].x + 16.0f;
                        digitQuad[1].y = digitQuad[0].y;
                        digitQuad[2].x = digitQuad[0].x;
                        digitQuad[2].y = digitQuad[0].y + 19.0f;
                        digitQuad[3].x = digitQuad[1].x;
                        digitQuad[3].y = digitQuad[2].y;
                        digitQuad[0].u = data_002206A8[digits[i]].u0;
                        digitQuad[0].v = data_002206A8[digits[i]].v0;
                        digitQuad[1].u = data_002206A8[digits[i]].u1;
                        digitQuad[1].v = data_002206A8[digits[i]].v0;
                        digitQuad[2].u = data_002206A8[digits[i]].u0;
                        digitQuad[2].v = data_002206A8[digits[i]].v1;
                        digitQuad[3].u = data_002206A8[digits[i]].u1;
                        digitQuad[3].v = data_002206A8[digits[i]].v1;
                        resource->slot5(digitQuad, 0);

                        digitQuad[0].x = data_00220C80[i].x;
                        digitQuad[0].y = data_00220C80[i].y + 19.0f - offset;
                        digitQuad[1].x = digitQuad[0].x + 16.0f;
                        digitQuad[1].y = digitQuad[0].y;
                        digitQuad[2].x = digitQuad[0].x;
                        digitQuad[2].y = digitQuad[0].y + 19.0f;
                        digitQuad[3].x = digitQuad[1].x;
                        digitQuad[3].y = digitQuad[2].y;
                        digitQuad[0].u = data_002206A8[nextDigits[i]].u0;
                        digitQuad[0].v = data_002206A8[nextDigits[i]].v0;
                        digitQuad[1].u = data_002206A8[nextDigits[i]].u1;
                        digitQuad[1].v = data_002206A8[nextDigits[i]].v0;
                        digitQuad[2].u = data_002206A8[nextDigits[i]].u0;
                        digitQuad[2].v = data_002206A8[nextDigits[i]].v1;
                        digitQuad[3].u = data_002206A8[nextDigits[i]].u1;
                        digitQuad[3].v = data_002206A8[nextDigits[i]].v1;
                        resource->slot5(digitQuad, 0);
                    }
                }
                resource->slot5(label, 0);
                count = resource->slot4();
                resource->slot8(1.4f, 0.0f);
                resource->slot10(count);
            }
            setRenderState(saved);
        }
        owner->func_00107AE0();
        break;
    }
    case 2:
    case 7:
        depth = 0.9f;
        break;
    }
}
