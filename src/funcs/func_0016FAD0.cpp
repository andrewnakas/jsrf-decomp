extern "C" void *__cdecl memset(void *destination, int value, unsigned int size);

struct Sound;
struct SoundBuffer;
struct Unknown {
    virtual void slot0();
    virtual unsigned long __stdcall slot1();
    virtual unsigned long __stdcall slot2();
};

unsigned long __stdcall func_0019E4C6(Sound *sound);
unsigned long __stdcall func_0019E4DC(Sound *sound);
unsigned long __stdcall func_0019E4F7(SoundBuffer *buffer);

struct Description {
    unsigned long size;
    unsigned long flags;
    Sound *sound;
    SoundBuffer *buffer;
    Unknown *other;
    char unknown_14[0x228];
};

#pragma pack(push, 4)
struct Item {
    Description description;
    unsigned long unknown_23c;
    __int64 unknown_240;
    char unknown_248[0xc];
};
#pragma pack(pop)

struct ItemList {
    void func_0016F860(const Item &value);

    char allocator;
    Item *first;
    Item *last;
    Item *end;
};

struct Object_001E3B90 {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual long __stdcall func_0016FAD0(void *argument);
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual long __stdcall func_0016F8F0();

    char unknown_04[8];
    Sound *sound;
    char unknown_10[0x27c];
    Description description;
    char unknown_4c8[0x1c];
    ItemList items;
};

// Initialises the sound object from a 0x23c-byte description, appends it to the playlist, and creates the buffer.
long __stdcall Object_001E3B90::func_0016FAD0(void *argument)
{
    long result;
    Description *source = (Description *)argument;
    if (source && source->size == 0x23c && (source->flags & 1) && source->sound) {
        Item item;
        memset(&item, 0, sizeof(item));
        item.description = *source;
        items.func_0016F860(item);
        description = *source;
        func_0019E4C6(description.sound);
        sound = description.sound;
        if (description.flags & 0x80000000)
            result = 0;
        else
            result = func_0016F8F0();
        if (result >= 0) {
            if ((description.flags & 0x2000) && description.buffer)
                func_0019E4F7(description.buffer);
            if ((description.flags & 0x8000) && description.other)
                description.other->slot1();
        } else if (sound) {
            func_0019E4DC(sound);
            sound = 0;
        }
    } else {
        result = 0x80070057;
    }
    return result;
}
