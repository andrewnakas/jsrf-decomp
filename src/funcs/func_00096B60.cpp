/* sym: ?func_00011C80@Object_000969E0@@UAEXH@Z = 0x00096B60 */
struct Vector3 {
    float x;
    float y;
    float z;
};

struct Vertex_00096B60 {
    Vector3 pos;
    unsigned int color;
    float u;
    float v;
};

struct Segment_000969E0 {
    Vector3 start;
    Vector3 end;
};

struct Pair_000969E0 {
    unsigned int first;
    unsigned int second;
};

struct Buffer_000969E0 {
    virtual void __stdcall slot0();
    virtual void __stdcall slot1();
    virtual void __stdcall slot2();
    virtual void __stdcall slot3();
    virtual void __stdcall slot4(Vertex_00096B60 **out, int flags);
    virtual void __stdcall slot5();
    virtual void __stdcall slot6();
    virtual void __stdcall slot7();
    virtual void __stdcall slot8(int start);
    virtual void __stdcall slot9();
    virtual void __stdcall slot10();
    virtual void __stdcall slot11();
    virtual void __stdcall slot12();
    virtual void __stdcall slot13(unsigned int count);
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
    virtual void __stdcall slot18(int material);
    virtual void __stdcall slot19();
    virtual void __stdcall slot20();
    virtual void __stdcall slot21();
    virtual void __stdcall slot22();
    virtual void __stdcall slot23();
    virtual void __stdcall slot24();
    virtual void __stdcall slot25();
    virtual void __stdcall slot26();
    virtual void __stdcall slot27();
    virtual void __stdcall slot28(int stage, int value);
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
    virtual void __stdcall slot47(int fvf, int stride);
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
    virtual void __stdcall slot71(int state);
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

struct Node {
    virtual ~Node();
    virtual void func_00011C90();
    virtual void func_00011C90_1();
    virtual void func_00011C80(int argument);

    char unknown_04[0x3c];
};

struct Object_000969E0 : Node {
    virtual void func_00011C80(int argument);

    char unknown_40[0x34];
    Buffer_000969E0 *buffers[2];
    Segment_000969E0 segments[2][120];
    Pair_000969E0 pairs[2][120];
    unsigned int counts[2];
};

// Slot 3 of Object_000969E0: in pass 4, fills the two dynamic vertex buffers from segments/pairs,
// selects material 7 via device slot 18, and renders each ribbon strip.
void Object_000969E0::func_00011C80(int argument)
{
    if (argument != 4) {
        return;
    }
    for (int i = 0; i < 2; i++) {
        if (counts[i] > 1) {
            Vertex_00096B60 *verts;
            buffers[i]->slot4(&verts, 0);
            for (unsigned int j = 0; j < counts[i]; j++) {
                verts[j * 2].pos.x = segments[i][j].start.x;
                verts[j * 2].pos.y = segments[i][j].start.y;
                verts[j * 2].pos.z = segments[i][j].start.z;
                verts[j * 2].color = pairs[i][j].first << 24;
                verts[j * 2].u = (float)j;
                verts[j * 2].v = 0.0f;
                verts[j * 2 + 1].pos.x = segments[i][j].end.x;
                verts[j * 2 + 1].pos.y = segments[i][j].end.y;
                verts[j * 2 + 1].pos.z = segments[i][j].end.z;
                verts[j * 2 + 1].color = pairs[i][j].second << 24;
                verts[j * 2 + 1].u = (float)j;
                verts[j * 2 + 1].v = 1.0f;
            }
            buffers[i]->slot5();
        }
    }
    if (data_00251D54 != -1) {
        data_00251D54 = -1;
        data_00251D6C->slot81(0, -1);
    }
    if (data_00251D58 != -1) {
        data_00251D58 = -1;
        data_00251D6C->slot81(1, -1);
    }
    if (data_001FA1CC != 0) {
        data_001FA1CC = 0;
        data_00251D6C->slot71(0);
    }
    data_00251D6C->slot28(0, -1);
    data_00251D6C->slot47(0x142, 0x18);
    data_00251D6C->slot18(7);
    for (int i = 0; i < 2; i++) {
        if (counts[i] > 1) {
            buffers[i]->slot9();
            buffers[i]->slot8(0);
            buffers[i]->slot13(counts[i] * 2 - 2);
        }
    }
    if (data_001FA1CC != 1) {
        data_001FA1CC = 1;
        data_00251D6C->slot71(1);
    }
}
