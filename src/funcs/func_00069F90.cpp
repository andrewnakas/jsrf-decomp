/* sym: ?func_00048190@Object_00069F00@@UAEXPAX0PAUFrame_000479D0@@@Z = 0x00069F90 */
struct Matrix_001BA950 {
    float m[4][4];
};

struct Quad_00047D40 {
    float x;
    float y;
    float z;
    float w;
};

struct Frame_000479D0 {
    int unknown_00;
    int unknown_04;
    int index;
    int unknown_0c;
    int unknown_10;
    Matrix_001BA950 matrix;
    Quad_00047D40 quad;
    Frame_000479D0 *child;
    Frame_000479D0 *next;
};

struct Bone_00047D40 {
    char unknown_00[0x10];
    Quad_00047D40 quad;
    Matrix_001BA950 matrix;
    Bone_00047D40 *child;
    Bone_00047D40 *next;
};

struct Item_00047E10 {
    char unknown_00[8];
    unsigned int flags;
};

struct Slot_00047E10 {
    Item_00047E10 *item;
    char unknown_04[0x7c];
};

struct Surface_00069F90 {
    virtual void __stdcall slot00();
    virtual void __stdcall slot01();
    virtual void __stdcall slot02();
    virtual int __stdcall slot03(void *item);
};

struct Source_00069F90 {
    virtual void __stdcall slot00();
    virtual void __stdcall slot01();
    virtual void __stdcall slot02();
    virtual void __stdcall slot03();
    virtual void __stdcall slot04(int count, int mode, Surface_00069F90 **out);
    virtual void __stdcall slot05();
    virtual void __stdcall slot06();
    virtual void __stdcall slot07();
    virtual void __stdcall slot08(int count, int mode, Surface_00069F90 **out);
};

struct Object_00047470 {
    virtual ~Object_00047470();
    virtual void func_00048190(void *argument, void *source, Frame_000479D0 *frame);

    Surface_00069F90 *surface;
    Frame_000479D0 *frames;
    Frame_000479D0 *others;
    int unknown_10;
    int unknown_14;
    int unknown_18;
    int count;
    int unknown_20;
    unsigned int flags;

    void func_00047D40(Bone_00047D40 *bone, Frame_000479D0 **cursor, int *index);
    void func_00047E10(Slot_00047E10 *slots, int number);
    void func_00047E60(Frame_000479D0 *frame);
    void func_00047EA0(Frame_000479D0 *frame, int *count, int *used);
};

struct Part;

struct Object_00069F00 : Object_00047470 {
    virtual void func_00048190(void *argument, void *source, Frame_000479D0 *frame);

    void func_00069A70(void *argument, Part *frame, Frame_000479D0 *out);
    __forceinline void initFrame(Frame_000479D0 *out, Slot_00047E10 *slot)
    {
        if (slot->item) {
            out->unknown_00 = surface->slot03(slot->item);
            out->unknown_04 = 0;
            out->unknown_0c = 0;
            out->unknown_10 = 0;
        } else {
            out->unknown_00 = 0;
        }
    }
};

// Slot 1 of Object_00069F00: counts and prepares bone frames, builds a single combined frame when flag 2
// is set (func_00069A70), otherwise allocates per-bone frames and populates each through surface->slot03.
void Object_00069F00::func_00048190(void *argument, void *source, Frame_000479D0 *frame)
{
    int total = 0;
    int used = 0;
    func_00047EA0(frame, &total, &used);
    func_00047E10((Slot_00047E10 *)frame, total);
    if (unknown_14 == 1 || unknown_14 == 2) {
        func_00047E60(frame);
        total--;
        used--;
    }
    count = total;
    if ((unsigned int)total > 0) {
        if (flags & 2) {
            ((Source_00069F90 *)source)->slot04(used, 0, &surface);
            others = new Frame_000479D0;
            func_00069A70(argument, (Part *)frame, others);
            others->child = 0;
            others->next = 0;
        } else {
            ((Source_00069F90 *)source)->slot08(used, 1, &surface);
            frames = new Frame_000479D0[total];
        Frame_000479D0 *cursor = frames;
        int index = 0;
            func_00047D40((Bone_00047D40 *)frame, &cursor, &index);
            func_00047E10((Slot_00047E10 *)frame, total);
            cursor = frames;
            for (unsigned int i = 0; i < (unsigned int)total; i++) {
                initFrame(cursor, (Slot_00047E10 *)frame);
                cursor->unknown_04 = 0;
                cursor++;
                frame = (Frame_000479D0 *)((Slot_00047E10 *)frame + 1);
            }
        }
    }
}
