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
    virtual void __stdcall slot28();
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
    virtual void __stdcall slot81();
    virtual void __stdcall slot82();
    virtual void __stdcall slot83();
    virtual void __stdcall slot84();
    virtual void __stdcall slot85();
    virtual void __stdcall slot86();
    virtual void __stdcall slot87();
    virtual void __stdcall slot88();
    virtual void __stdcall slot89();
    virtual void __stdcall slot90();
    virtual void __stdcall slot91();
    virtual void __stdcall slot92();
    virtual void __stdcall slot93();
    virtual void __stdcall slot94();
    virtual void __stdcall slot95();
    virtual void __stdcall slot96();
    virtual void __stdcall slot97();
    virtual void __stdcall slot98();
    virtual void __stdcall slot99();
    virtual void __stdcall slot100();
    virtual void __stdcall slot101();
    virtual void __stdcall slot102();
    virtual void __stdcall slot103();
    virtual void __stdcall slot104();
    virtual void __stdcall slot105();
    virtual void __stdcall slot106();
    virtual void __stdcall slot107();
    virtual void __stdcall slot108();
    virtual void __stdcall slot109();
    virtual void __stdcall slot110(void *material, int kind, int value);
};

extern Device_00251D6C *data_00251D6C;

struct Game {
    void *func_000128C0(int id);
};

extern Game *data_0022FCE0;

struct Matrix_001BA950 {
    float m[4][4];
};

float func_0014C820(float value);
void __fastcall func_001BA9C0();
void __fastcall func_001BAA50();
void func_001BB460();
void __fastcall func_001BA8F0(Matrix_001BA950 *matrix);
void __fastcall func_001BA950(Matrix_001BA950 *matrix);
void __fastcall func_001BAAA0(float *vector);
void __fastcall func_001BAB20(Vector3 *out, const Vector3 *in);
void __fastcall func_001BADB0(Vector3 *position);
void __fastcall func_001BB270(float *scale);

// A part of a mesh (0x20 bytes): its material at +0x10.
struct Part_00047F40 {
    char unknown_00[0x10];
    void *material;
    char unknown_14[0xc];
};

// A mesh, and the start of each 0x6c-byte frame: its parts (+0xc) and their count (+0x10).
struct Mesh_00047F40 {
    char unknown_00[0xc];
    Part_00047F40 *parts;
    unsigned int count;
    char unknown_14[0x58];
};

struct Model_00133370 {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5(int first, int second);

    void *surface;
    Mesh_00047F40 *frames;
    Mesh_00047F40 *mesh;
    int mode;
    char unknown_14[0x10];
    unsigned int flags;
};

// The node class whose table is at 0x1CA788 (constructor 0x44940, destructor 0x44AE0).
struct Object_00044AE0 : Node {
    virtual ~Object_00044AE0();

    int unknown_44;
    int shown;
    int mode;
    Vector3 origin;
    char unknown_05c[0x28];
    Vector3 position;
    Vector3 turn;
    char unknown_09c[0xc];
    Vector3 view;
    char unknown_0b4[0x44];
    Matrix_001BA950 matrix;
    char unknown_138[0x80c];
    Model_00133370 *model;

    void func_00044F00(unsigned int *first, unsigned int *second);
    void func_00045910();
};

// Kind 2 of the draw (slot 3): the model at +0x944 in the two colours of func_00044F00 (material states 4 and 8
// set twice, flag 8 cleared), turned by +0x90 with the rotation of the matrix at +0xf8 and scaled by 9; drawn once
// when shown as 1, 3 or 4 and once more when shown as 2, 3 or 4.
void Object_00044AE0::func_00045910()
{
    data_0022FCE0->func_000128C0(7);
    Vector3 scale;
    scale.x = 9.0f;
    scale.y = 9.0f;
    scale.z = 9.0f;
    Matrix_001BA950 rotation;
    Matrix_001BA950 view;
    func_001BA9C0();
    func_001BA8F0(&matrix);
    func_001BB460();
    func_001BA950(&view);
    func_001BA950(&rotation);
    func_001BAA50();
    rotation.m[3][0] = 0.0f;
    rotation.m[3][1] = 0.0f;
    rotation.m[3][2] = 0.0f;
    unsigned int first;
    unsigned int second;
    func_00044F00(&first, &second);
    data_00251D6C->slot110(model->frames->parts->material, 4, 0);
    data_00251D6C->slot110(model->frames->parts->material, 8, 0xffffff);
    model->flags &= ~8;
    data_00251D6C->slot110(model->frames->parts->material, 4, 0);
    data_00251D6C->slot110(model->frames->parts->material, 8, 0xffffff);
    model->flags &= ~8;
    data_00251D6C->slot110(model->frames->parts->material, 1, first);
    data_00251D6C->slot110(model->frames->parts->material, 1, second);
    Vector3 place;
    data_00251D6C->slot37(&place, &this->view, 10.0f);
    func_001BA9C0();
    func_001BA8F0(&view);
    Vector3 point;
    func_001BAB20(&point, &place);
    func_001BAA50();
    func_001BA9C0();
    Vector3 offset;
    offset.x = position.x - origin.x;
    offset.y = position.y - origin.y;
    offset.z = position.z - origin.z;
    func_0014C820(offset.x * offset.x + offset.y * offset.y + offset.z * offset.z);
    func_001BAAA0(&turn.x);
    func_001BADB0((Vector3 *)&rotation);
    func_001BB270(&scale.x);
    if (shown == 4 || shown == 3 || shown == 1) {
        model->slot5(0, 0);
    }
    if (shown == 4 || shown == 3 || shown == 2) {
        model->slot5(0, 0);
    }
    func_001BAA50();
}
