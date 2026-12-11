void *__cdecl operator new(unsigned int size);
void *__stdcall func_0006EBB0(unsigned int size);

extern unsigned int data_0020C3AC[];

// What a bone's first word points at.
struct Buffer_00048190;

// A bone of a model file (0x80 bytes): its buffer first.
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
struct Group_00047230;
struct Out_00047230;
struct Slot_00047E10;

struct Surface_000476F0 {
    virtual void __stdcall slot0();
    virtual void __stdcall slot1();
    virtual void __stdcall slot2();
    virtual int __stdcall slot3(int format, Buffer_00048190 *buffer, int flags);
};

struct Device_0003E230 {
    virtual void __stdcall slot0();
    virtual void __stdcall slot1();
    virtual void __stdcall slot2();
    virtual void __stdcall slot3();
    virtual void __stdcall slot4(int size, int flags, Surface_000476F0 **out);
};

// The base of the tables at 0x1CA490, 0x1CA5A8, 0x1CA5CC and 0x1CAA8C.
struct Object_00047470 {
    virtual ~Object_00047470();

    void func_00047160(Group_00047160 *groups, unsigned int groupCount);
    void func_00047230(Group_00047230 *group, Out_00047230 *out);
    void func_00047D40(Bone_00047D40 *bone, Frame_000479D0 **cursor, int *index);
    void func_00047E10(Slot_00047E10 *slots, int number);
    void func_00047E60(Frame_000479D0 *frame);
    void func_00047EA0(Frame_000479D0 *frame, int *count, int *used);
    void func_0003E230(void *argument, void *source, Frame_000479D0 *frame);

    Surface_000476F0 *surface;
    Frame_000479D0 *frames;
    Frame_000479D0 *unknown_0c;
    int mode;
    int kind;
    int unknown_18;
    unsigned int frameCount;
    void *unknown_20;
    unsigned int flags;
};

// Sets the object up from a model's bones: counts them (func_00047EA0), creates the surface (+0x4) through slot 4
// of `source` and takes the kind from the bones (func_00047E10); for kinds 1 and 2 builds the single frame at +0xc
// first (kind 1 fills it through slot 3 of the surface with the format at 0x20C3AC). Then, unless flag 4 is set,
// makes one cleared frame per bone at +0x8. Clears flag 0x10.
void Object_00047470::func_0003E230(void *argument, void *source, Frame_000479D0 *frame)
{
    int count = 0;
    int used = 0;
    func_00047EA0(frame, &count, &used);
    func_00047160((Group_00047160 *)frame, count);
    ((Device_0003E230 *)source)->slot4(used, 0, &surface);
    func_00047E10((Slot_00047E10 *)frame, count);
    if (kind == 1 || kind == 2) {
        unknown_0c = (Frame_000479D0 *)operator new(0x6c);
        func_00047E60(frame);
        count--;
        int index = 0;
        func_00047D40((Bone_00047D40 *)frame + count, &unknown_0c, &index);
        if (kind == 1) {
            Frame_000479D0 *single = unknown_0c;
            Bone_00047D40 *bone = (Bone_00047D40 *)frame + count;
            Buffer_00048190 *buffer = bone->buffer;
            single->unknown_00 = surface->slot3(data_0020C3AC[unknown_18], buffer, 0x100);
            single->unknown_04 = 0;
            func_00047230((Group_00047230 *)bone, (Out_00047230 *)single);
        }
    }
    frameCount = count;
    if (frameCount > 0 && !(flags & 4)) {
        frames = (Frame_000479D0 *)operator new(count * 0x6c);
        unknown_20 = func_0006EBB0(count << 6);
        Frame_000479D0 *cursor = frames;
        int index = 0;
        func_00047D40((Bone_00047D40 *)frame, &cursor, &index);
        cursor = frames;
        for (unsigned int i = 0; i < (unsigned int)count; i++) {
            cursor->unknown_00 = 0;
            cursor->unknown_04 = 0;
            cursor->unknown_10 = 0;
            cursor->unknown_0c = 0;
            cursor++;
        }
    }
    flags &= ~0x10;
}
