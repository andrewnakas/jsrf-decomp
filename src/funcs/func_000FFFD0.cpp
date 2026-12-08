/* sym: ?func_00011C80@Object_000FFB90@@UAEXH@Z = 0x000FFFD0 */
struct Game {
    void *func_000128C0(int id);
};

extern Game *data_0022FCE0;

unsigned int func_0014C690(float value);
void func_0003D5D0(float first, float second, float scale, unsigned int value, float x, float y, int last);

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

extern Place_00220B18 data_0021FEF0[4];
extern Place_00220B18 data_0021FF10[4];
extern Place_00220B18 data_0021FF30[8];
extern Place_00220B18 data_00220B18[];
extern Rect_00101F20 data_002206A8[];

struct Corner_00101F20 {
    float x;
    float y;
    unsigned int color;
    unsigned int tint;
    float u;
    float v;
};

struct Interface_000FFB90 {
    virtual long __stdcall slot0();
    virtual long __stdcall slot1();
    virtual long __stdcall slot2();
    virtual long __stdcall slot3();
    virtual int __stdcall slot4();
    virtual long __stdcall slot5(Corner_00101F20 *corners, int flags);
    virtual long __stdcall slot6();
    virtual long __stdcall slot7();
    virtual long __stdcall slot8(float depth, float offset);
    virtual long __stdcall slot9();
    virtual long __stdcall slot10(int count);
};

struct Owner_000FFFD0 {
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

// A direct child of Node (constructor func_000FFB90, destructor func_000FFD10).
struct Object_000FFB90 : Node {
    virtual ~Object_000FFB90();
    virtual void func_00011C80(int argument);

    int unknown_040;
    Interface_000FFB90 *resource;
    int digits0[4];
    int digits1[4];
    int digits2[8];
    char unknown_088[0x18];
    Corner_00101F20 quad[4];
    int texture;
    int count;
    int place;
    char unknown_10c[8];
    float alpha;
    float slide;
    float alpha2;
    int ownerId;
};

// Slot 3: on 0/3/5/8 while alpha > 0 and owner flag 0x100 is set, draws two 4-digit rows slid in by `slide`, an
// optional 8-digit row when alpha2 > 0, and a Shift-JIS multiplier glyph via func_0003D5D0; on 2/7 sets depth 0.9.
void Object_000FFB90::func_00011C80(int argument)
{
    Owner_000FFFD0 *owner = (Owner_000FFFD0 *)data_0022FCE0->func_000128C0(ownerId);
    if (!owner) {
        return;
    }
    switch (argument) {
    case 0:
    case 3:
    case 5:
    case 8: {
        if (!(alpha > 0.0f)) {
            break;
        }
        unsigned int color = (func_0014C690(alpha * 255.0f) << 24) | 0xe6c800;
        unsigned int color2;
        if (alpha2 < 1.0f) {
            color2 = (func_0014C690(alpha2 * 255.0f) << 24) | 0xe6c800;
        } else {
            color2 = color;
        }
        if (!(owner->flags & 0x100)) {
            break;
        }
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
            for (int i = 0; i < 4; i++) {
                if (digits0[i] != -1) {
                    quad[0].color = color;
                    quad[1].color = color;
                    quad[2].color = color;
                    quad[3].color = color;
                    quad[0].x = data_0021FEF0[i].x - (data_0021FEF0[0].x + data_0021FF30[5].x + 16.0f) * (1.0f - slide);
                    quad[0].y = data_00220B18[place].y;
                    quad[1].x = quad[0].x + 16.0f;
                    quad[1].y = quad[0].y;
                    quad[2].x = quad[0].x;
                    quad[2].y = quad[0].y + 19.0f;
                    quad[3].x = quad[1].x;
                    quad[3].y = quad[2].y;
                    quad[0].u = data_002206A8[digits0[i]].u0;
                    quad[0].v = data_002206A8[digits0[i]].v0;
                    quad[1].u = data_002206A8[digits0[i]].u1;
                    quad[1].v = data_002206A8[digits0[i]].v0;
                    quad[2].u = data_002206A8[digits0[i]].u0;
                    quad[2].v = data_002206A8[digits0[i]].v1;
                    quad[3].u = data_002206A8[digits0[i]].u1;
                    quad[3].v = data_002206A8[digits0[i]].v1;
                    resource->slot5(quad, 0);
                }
                if (digits1[i] != -1) {
                    quad[0].color = color;
                    quad[1].color = color;
                    quad[2].color = color;
                    quad[3].color = color;
                    quad[0].x = data_0021FF10[i].x - (data_0021FEF0[0].x + data_0021FF30[5].x + 16.0f) * (1.0f - slide);
                    quad[0].y = data_00220B18[place].y;
                    quad[1].x = quad[0].x + 16.0f;
                    quad[1].y = quad[0].y;
                    quad[2].x = quad[0].x;
                    quad[2].y = quad[0].y + 19.0f;
                    quad[3].x = quad[1].x;
                    quad[3].y = quad[2].y;
                    quad[0].u = data_002206A8[digits1[i]].u0;
                    quad[0].v = data_002206A8[digits1[i]].v0;
                    quad[1].u = data_002206A8[digits1[i]].u1;
                    quad[1].v = data_002206A8[digits1[i]].v0;
                    quad[2].u = data_002206A8[digits1[i]].u0;
                    quad[2].v = data_002206A8[digits1[i]].v1;
                    quad[3].u = data_002206A8[digits1[i]].u1;
                    quad[3].v = data_002206A8[digits1[i]].v1;
                    resource->slot5(quad, 0);
                }
            }
            if (alpha2 > 0.0f) {
                for (int i = 0; i < 8; i++) {
                    if (digits2[i] != -1) {
                        quad[0].color = color2;
                        quad[1].color = color2;
                        quad[2].color = color2;
                        quad[3].color = color2;
                        quad[0].x = data_0021FF30[i].x;
                        quad[0].y = data_00220B18[place].y + 28.0f;
                        quad[1].x = quad[0].x + 16.0f;
                        quad[1].y = quad[0].y;
                        quad[2].x = quad[0].x;
                        quad[2].y = quad[0].y + 19.0f;
                        quad[3].x = quad[1].x;
                        quad[3].y = quad[2].y;
                        quad[0].u = data_002206A8[digits2[i]].u0;
                        quad[0].v = data_002206A8[digits2[i]].v0;
                        quad[1].u = data_002206A8[digits2[i]].u1;
                        quad[1].v = data_002206A8[digits2[i]].v0;
                        quad[2].u = data_002206A8[digits2[i]].u0;
                        quad[2].v = data_002206A8[digits2[i]].v1;
                        quad[3].u = data_002206A8[digits2[i]].u1;
                        quad[3].v = data_002206A8[digits2[i]].v1;
                        resource->slot5(quad, 0);
                    }
                }
            }
            count = resource->slot4();
            resource->slot8(1.4f, 0.0f);
            resource->slot10(count);
        }
        func_0003D5D0(115.0f - (data_0021FEF0[0].x + data_0021FF30[5].x + 16.0f) * (1.0f - slide),
            data_00220B18[place].y, 1.1f, color, 0.7f, 0.7f, (int)"\x82\x77");
        setRenderState(saved);
        break;
    }
    case 2:
    case 7:
        depth = 0.9f;
        break;
    }
}
