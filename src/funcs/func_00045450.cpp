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
    virtual void __stdcall slot18(int value);
    virtual void __stdcall slot19();
    virtual void __stdcall slot20();
    virtual void __stdcall slot21();
    virtual void __stdcall slot22();
    virtual void __stdcall slot23();
    virtual void __stdcall slot24();
    virtual void __stdcall slot25();
    virtual void __stdcall slot26();
    virtual void __stdcall slot27();
    virtual void __stdcall slot28(int first, int second);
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
    virtual void __stdcall slot47(int kind, int size);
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
    virtual void __stdcall slot71(int value);
    virtual void __stdcall slot72();
    virtual void __stdcall slot73();
    virtual void __stdcall slot74(int first, int second);
    virtual void __stdcall slot75();
    virtual void __stdcall slot76();
    virtual void __stdcall slot77();
    virtual void __stdcall slot78();
    virtual void __stdcall slot79();
    virtual void __stdcall slot80();
    virtual void __stdcall slot81(int first, int second);
};

extern Device_00251D6C *data_00251D6C;

struct Object_0006E130 {
    int func_0006E130(int id);
};

extern Object_0006E130 data_00252790;
extern int data_00251D54;

struct Matrix_001BA950 {
    float m[4][4];
};

void func_001BA8A0();
void __fastcall func_001BA9C0();
void __fastcall func_001BAA50();
void func_001BB460();
void __fastcall func_001BA8F0(Matrix_001BA950 *matrix);
void __fastcall func_001BA950(Matrix_001BA950 *matrix);
void __fastcall func_001BAB20(Vector3 *out, const Vector3 *in);

// The four corner directions of the quad.
extern Vector3 data_001F9328[4];

#define SET_STAGE(cache, stage, value) \
    if (cache != (value)) { \
        cache = (value); \
        data_00251D6C->slot81(stage, (value)); \
    }

// One vertex of the effect's quads (0x18 bytes).
struct Vertex_000450E0 {
    float x;
    float y;
    float z;
    int colour;
    float u;
    float v;
};

// Two triangles (six vertices) form one quad.
struct Quad_000450E0 {
    Vertex_000450E0 vertices[6];
};

struct Buffer_00045450 {
    virtual void __stdcall slot0();
    virtual void __stdcall slot1();
    virtual void __stdcall slot2();
    virtual void __stdcall slot3();
    virtual int __stdcall slot4(void **data, int flags);
    virtual void __stdcall slot5();
    virtual void __stdcall slot6();
    virtual void __stdcall slot7();
    virtual void __stdcall slot8(int value);
    virtual void __stdcall slot9();
    virtual void __stdcall slot10();
    virtual void __stdcall slot11();
    virtual void __stdcall slot12();
    virtual void __stdcall slot13();
    virtual void __stdcall slot14(int count);
};

// The node class whose table is at 0x1CA788 (constructor 0x44940, destructor 0x44AE0).
struct Object_00044AE0 : Node {
    virtual ~Object_00044AE0();

    int unknown_44;
    int shown;
    int mode;
    char unknown_050[0x1c];
    float size;
    char unknown_070[0x38];
    Vector3 view;
    char unknown_0b4[0x30];
    int firstTexture;
    int secondTexture;
    char unknown_0ec[0xc];
    Matrix_001BA950 matrix;
    char unknown_138[0x800];
    Buffer_00045450 *buffer;
    Quad_000450E0 *quads;

    void func_00044F00(unsigned int *first, unsigned int *second);
    void func_000450E0(int index, Vector3 *origin, int colour, float scale, float *axes);
    void func_00045450();
};

// Kind 1 of the draw (slot 3): one quad at the screen place of +0xa8 projected to depth 10, its corners
// (0x1F9328) turned by the rotation of the matrix at +0xf8; size +0x6c in the first colour with texture +0xe4 when
// shown as 1, 3 or 4, size 15 in the second colour with texture +0xe8 when shown as 2, 3 or 4.
void Object_00044AE0::func_00045450()
{
    void *data = 0;
    func_001BA8A0();
    func_001BA9C0();
    func_001BA8F0(&matrix);
    func_001BB460();
    Matrix_001BA950 rotation;
    func_001BA950(&rotation);
    func_001BAA50();
    Vector3 axes[4];
    for (int i = 0; i < 4; i++) {
        axes[i].x = data_001F9328[i].x * rotation.m[0][0] + data_001F9328[i].y * rotation.m[1][0] +
                    data_001F9328[i].z * rotation.m[2][0];
        axes[i].y = data_001F9328[i].x * rotation.m[0][1] + data_001F9328[i].y * rotation.m[1][1] +
                    data_001F9328[i].z * rotation.m[2][1];
        axes[i].z = data_001F9328[i].x * rotation.m[0][2] + data_001F9328[i].y * rotation.m[1][2] +
                    data_001F9328[i].z * rotation.m[2][2];
    }
    Vector3 place = data_001F9328[3];
    unsigned int first;
    unsigned int second;
    func_00044F00(&first, &second);
    data_00251D6C->slot37(&place, &view, 10.0f);
    Vector3 origin;
    func_001BA9C0();
    func_001BA8F0(&rotation);
    func_001BAB20(&origin, &place);
    func_001BAA50();
    if (shown == 4 || shown == 3 || shown == 1) {
        func_000450E0(0, &origin, first, size, &axes[0].x);
        SET_STAGE(data_00251D54, 0, data_00252790.func_0006E130(firstTexture));
        buffer->slot4(&data, 0);
        *(Quad_000450E0 *)data = *quads;
        buffer->slot5();
        data_00251D6C->slot28(0, -1);
        data_00251D6C->slot47(0x142, 0x18);
        data_00251D6C->slot18(7);
        buffer->slot9();
        buffer->slot8(0);
        buffer->slot14(2);
    }
    if (shown == 4 || shown == 3 || shown == 2) {
        func_000450E0(0, &origin, second, 15.0f, &axes[0].x);
        SET_STAGE(data_00251D54, 0, data_00252790.func_0006E130(secondTexture));
        buffer->slot4(&data, 0);
        *(Quad_000450E0 *)data = *quads;
        buffer->slot5();
        data_00251D6C->slot28(0, -1);
        data_00251D6C->slot47(0x142, 0x18);
        data_00251D6C->slot18(7);
        buffer->slot9();
        buffer->slot8(0);
        buffer->slot14(2);
    }
}
