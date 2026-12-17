void *__cdecl operator new(unsigned int size);
void *__stdcall func_0006EBB0(unsigned int size);

// A 0x38-byte record of a bone's vertex data: packed bits at +0x20, a byte at +0x26.
struct Record_00040590 {
    char unknown_00[0x20];
    unsigned int bits;
    char unknown_24[2];
    unsigned char level;
    char unknown_27[0x11];
};

// What a bone's first word points at: its records first, its kind flags at +0x8.
struct Buffer_00048190 {
    Record_00040590 *records;
    unsigned int size;
    unsigned int kind;
};

// The two vertex layouts the surface hands out (0x38 and 0x34 bytes).
struct VertexA_00040590 {
    char unknown_00[0x30];
    float shade;
    float level;
};

struct VertexB_00040590 {
    char unknown_00[0x2c];
    float shade;
    float level;
};

// A bone of a model file (0x80 bytes): its buffer first. The other units' names for it are Group_00047160,
// Group_00047230 and, for the first of a tree, Frame_000479D0.
struct Bone_00047D40 {
    Buffer_00048190 *buffer;
    char unknown_04[0x7c];
};

// A frame of the lists at +0x8 and +0xc (0x6c bytes).
struct Frame_000479D0 {
    int unknown_00;
    int unknown_04;
    char unknown_08[4];
    int unknown_0c;
    int unknown_10;
    char unknown_14[0x58];
};

struct Group_00047160;
struct Slot_00047E10;
struct Group_00047230;
struct Out_00047230;

// What +0x4 points at: slot 3 makes a handle for a buffer, slot 6 maps it.
struct Surface_000476F0 {
    virtual void __stdcall slot0();
    virtual void __stdcall slot1();
    virtual void __stdcall slot2();
    virtual int __stdcall slot3(int kind, Buffer_00048190 *buffer, int unknown);
    virtual void __stdcall slot4();
    virtual void __stdcall slot5();
    virtual void __stdcall slot6(int handle, void **data, unsigned int *count, int flags);
};

struct Device_00048190 {
    virtual void __stdcall slot0();
    virtual void __stdcall slot1();
    virtual void __stdcall slot2();
    virtual void __stdcall slot3();
    virtual void __stdcall slot4(int size, int flags, Surface_000476F0 **out);
};

// The base of the tables at 0x1CA490, 0x1CA5A8, 0x1CA5CC and 0x1CAA8C.
struct Object_00047470 {
    virtual ~Object_00047470();
    virtual void func_00048190(void *first, void *second, Frame_000479D0 *frame);
    virtual void func_00047470(void *first, void *second, Frame_000479D0 *frame);
    virtual void func_00048390(void *first, void *second, Frame_000479D0 *frame);
    virtual void func_00047540();
    virtual void func_00047690(int value, int argument);
    virtual void func_00047820(int value);
    virtual int func_00047550();
    virtual void func_00047600(Frame_000479D0 *frame);

    void func_000476F0(int argument);
    void func_00047710(int first, int second, int third);
    void func_00047730(int argument);
    void func_00047770(int argument, int first, int second);
    void func_00047160(Group_00047160 *groups, unsigned int groupCount);
    void func_00047230(Group_00047230 *group, Out_00047230 *out);
    void func_00047410(int unused, Group_00047230 *group, Out_00047230 *out, int unknown);
    void func_00047480(int unused, Group_00047230 *group, Out_00047230 *out, int unknown);
    void func_00047D40(Bone_00047D40 *bone, Frame_000479D0 **cursor, int *index);
    void func_00047E60(Frame_000479D0 *frame);
    void func_00047EA0(Frame_000479D0 *frame, int *count, int *used);
    void func_00047E10(Slot_00047E10 *slots, int number);

    Surface_000476F0 *surface;
    Frame_000479D0 *frames;
    Frame_000479D0 *unknown_0c;
    int mode;
    int kind;
    unsigned int unknown_18;
    unsigned int frameCount;
    void *unknown_20;
    unsigned int flags;
    float unknown_28;
    int unknown_2c;
    int unknown_30;
    float unknown_34;
    float unknown_38;
    int unknown_3c;
    int unknown_40;
    int unknown_44;
    float colour[4];
    float unknown_58;
    int unknown_5c;
    int unknown_60;
    void (Object_00047470::*draw)(int argument);
    void (Object_00047470::*drawAt)(int first, int second, int third);
    void **unknown_6c;
    unsigned int unknown_70;
};

extern unsigned int data_0020C3CC[4];

// The class whose table is at 0x1CA5A8.
struct Object_00040540 : Object_00047470 {
    virtual void func_00048190(void *first, void *second, Frame_000479D0 *frame);

    void func_00040590(void *argument, Bone_00047D40 *bone, Frame_000479D0 *frame);
};

// Run by slot 1 (0x41400) for kind 1: gives the single frame a handle from slot 3 of the surface (format word +0x18
// picks in 0x20C3CC), maps it (slot 6) and sets each vertex's shade from bits 20-23 of its record (+0x5b) and its
// level from the record's byte (/255); then the frame's parts (func_00047230).
void Object_00040540::func_00040590(void *argument, Bone_00047D40 *bone, Frame_000479D0 *single)
{
    Buffer_00048190 *buffer = bone->buffer;
    int handle = surface->slot3(data_0020C3CC[unknown_18], buffer, 0x100);
    single->unknown_00 = handle;
    single->unknown_04 = 0;
    unsigned int count;
    if (unknown_18 < 2) {
        Record_00040590 *record = buffer->records;
        VertexA_00040590 *vertex;
        surface->slot6(handle, (void **)&vertex, &count, 0);
        for (unsigned int i = 0; i < count; i++, vertex++, record++) {
            vertex->shade = (float)(((record->bits >> 20) & 0xf) + 0x5b);
            vertex->level = record->level * (1.0f / 255.0f);
        }
    } else {
        Record_00040590 *record = buffer->records;
        VertexB_00040590 *vertex;
        surface->slot6(handle, (void **)&vertex, &count, 0);
        for (unsigned int i = 0; i < count; i++, vertex++, record++) {
            vertex->shade = (float)(((record->bits >> 20) & 0xf) + 0x5b);
            vertex->level = record->level * (1.0f / 255.0f);
        }
    }
    func_00047230((Group_00047230 *)bone, (Out_00047230 *)single);
}
