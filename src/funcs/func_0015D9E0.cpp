extern "C" void *memcpy(void *destination, const void *source, unsigned int size);

long __fastcall func_0015D3F0(unsigned long format);
void *__cdecl func_00150EA0(unsigned int size);
unsigned long __cdecl func_00159140(void *first, unsigned long second, unsigned long third);

struct Format {
    const void *pixels;
    unsigned long pitch;
    unsigned long format;
    unsigned long rows;
    const void *palette;
    unsigned long paletteSize;
    unsigned long value_18;
};

struct Image {
    virtual long __stdcall slot0();
    virtual unsigned long __stdcall slot1();
    virtual unsigned long __stdcall slot2();
    virtual unsigned long __stdcall func_0C(unsigned long kind);
    virtual long __stdcall slot4(void **bits, unsigned long flags);
    virtual void __stdcall slot5();
    virtual long __stdcall slot6(void **entries, unsigned long flags);
    virtual void __stdcall slot7();
};

struct Slot {
    Image *image;
    void *memory;
    unsigned long format;
    unsigned long size;
    unsigned long value_10;
    unsigned long usage;
    unsigned long unknown_18[2];
};

struct Object_001E1640;

long __stdcall func_0015D450(Object_001E1640 *object, void *destination, unsigned long format, const Format *picture,
                             unsigned long color, float scale);

struct Object_001E1640 {
    virtual long __stdcall func_00159B70(const void *iid, void **object);
    virtual void __stdcall slot1();
    virtual void __stdcall slot2();
    virtual void __stdcall slot3();
    virtual Slot *__stdcall func_0015D9E0(unsigned long argument1, float argument2, unsigned long argument3,
                                         unsigned long argument4);

    long func_0015D950(const Format *format, unsigned long second, unsigned long third, unsigned long fourth,
                       unsigned long fifth);

    Slot *slots;
    unsigned int count;
    int value_0C;
    int value_10;

    // FAKEMATCH: `held` is a volatile copy of the free slot, stored in the found path only. Retail spills the slot
    // between the null test and its branch (`test eax, eax; mov [esp + 0x1c], eax; je` at 0x15DA3E..0x15DA44) and
    // reloads it for the tail stores (`mov eax, [esp + 0x1c]` at 0x15DBCD); the honest pointer stays in a register
    // and stores the tail in another order. The not-found path keeps its own `return 0` epilogue (0x15DA2D).
    // __forceinline because with the out parameter VC7 stops inlining the helper (retail has the loop inline).
    __forceinline Slot *FreeSlot(Slot *volatile *held)
    {
        for (unsigned int i = 0; i < count; i++) {
            if (!slots[i].image) {
                *held = &slots[i];
                return &slots[i];
            }
        }
        return 0;
    }
};

Slot *__stdcall Object_001E1640::func_0015D9E0(unsigned long argument1, float argument2,
                                              unsigned long argument3, unsigned long argument4)
{
    const Format *picture = (const Format *)argument3;
    if (!picture)
        goto none;
    unsigned long format = picture->format;
    if (func_0015D3F0(format) < 0)
        goto none;
    // FAKEMATCH: volatile slot copy (see FreeSlot): retail's spill at 0x15DA40, reload at 0x15DBCD.
    Slot *volatile held;
    Slot *slot = FreeSlot(&held);
    if (!slot)
        goto none;

    unsigned long flags = argument4;
    unsigned long usage = 0;
    if (flags & 0x100)
        usage = 0x100;
    if (flags & 0xc) {
        format = 0x42;
    } else {
        switch (format & 0xe) {
        case 6:
            format = 0x46;
            break;
        case 8:
            format = 0x1048;
            break;
        default:
            format = 0x42;
            break;
        }
    }

    Image *image = 0;
    if (func_0015D950(picture, format, usage, flags, (unsigned long)&image) < 0)
        goto none;

    void *bits = 0;
    long result = image->slot4(&bits, 0);
    if (result >= 0) {
        if (picture->pixels)
            result = func_0015D450(this, bits, format, picture, argument1, argument2);
        image->slot5();
        if (result >= 0 && picture->paletteSize) {
            result = image->slot6(&bits, 0);
            if (result >= 0) {
                if (picture->palette)
                    memcpy(bits, picture->palette, picture->paletteSize * 2);
                image->slot7();
            }
        }
    }

    unsigned long size = 0;
    void *memory = 0;
    if (result >= 0) {
        if (flags & 0xe) {
            size = image->func_0C(2);
            if (flags & 4) {
                size += 8;
                format = 0x1048;
            } else if (flags & 8) {
                size += 4;
                format = 0x1046;
            }
            memory = func_00150EA0(picture->pitch * size);
            if (!memory)
                goto failed;
            if (picture->pixels)
                func_0015D450(this, memory, format, picture, 0, argument2);
            func_00159140(memory, picture->pitch * size, 2);
        }
        // FAKEMATCH: the tail goes through the volatile copy, as retail reloads [esp + 0x1c] at 0x15DBCD.
        Slot *out = held;
        out->image = image;
        out->memory = memory;
        out->format = format;
        out->size = size;
        out->value_10 = picture->value_18;
        out->usage = usage;
        return out;
    }
failed:
    while (image->slot2())
        ;
none:
    return 0;
}
