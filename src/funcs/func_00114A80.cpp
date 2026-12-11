/* sym: ?func_00011C80_2@Object_00113C40@@UAEXH@Z = 0x00114A80 */
struct Vector3 {
    float x;
    float y;
    float z;
};

void __fastcall func_001BA9C0();
void func_001BAA00();
void __fastcall func_001BAA50();
void __fastcall func_001BAAA0(float *vector);
void __fastcall func_001BAC50(int *angles, int order);
void __fastcall func_001BAF70(Vector3 *eye, Vector3 *target, int roll);
void __fastcall func_001BAB20(Vector3 *out, const Vector3 *in);
void func_001BB230(float x, float y, float z);
void func_001BB630(float distance);
void func_001BB650(float distance);
unsigned int func_0014C690(float value);
void __fastcall func_001BB2E0(int angle);
void __fastcall func_001BB330(int angle);
int func_000F7BE0(unsigned int stage);

struct Object_00014A80 {
    int func_00014C60(int value);
};

extern Object_00014A80 data_001EB938;

// The screen rectangle device slot 30 takes.
struct Rect_00114A80 {
    int x;
    int y;
    int width;
    int height;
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
    virtual void __stdcall slot30(Rect_00114A80 *rect);
    virtual void __stdcall slot31(int angle, float aspect, float range);
    virtual void __stdcall slot32();
    virtual void __stdcall slot33(float value);
    virtual void __stdcall slot34();
    virtual void __stdcall slot35();
    virtual void __stdcall slot36(float *screen, Vector3 *point);
};

extern Device_00251D6C *data_00251D6C;

struct Light_00046920 {
    int unknown_00;
    unsigned int color_04;
    unsigned int color_08;
    int unknown_0c;
    Vector3 direction;
    char unknown_1c[0x34];
    int value_50;
    char unknown_54[0x1c];
};

struct Object_00046670 {
    void func_000466D0();
    void func_00046740(Light_00046920 *light);
    void func_00046940(int enable);
    void func_00046A30();
};

extern Object_00046670 data_001F93C8;
extern Light_00046920 *data_001F963C;

struct Game {
    void func_00012750();
    int func_000127E0(int index);
    void *func_000128C0(int id);
};

extern Game *data_0022FCE0;

struct Frame_00114A80 {
    char unknown_00[0x80];
    float matrix[16];
};

// A model: its frame at 0x8.
struct Model_00114A80 {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5(int first, int second);

    char unknown_04[4];
    Frame_00114A80 *frame;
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


// An item of the course: its kind and position.
struct Item_00114A80 {
    int type;
    Vector3 position;
};

// A player's marker on the course.
struct Marker_00114A80 {
    int player;
    Vector3 position;
    int angle;
};

struct Layout_00114A80 {
    int kind;
};

// Object 0x1167, the course.
struct Course_00114A80 {
    char unknown_000[0x134];
    unsigned int stage;
    char unknown_138[0x8c];
    Layout_00114A80 *layout;
    Marker_00114A80 markers[32];
    int markerCount;
    Item_00114A80 *items;
    int itemCount;
};

// The class whose table is at 0x1D2B28.
struct Object_00113C40 : Node {
    virtual ~Object_00113C40();
    virtual void func_00011C90_4();
    virtual void func_00011C80_2(int argument);

    char unknown_044[0x54];
    Model_00114A80 *holder;
    float phase;
    char unknown_0a0[4];
    float scale;
    char unknown_0a8[0x18];
    Model_00114A80 *flag;
    Model_00114A80 *otherMarker;
    char unknown_0c8[4];
    Model_00114A80 *ownMarker;
    Model_00114A80 *item;
    Model_00114A80 *otherItem;
    char unknown_0d8[0x64];
    Vector3 position;
    int angles[3];
    Vector3 eye;
    char unknown_160[0xc];
    float tilt;
    float turn;

    void func_00113D00();
    void func_00113E00();
    void func_00113E90();
    void func_00113F20();
    void func_00113FD0();
    void func_001140D0();
    void func_00114790();
};

// Slot 9: func_0014C690 of 255 x the phase at 0x9c (at most 1); full-screen rectangle (slot 30) and projection (slot
// 31: 0x3555, 1, 4000) on the device and func_00012750; if the course (object 0x1167) exists, on passes 0, 8 and 19
// draws seen from the point at 0x154, at the point at 0x13c turned by the angles at 0x148 (and, unless the stage kind
// is 2 or 7, tilted by 0x16c x 90 and turned by 0x170 x 360 degrees), under a white light from +z: the parts
// (func_00114790, func_00113D00, ...), the course items (model 0xd4 for types 2, 3, 6, 8, 9, 15-17 and those past
// 22, else 0xd0), then the other players' markers (0xc4) and this player's (0xcc, turned by its angle), each with
// the flag (0xc0) in course kind 7 when func_00014C60 says so, all scaled by 0xa4; then the model at 0x98. Pass 7
// sets the depth to 5.
void Object_00113C40::func_00011C80_2(int argument)
{
    Vector3 point;
    Vector3 up;
    up.x = 0.0f;
    up.y = 0.0f;
    up.z = 0.0f;
    float level = phase;
    if (level > 1.0f) {
        level = 1.0f;
    }
    func_0014C690(level * 255.0f);
    Rect_00114A80 rect;
    rect.x = 0;
    rect.y = 0;
    rect.width = 640;
    rect.height = 480;
    data_00251D6C->slot33(0.0f);
    data_00251D6C->slot30(&rect);
    data_00251D6C->slot31(0x3555, 1.0f, 4000.0f);
    data_0022FCE0->func_00012750();
    Course_00114A80 *course = (Course_00114A80 *)data_0022FCE0->func_000128C0(0x1167);
    if (course == 0) {
        return;
    }
    switch (argument) {
    case 0:
    case 8:
    case 19: {
        func_001BAA00();
        func_001BAF70(&eye, &up, 0);
        func_001BAAA0(&position.x);
        func_001BAC50(angles, 0);
        if (func_000F7BE0(course->stage) != 2 && func_000F7BE0(course->stage) != 7) {
            func_001BB2E0((int)((tilt * 90.0f) * 182.04445f));
            func_001BB330((int)((turn * 360.0f) * 182.04445f));
        }
        func_001BA9C0();
        if (holder) {
            func_001BAAA0(holder->frame->matrix);
        }
        Light_00046920 light = *data_001F963C;
        light.direction.x = 0.0f;
        light.direction.y = 0.0f;
        light.direction.z = 1.0f;
        light.value_50 = 0;
        light.color_04 = 0xffffff;
        light.color_08 = 0;
        data_001F93C8.func_000466D0();
        data_001F93C8.func_00046740(&light);
        data_001F93C8.func_00046940(0);
        func_00114790();
        func_00113D00();
        func_00113E00();
        func_00113E90();
        func_001140D0();
        func_00113F20();
        func_00113FD0();
        int i;
        for (i = 0; i < course->itemCount; i++) {
            func_001BA9C0();
            point.x = course->items[i].position.x * 0.01f;
            point.y = course->items[i].position.y * 0.01f;
            point.z = course->items[i].position.z * 0.01f;
            func_001BAAA0(&point.x);
            func_001BB230(scale, scale, scale);
            switch (course->items[i].type) {
            case 1:
            case 4:
            case 5:
            case 7:
            case 10:
            case 11:
            case 12:
            case 13:
            case 14:
            case 18:
            case 19:
            case 20:
            case 21:
            case 22:
                if (item) {
                    item->slot5(0, 0);
                }
                break;
            default:
                if (otherItem) {
                    otherItem->slot5(0, 0);
                }
                break;
            }
            func_001BAA50();
        }
        for (i = 0; i < course->markerCount; i++) {
            if (course->markers[i].player != data_0022FCE0->func_000127E0(0xd)) {
                func_001BA9C0();
                point.x = course->markers[i].position.x * 0.01f;
                point.y = course->markers[i].position.y * 0.01f;
                point.z = course->markers[i].position.z * 0.01f;
                func_001BAAA0(&point.x);
                func_001BB230(scale, scale, scale);
                if (otherMarker) {
                    otherMarker->slot5(0, 0);
                }
                if (course->layout->kind == 7 && data_001EB938.func_00014C60(course->markers[i].player) && flag) {
                    flag->slot5(0, 0);
                }
                func_001BAA50();
            }
        }
        for (i = 0; i < course->markerCount; i++) {
            if (course->markers[i].player == data_0022FCE0->func_000127E0(0xd)) {
                func_001BA9C0();
                point.x = course->markers[i].position.x * 0.01f;
                point.y = course->markers[i].position.y * 0.01f;
                point.z = course->markers[i].position.z * 0.01f;
                func_001BAAA0(&point.x);
                func_001BB330(course->markers[i].angle + 0x8000);
                func_001BB230(scale, scale, scale);
                if (ownMarker) {
                    ownMarker->slot5(0, 0);
                }
                if (course->layout->kind == 7 && data_001EB938.func_00014C60(course->markers[i].player) && flag) {
                    flag->slot5(0, 0);
                }
                func_001BAA50();
            }
        }
        func_001BAA50();
        data_00251D6C->slot33(0.0f);
        if (holder) {
            holder->slot5(0, 0);
        }
        data_001F93C8.func_00046A30();
        func_001BAA50();
        data_00251D6C->slot33(0.0f);
        break;
    }
    case 7:
        depth = 5.0f;
        break;
    }
}
