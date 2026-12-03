/* sym: ?func_00011C80@Object_001217D0@@UAEXH@Z = 0x00121F10 */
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

struct Vector3 {
    float x;
    float y;
    float z;
};

struct Game {
    void *func_000128C0(int id);
};

struct Object_00043700 {
    int func_00043700();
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
    virtual void __stdcall slot30(void *rect);
    virtual void __stdcall slot31(int angle, float aspect, float range);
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
    virtual int __stdcall slot44();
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
    virtual void __stdcall slot82();
    virtual void __stdcall slot83();
    virtual void __stdcall slot84();
    virtual void __stdcall slot85(int stage, int value);
};

// A camera view as func_0005DC90 fills it.
struct View_00050860 {
    Vector3 eye;
    Vector3 target;
    int roll;
    int angle;
    float aspect;
    float range;
    char unknown_28[0x18];
};

struct Path_00050860;

struct Object_00133350 {
    void func_00133350();
};

struct Object_00120420 : Node {
    char unknown_0044[0x194];
    float value_1d8;
    int index;
    int value_1e0;
    unsigned int value_1e4;
    char unknown_01e8[0x2c];
    int value_214;
    char unknown_0218[0x4];
    int value_21c;
    char unknown_0220[0x244];
    Vector3 offset_464;
    char unknown_0470[0x49e];
    unsigned char flags_90e[4];
    char unknown_0912[0x826];
    int value_1138;
    char unknown_113c[0x1d7e];
    unsigned char flag_2eba;
    unsigned char flag_2ebb;
    unsigned char flag_2ebc;
    char unknown_2ebd;
    unsigned char flag_2ebe;
    unsigned char flag_2ebf;
    unsigned char flag_2ec0;
    char unknown_2ec1[0x334];
    unsigned char flag_31f5;
    unsigned char flag_31f6;
    char unknown_31f7[0x66];
    unsigned char flag_325d;
    char unknown_325e;
    unsigned char flag_325f;
    unsigned char flag_3260;
    char unknown_3261[2];
    unsigned char flag_3263;
    unsigned char flag_3264;
    char unknown_3265[2];
    unsigned char flag_3267;
    char unknown_3268;
    unsigned char flag_3269;
    char unknown_326a[0xa];
    unsigned char flag_3274;
    unsigned char flag_3275;
    char unknown_3276[0xed2];
    View_00050860 *view;
    Path_00050860 *path;
    float time;
    int unknown_4154;
    float alpha;

    void func_00121480(int index);
    void func_00121640(int index);
    void func_001216A0(int index, float alpha);
    void func_00124910();
    void func_00125DF0(int value);
    void func_00133370();
    void func_00133450();
    void func_00134320(int value);
    void func_00134490();
};

// The class whose table is at 0x1D9118 (destructor 0x1217D0).
struct Object_001217D0 : Node {
    virtual ~Object_001217D0();
    virtual void func_00011C90();
    virtual void func_00011C80(int argument);

    int kind;

    void func_00121880();
};

void func_0003D610(float x, float y, float scale, unsigned int color, float width, float height, int text);
void func_0005DC90(const View_00050860 *view, Path_00050860 *path, float time, View_00050860 *out);
void __fastcall func_001BAF70(Vector3 *eye, Vector3 *target, int roll);

extern Game *data_0022FCE0;
extern Device_00251D6C *data_00251D6C;
extern Object_00043700 data_001FC724;
extern int data_00251D54;
extern int *data_00227BA8[];

// Slot 3: on pass 9 draws the graffiti screen of object 0x1de2 for the kind at +0x44 in one scene: lights the flag
// at 0x3267 (kind 12) or 0x3269, in kind 8 the buttons (func_00133350) and, unless +0x1e0 is set, the piece at
// +0x1dc; kind 2 takes its projection and camera from the view at 0x4148 along the path at 0x414c (func_0005DC90).
// Then object 0x1de3's list (func_00125DF0), in kinds 6 and 7 the piece faded by +0x1d8, this node's hint
// (func_00121880), the children and buttons (all kinds but 2), the models (kind 8), and the hint text at (90, 173)
// with 0x1de2's alpha, or in kind 12 func_00134320(1). func_00134490 runs after the scene while +0x1e0 is set.
void Object_001217D0::func_00011C80(int argument)
{
    if (argument != 9) {
        return;
    }
    unsigned int color;
    Object_00120420 *menu = (Object_00120420 *)data_0022FCE0->func_000128C0(0x1de2);
    Object_00120420 *list = (Object_00120420 *)data_0022FCE0->func_000128C0(0x1de3);
    if (menu->alpha >= 1.0f) {
        color = 0xffffffff;
    } else {
        color = ((int)(menu->alpha * 255.0f) << 24) | 0xffffff;
    }
    if (kind != 12) {
        menu->flag_3269 = 1;
    } else {
        menu->flag_3267 = 1;
    }
    if (data_00251D6C->slot44() >= 0) {
        data_00251D6C->slot85(0, 0);
        data_00251D6C->slot85(1, 0);
        if (kind == 8) {
            ((Object_00133350 *)menu)->func_00133350();
            if (menu->value_1e0 == 0) {
                menu->flag_2ebc = 1;
                menu->flag_2ec0 = 1;
                if (menu->value_1138 == 0) {
                    menu->flag_2ebf = 1;
                    menu->flag_2eba = 1;
                } else {
                    menu->flag_2ebe = 1;
                    menu->flag_2ebb = 1;
                }
                menu->func_00121480(menu->index);
                menu->func_00121640(menu->index);
            }
        }
        if (data_00251D54 != -1) {
            data_00251D54 = -1;
            data_00251D6C->slot81(0, -1);
        }
        data_00251D6C->slot85(0, 1);
        data_00251D6C->slot85(1, 1);
        data_00251D6C->slot30(0);
        if (kind == 2) {
            View_00050860 view;
            func_0005DC90(menu->view, menu->path, menu->time, &view);
            data_00251D6C->slot31(view.angle, view.aspect, view.range);
            func_001BAF70(&view.eye, &view.target, view.roll);
        }
        if (kind == 2) {
            list->func_00125DF0(1);
        } else {
            list->func_00125DF0(0);
        }
        if (kind == 6 || kind == 7) {
            data_00251D6C->slot85(0, 0);
            data_00251D6C->slot85(1, 0);
            menu->func_00121480(menu->index);
            menu->func_001216A0(menu->index, menu->value_1d8);
            if (data_00251D54 != -1) {
                data_00251D54 = -1;
                data_00251D6C->slot81(0, -1);
            }
            data_00251D6C->slot85(0, 1);
            data_00251D6C->slot85(1, 1);
        }
        func_00121880();
        if (kind != 2) {
            menu->Node::func_00011C90();
        }
        if (kind != 2) {
            menu->func_00133450();
        }
        if (kind == 8) {
            menu->func_00133370();
        }
        if (kind != 12) {
            if (menu->value_1e0 == 0) {
                func_0003D610(90.0f, 173.0f, 1.0f, color, 0.8f, 0.8f, *data_00227BA8[data_001FC724.func_00043700()]);
            }
        } else {
            menu->func_00134320(1);
        }
        data_00251D6C->slot45();
    }
    if (menu->value_1e0) {
        menu->func_00134490();
    }
}
