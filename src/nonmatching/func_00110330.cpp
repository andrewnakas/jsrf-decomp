/* fuzzy: 89.7 */
/* sym: ?func_00011C80@Object_0010FD30@@UAEXH@Z = 0x00110330 */
struct Game {
    void *func_000128C0(int id);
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
    Node *drawNext;
    Node **drawLink;
    Node ***drawTail;

    void func_00011BE0(Node *node);
    void func_00011C20(Node *node);
};

// A screen rectangle.
struct Rect_002588A0 {
    int x;
    int y;
    int width;
    int height;
};

// A vertex of the quads at 0x1ac.
struct Vertex_00110330 {
    float x;
    float y;
    float z;
    unsigned int color;
    float u;
    float v;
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
    virtual void __stdcall slot30(const Rect_002588A0 *rect);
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

struct Interface_0010FD30 {
    virtual void __stdcall slot0();
    virtual void __stdcall slot1();
    virtual void __stdcall slot2();
    virtual long __stdcall slot3();
    virtual int __stdcall slot4();
    virtual void __stdcall slot5(Vertex_00110330 *vertices, int flags);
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

// The rolling digits of a channel: how far they have rolled, the digits shown and the digits rolling in (-1 when
// at rest).
struct Roll_00110330 {
    float offset;
    char unknown_04[0x8];
    int digits[2];
    int next[2];
    char unknown_1c[0x8];
};

// One of the channels at 0x9c (0x44 bytes each).
struct Channel_0010FD30 {
    int player;
    int number;
    int state;
    char unknown_0c[0x14];
    Roll_00110330 roll;
};

struct Object_00043700 {
    int func_00043700();
};

// A direct child of Node (table 0x1D2580, destructor func_0010FEC0) that holds a resource at 0x44.
struct Object_0010FD30 : Node {
    virtual ~Object_0010FD30();
    virtual void func_00011C90();
    virtual void func_00011C80(int argument);
    virtual void func_00011C90_2();
    virtual void func_00011C80_1(int argument);

    char unknown_040[0x004];
    Interface_0010FD30 *resource;
    int value_48;
    int value;
    int mode;
    int count;
    char unknown_058[0x44];
    Channel_0010FD30 channels[4];
    Vertex_00110330 vertices[4];
    int texture;
    unsigned int phase;
};

extern Game *data_0022FCE0;
extern Device_00251D6C *data_00251D6C;
extern int data_00251D54;
extern int data_00251D58;
extern Object_00043700 data_001FC724;
extern const char **data_0021BC60[];
extern Rect_002588A0 data_002588A0[];
extern float data_0022174C[2];
extern float data_00221754[];

void func_0003D650(const char *text, Box_0003D370 *box);
void func_0003D5D0(float first, float second, float scale, unsigned int value, float x, float y, int last);

// Slot 3: pass 7 sets the depth to 1. Passes 0 and 8 draw the channels: with the texture at 0x20c on stage 0 and
// none on stage 1, from phase 2 on each channel's two digits as full-width characters (0x824f + digit, measured by
// func_0003D650) in quads at data_0022174C (x) and data_00221754 (y) clipped to its rectangle in data_002588A0: a
// digit with no next value (-1) at rest, otherwise rolled up by the channel's offset with the next digit (when it is
// 9 or less) below it. Then the name of each channel's player from data_0021BC60 at (170, y) once its state is 1.
void Object_0010FD30::func_00011C80(int argument)
{
    Rect_002588A0 rect;
    rect.x = 0;
    rect.y = 0;
    rect.width = 640;
    rect.height = 480;
    switch (argument) {
    case 0:
    case 8: {
        if (data_00251D54 != texture) {
            data_00251D54 = texture;
            data_00251D6C->slot81(0, texture);
        }
        if (data_00251D58 != -1) {
            data_00251D58 = -1;
            data_00251D6C->slot81(1, -1);
        }
        int i;
        if (phase >= 2) {
            resource->slot8(1.4f, 0);
            for (i = 0; i < count; i++) {
                if (resource->slot3() >= 0) {
                    data_00251D6C->slot30(&data_002588A0[i]);
                    for (int k = 0; k < 2; k++) {
                        char text[3];
                        Box_0003D370 box;
                        if (channels[i].roll.next[k] == -1) {
                            unsigned short code = (char)channels[i].roll.digits[k] + 0x824f;
                            text[0] = code >> 8;
                            text[1] = (char)code;
                            text[2] = 0;
                            func_0003D650(text, &box);
                            vertices[0].x = data_0022174C[k];
                            vertices[0].y = data_00221754[i];
                            vertices[1].x = box.width + vertices[0].x;
                            vertices[1].y = vertices[0].y;
                            vertices[2].x = vertices[0].x;
                            vertices[2].y = box.height + vertices[0].y;
                            vertices[3].x = box.width + vertices[0].x;
                            vertices[3].y = box.height + vertices[0].y;
                            vertices[0].u = box.u0;
                            vertices[0].v = box.v0;
                            vertices[1].u = box.u1;
                            vertices[1].v = box.v0;
                            vertices[2].u = box.u0;
                            vertices[2].v = box.v1;
                            vertices[3].u = box.u1;
                            vertices[3].v = box.v1;
                            resource->slot5(vertices, 0);
                        } else {
                            unsigned short code = (char)channels[i].roll.digits[k] + 0x824f;
                            text[0] = code >> 8;
                            text[1] = (char)code;
                            text[2] = 0;
                            func_0003D650(text, &box);
                            vertices[0].x = data_0022174C[k];
                            vertices[0].y = data_00221754[i] - channels[i].roll.offset;
                            vertices[1].x = box.width + vertices[0].x;
                            vertices[1].y = vertices[0].y;
                            vertices[2].x = vertices[0].x;
                            vertices[2].y = box.height + vertices[0].y;
                            vertices[3].x = box.width + vertices[0].x;
                            vertices[3].y = box.height + vertices[0].y;
                            vertices[0].u = box.u0;
                            vertices[0].v = box.v0;
                            vertices[1].u = box.u1;
                            vertices[1].v = box.v0;
                            vertices[2].u = box.u0;
                            vertices[2].v = box.v1;
                            vertices[3].u = box.u1;
                            vertices[3].v = box.v1;
                            resource->slot5(vertices, 0);
                            if (channels[i].roll.next[k] <= 9) {
                                unsigned short code = (char)channels[i].roll.next[k] + 0x824f;
                                text[0] = code >> 8;
                                text[1] = (char)code;
                                text[2] = 0;
                                func_0003D650(text, &box);
                                vertices[0].x = data_0022174C[k];
                                vertices[0].y = box.height + data_00221754[i] - channels[i].roll.offset;
                                vertices[1].x = box.width + vertices[0].x;
                                vertices[1].y = vertices[0].y;
                                vertices[2].x = vertices[0].x;
                                vertices[2].y = box.height + vertices[0].y;
                                vertices[3].x = box.width + vertices[0].x;
                                vertices[3].y = box.height + vertices[0].y;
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
                        }
                    }
                    value_48 = resource->slot4();
                    resource->slot10(value_48);
                }
            }
        }
        data_00251D6C->slot30(&rect);
        for (i = 0; i < count; i++) {
            if (channels[i].state >= 1) {
                func_0003D5D0(170.0f, data_00221754[i], 1.1f, 0xffffffff, 1.0f, 1.0f,
                              (int)data_0021BC60[data_001FC724.func_00043700()][channels[i].player]);
            }
        }
        break;
    }
    case 7:
        depth = 1.0f;
        break;
    }
}
