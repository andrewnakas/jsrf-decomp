/* sym: ?func_00011C80@Object_000967E0@@UAEXH@Z = 0x00096F80 */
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
    virtual void __stdcall slot00();
    virtual void __stdcall slot01();
    virtual void __stdcall slot02();
    virtual void __stdcall slot03();
    virtual void __stdcall slot04();
    virtual void __stdcall slot05();
    virtual void __stdcall slot06();
    virtual void __stdcall slot07();
    virtual void __stdcall slot08();
    virtual void __stdcall slot09();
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
    virtual void __stdcall slot28(int stream, int shader);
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
    virtual void __stdcall slot47(unsigned int format, int stride);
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
    virtual void __stdcall slot71(int enable);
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
extern int data_001FA1CC;

struct Vertex_00096F80 {
    float x;
    float y;
    float z;
    unsigned int color;
    float u;
    float v;
};

struct Buffer_00096F80 {
    virtual void __stdcall slot00();
    virtual void __stdcall slot01();
    virtual void __stdcall slot02();
    virtual void __stdcall slot03();
    virtual void __stdcall Lock(Vertex_00096F80 **data, int flags);
    virtual void __stdcall Unlock();
    virtual void __stdcall slot06();
    virtual void __stdcall slot07();
    virtual void __stdcall slot08(int mode);
    virtual void __stdcall slot09();
    virtual void __stdcall slot10();
    virtual void __stdcall slot11();
    virtual void __stdcall slot12();
    virtual void __stdcall Draw(int count);
};

struct Vector3 {
    float x;
    float y;
    float z;
};

struct Edge_00096F80 {
    Vector3 a;
    Vector3 b;
};

struct Fade_00096F80 {
    int a;
    int b;
};

struct Object_000967E0 : Node {
    virtual ~Object_000967E0();
    virtual void func_00011C90_1();
    virtual void func_00011C80(int argument);
    virtual void func_00011C90_3();
    virtual void func_00011C80_1(int argument);

    char unknown_040[4];
    Edge_00096F80 edges[120];
    Fade_00096F80 fades[120];
    unsigned int count;
    int timer;
    int alpha;
    Buffer_00096F80 *buffer;
};

// Overrides slot 3: on pass 4, fills the vertex buffer with a strip of two vertices per edge (alpha from the fades
// times the object's alpha, u along the strip) and draws it untextured.
void Object_000967E0::func_00011C80(int argument)
{
    if (argument == 4) {
        if (count > 1) {
            Vertex_00096F80 *verts;
            buffer->Lock(&verts, 0);
            for (unsigned int i = 0; i < count; i++) {
                verts[i * 2].x = edges[i].a.x;
                verts[i * 2].y = edges[i].a.y;
                verts[i * 2].z = edges[i].a.z;
                verts[i * 2].color = ((fades[i].a * alpha) >> 8) << 24;
                float u = (float)i;
                verts[i * 2].u = u;
                verts[i * 2].v = 0.0f;
                verts[i * 2 + 1].x = edges[i].b.x;
                verts[i * 2 + 1].y = edges[i].b.y;
                verts[i * 2 + 1].z = edges[i].b.z;
                verts[i * 2 + 1].color = ((fades[i].b * alpha) >> 8) << 24;
                verts[i * 2 + 1].u = u;
                verts[i * 2 + 1].v = 1.0f;
            }
            buffer->Unlock();
        }
        if (data_00251D54 != -1) {
            data_00251D54 = -1;
            data_00251D6C->slot81(0, -1);
        }
        if (data_00251D58 != -1) {
            data_00251D58 = -1;
            data_00251D6C->slot81(1, -1);
        }
        if (data_001FA1CC) {
            data_001FA1CC = 0;
            data_00251D6C->slot71(0);
        }
        data_00251D6C->slot28(0, -1);
        data_00251D6C->slot47(0x142, 0x18);
        buffer->slot09();
        buffer->slot08(0);
        buffer->Draw(count * 2 - 2);
        if (data_001FA1CC != 1) {
            data_001FA1CC = 1;
            data_00251D6C->slot71(1);
        }
    }
}
