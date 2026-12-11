/* fuzzy: 92.6 */
/* sym: ?func_00011C80@Object_00110830@@UAEXH@Z = 0x00110B40 */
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
    virtual void __stdcall slot81(int stage, int texture);
};

extern Device_00251D6C *data_00251D6C;
extern int data_00251D54;
extern int data_00251D58;

#define SET_STAGE(cache, stage, value) \
    if (cache != (value)) { \
        cache = (value); \
        data_00251D6C->slot81(stage, (value)); \
    }

// A vertex of the digit quad at 0xc0.
struct Vertex_00110B40 {
    float x;
    float y;
    float z;
    unsigned int color;
    float u;
    float v;
};

struct Interface_00110830 {
    virtual void __stdcall slot0();
    virtual void __stdcall slot1();
    virtual void __stdcall slot2();
    virtual long __stdcall slot3();
    virtual int __stdcall slot4();
    virtual void __stdcall slot5(Vertex_00110B40 *vertices, int flags);
    virtual void __stdcall slot6();
    virtual void __stdcall slot7();
    virtual void __stdcall slot8(float scale, int value);
    virtual void __stdcall slot9();
    virtual void __stdcall slot10(int value);
};

// The size and texture corners of a text that func_0003D650 measures.
struct Box_0003D370 {
    char unknown_00[0x10];
    float width;
    float height;
    float u0;
    float v0;
    float u1;
    float v1;
    char unknown_28[0x8];
};

struct Object_000A4D80 {
    int func_000A4C00();
    void func_000A4C10(const void *settings);
    void func_000A60D0();
};

// The seven-digit counter (table 0x1D26A8).
struct Object_00110830 : Node {
    virtual ~Object_00110830();
    virtual void func_00011C90();
    virtual void func_00011C90_1();
    virtual void func_00011C80(int argument);

    Interface_00110830 *resource;
    int value_48;
    int target[7];
    int shown[7];
    int next[7];
    char unknown_a0[0x1c];
    int digit;
    Vertex_00110B40 vertices[4];
    char unknown_120[0x4];
    int texture;
    unsigned int state;
    unsigned int frames;
    float phase;
    char unknown_134[0xc];
    float x;

    __forceinline void place(const Box_0003D370 &box)
    {
        vertices[1].x = vertices[0].x + box.width;
        vertices[1].y = vertices[0].y;
        vertices[2].x = vertices[0].x;
        vertices[2].y = vertices[0].y + box.height;
        vertices[3].x = vertices[0].x + box.width;
        vertices[3].y = vertices[0].y + box.height;
        vertices[0].u = box.u0;
        vertices[0].v = box.v0;
        vertices[1].u = box.u1;
        vertices[1].v = box.v0;
        vertices[2].u = box.u0;
        vertices[2].v = box.v1;
        vertices[3].u = box.u1;
        vertices[3].v = box.v1;
        resource->slot5(vertices, 0);
    }
};

void func_0003D650(const char *text, Box_0003D370 *box);
void func_0003D5D0(float first, float second, float scale, unsigned int value, float x, float y, int last);

extern float data_00221848[7];
extern float data_00221864[];
extern char data_00221890[][0x10];

// Slot 3 (pass `argument`): from state 2 on, sets the screen area of the owner's owner's owner (func_000A4C10) and
// in passes 0 and 8 draws the seven digits (Shift-JIS, measured by func_0003D650) with the texture at +0x124;
// a digit rolling to the next one (+0x84, -1 at rest) is drawn moved up by the phase at +0x130, and the next one,
// when above 9, below it. Then "TOTAL" and "PTS" (func_0003D5D0) and func_000A60D0. Passes 0, 7 and 8 set the
// depth to 1.
void Object_00110830::func_00011C80(int argument)
{
    char text[3];
    Box_0003D370 box;
    Object_000A4D80 *screen = (Object_000A4D80 *)parent->parent->parent;
    if (state < 2) {
        return;
    }
    screen->func_000A4C10(data_00221890[screen->func_000A4C00()]);
    switch (argument) {
    case 0:
    case 8:
        SET_STAGE(data_00251D54, 0, texture);
        SET_STAGE(data_00251D58, 1, -1);
        if (resource->slot3() >= 0) {
            for (int i = 0; i < 7; i++) {
                if (next[i] == -1) {
                    unsigned short code = (char)shown[i] + 0x824f;
                    text[0] = code >> 8;
                    text[1] = (char)code;
                    text[2] = 0;
                    func_0003D650(text, &box);
                    vertices[0].x = data_00221848[i] + x;
                    vertices[0].y = data_00221864[screen->func_000A4C00()];
                    place(box);
                } else {
                    unsigned short code = (char)shown[i] + 0x824f;
                    text[0] = code >> 8;
                    text[1] = (char)code;
                    text[2] = 0;
                    func_0003D650(text, &box);
                    vertices[0].x = data_00221848[i] + x;
                    vertices[0].y = data_00221864[screen->func_000A4C00()] - phase;
                    place(box);
                    if (next[i] > 9) {
                        code = (char)next[i] + 0x824f;
                        text[0] = code >> 8;
                        text[1] = (char)code;
                    text[2] = 0;
                        func_0003D650(text, &box);
                        vertices[0].x = data_00221848[i] + x;
                        vertices[0].y = box.height + data_00221864[screen->func_000A4C00()] - phase;
                        place(box);
                    }
                }
            }
            value_48 = resource->slot4();
            resource->slot8(1.4f, 0);
            resource->slot10(value_48);
        }
        func_0003D5D0(x + 40.0f, 203.0f, 1.1f, 0xffffffff, 1.0f, 1.0f, (int)"TOTAL");
        func_0003D5D0(x + 280.0f, 203.0f, 1.1f, 0xffffffff, 1.0f, 1.0f, (int)"PTS");
        screen->func_000A60D0();
    case 7:
        depth = 1.0f;
    }
}
