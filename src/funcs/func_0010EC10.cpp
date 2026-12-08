/* sym: ?func_00011C80@Object_0010E8F0@@UAEXH@Z = 0x0010EC10 */
struct Node {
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
    virtual void __stdcall slot73(int value);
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

extern int data_001FA1D0;
extern int data_00251D54;
extern int data_00251D58;

struct Game {
    int func_000127E0(int index);
};

extern Game *data_0022FCE0;

// A screen vertex of the quads (0x18 bytes).
struct Vertex_0010EC10 {
    float x;
    float y;
    unsigned int color;
    unsigned int specular;
    float u;
    float v;
};

struct Resource_0010E8F0 {
    virtual void __stdcall slot0();
    virtual void __stdcall slot1();
    virtual void __stdcall slot2();
    virtual long __stdcall slot3();
    virtual int __stdcall slot4();
    virtual void __stdcall slot5(Vertex_0010EC10 *quad, int flags);
    virtual void __stdcall slot6();
    virtual void __stdcall slot7();
    virtual void __stdcall slot8(float scale, int flags);
    virtual void __stdcall slot9();
    virtual void __stdcall slot10(int value);
};

struct Vector3 {
    float x;
    float y;
    float z;
};

struct Point_0010EC10 {
    float x;
    float y;
};

// The texture rectangles of the digits (0x10 bytes each).
struct Rect_00101F20 {
    float u0;
    float v0;
    float u1;
    float v1;
};

struct Rect_00103AE0 {
    float u0;
    float v0;
    float u1;
    float v1;
};

// The shake of each player's display, by the value of func_000127E0(0xc) and the player at 0x170.
extern Vector3 data_002215F0[][4];
// Where the two digits of each number go, by kind.
extern Point_0010EC10 data_00221430[][2];
extern Point_0010EC10 data_002214A0[][2];
extern Point_0010EC10 data_00221510[][2];
// Where the two backgrounds go, by kind.
extern Point_0010EC10 data_00221580[][2];
// The digits: small ones for kinds 1 and 4, large ones otherwise.
extern Rect_00101F20 data_002206A8[];
extern Rect_00103AE0 data_00220748[];
// The size of the background.
extern float data_002209C8;
extern float data_002209CC;

struct Object_0010E8F0 : Node {
    virtual ~Object_0010E8F0();
    virtual void func_00011C90();
    virtual void func_00011C80(int argument);

    int unknown_040;
    unsigned int value_44;
    unsigned int flags_48;
    Resource_0010E8F0 *resource;
    int first[4];
    int second[4];
    int third[4];
    char unknown_080[0xc];
    Vertex_0010EC10 background[4];
    Vertex_0010EC10 digit[4];
    float offset_14c;
    int texture;
    int value_154;
    unsigned int color;
    int unknown_15c;
    int kind;
    char unknown_164[0xc];
    int player;
};

#define DIGIT(numbers, places) \
    for (i = 0; i < 2; i++) { \
        digit[0].x = shake.x + places[kind][i].x; \
        digit[0].y = shake.y + places[kind][i].y; \
        switch (kind) { \
        case 1: \
        case 4: \
            digit[1].x = digit[0].x + 16.0f; \
            digit[2].y = digit[0].y + 19.0f; \
            digit[0].u = data_002206A8[numbers[i]].u0; \
            digit[0].v = data_002206A8[numbers[i]].v0; \
            digit[1].u = data_002206A8[numbers[i]].u1; \
            digit[1].v = data_002206A8[numbers[i]].v0; \
            digit[2].u = data_002206A8[numbers[i]].u0; \
            digit[2].v = data_002206A8[numbers[i]].v1; \
            digit[3].u = data_002206A8[numbers[i]].u1; \
            digit[3].v = data_002206A8[numbers[i]].v1; \
            break; \
        default: \
            digit[1].x = digit[0].x + 25.0f; \
            digit[2].y = digit[0].y + 27.0f; \
            digit[0].u = data_00220748[numbers[i]].u0; \
            digit[0].v = data_00220748[numbers[i]].v0; \
            digit[1].u = data_00220748[numbers[i]].u1; \
            digit[1].v = data_00220748[numbers[i]].v0; \
            digit[2].u = data_00220748[numbers[i]].u0; \
            digit[2].v = data_00220748[numbers[i]].v1; \
            digit[3].u = data_00220748[numbers[i]].u1; \
            digit[3].v = data_00220748[numbers[i]].v1; \
            break; \
        } \
        digit[1].y = digit[0].y; \
        digit[2].x = digit[0].x; \
        digit[3].x = digit[1].x; \
        digit[3].y = digit[2].y; \
        resource->slot5(digit, 0); \
    }

// Slot 3: unless 0x48 is negative, on 0, 3, 5 and 8 draws the three numbers (two digits each, placed by the kind at
// 0x160, small digits for kinds 1 and 4), then the two backgrounds, through the resource at 0x4c in the colour at
// 0x158, shaken by data_002215F0 when 0x44 is negative; on 2 and 7, depth 1.
void Object_0010E8F0::func_00011C80(int argument)
{
    Point_0010EC10 shake;
    shake.x = 0.0f;
    shake.y = 0.0f;
    if (flags_48 & 0x80000000)
        return;
    switch (argument) {
    case 0:
    case 3:
    case 5:
    case 8: {
        if (data_00251D54 != texture) {
            data_00251D54 = texture;
            data_00251D6C->slot81(0, texture);
        }
        if (data_00251D58 != -1) {
            data_00251D58 = -1;
            data_00251D6C->slot81(1, -1);
        }
        if (resource->slot3() < 0)
            return;
        if (value_44 & 0x80000000) {
            shake.x = data_002215F0[data_0022FCE0->func_000127E0(0xc)][player].x;
            shake.y = data_002215F0[data_0022FCE0->func_000127E0(0xc)][player].y;
        }
        shake.y += offset_14c;
        int saved = data_001FA1D0;
        if (saved != 1) {
            data_001FA1D0 = 1;
            data_00251D6C->slot73(1);
        }
        int i;
        for (i = 0; i < 4; i++) {
            digit[i].color = color;
            digit[i].specular = color;
            background[i].color = color;
            background[i].specular = color;
        }
        DIGIT(first, data_00221430)
        DIGIT(second, data_002214A0)
        for (i = 0; i < 2; i++) {
            digit[0].x = shake.x + data_00221510[kind][i].x;
            digit[0].y = shake.y + data_00221510[kind][i].y;
            digit[1].x = digit[0].x + 16.0f;
            digit[1].y = digit[0].y;
            digit[2].x = digit[0].x;
            digit[2].y = digit[0].y + 19.0f;
            digit[3].x = digit[1].x;
            digit[3].y = digit[2].y;
            digit[0].u = data_002206A8[third[i]].u0;
            digit[0].v = data_002206A8[third[i]].v0;
            digit[1].u = data_002206A8[third[i]].u1;
            digit[1].v = data_002206A8[third[i]].v0;
            digit[2].u = data_002206A8[third[i]].u0;
            digit[2].v = data_002206A8[third[i]].v1;
            digit[3].u = data_002206A8[third[i]].u1;
            digit[3].v = data_002206A8[third[i]].v1;
            resource->slot5(digit, 0);
        }
        for (i = 0; i < 2; i++) {
            background[0].x = shake.x + data_00221580[kind][i].x;
            background[0].y = shake.y + data_00221580[kind][i].y;
            background[1].x = data_002209C8 + background[0].x;
            background[1].y = background[0].y;
            background[2].x = background[0].x;
            background[2].y = data_002209CC + background[0].y;
            background[3].x = background[1].x;
            background[3].y = background[2].y;
            resource->slot5(background, 0);
        }
        value_154 = resource->slot4();
        resource->slot8(1.4f, 0);
        resource->slot10(value_154);
        if (data_001FA1D0 != saved) {
            data_001FA1D0 = saved;
            data_00251D6C->slot73(saved);
        }
        break;
    }
    case 2:
    case 7:
        depth = 1.0f;
        break;
    }
}
