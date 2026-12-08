extern "C" void *__cdecl memset(void *destination, int value, unsigned int size);

void *__cdecl func_00150EA0(unsigned int size);

struct SurfaceDesc {
    unsigned long format;
    unsigned long type;
    unsigned long usage;
    unsigned long pool;
    unsigned long size;
    unsigned long width;
    unsigned long height;
};

long __stdcall func_0018E5D0(void *texture, unsigned int level, SurfaceDesc *desc);

// The Direct3D device wrapper: table 0x1E0F00 (121 slots).
struct Object_001E0F00 {
    int func_00154930(void *resource);
    int func_00154970(void *resource);
    long func_00154EE0(void *resource);
};

extern Object_001E0F00 *data_002650D8;
extern void **data_00264F68;
extern int data_00264F70;

struct Object_001E1290 {
    virtual long __stdcall func_00152360(const void *iid, void **object);  // slot 0
    virtual unsigned long __stdcall func_0014E1F0_1();  // slot 1

    void *object;
    unsigned long value_08;
    unsigned long value_0C;
    long value_10;
    unsigned long references;
};

// Kind 2 surface wrapper (table 0x1E12B8, 0x28 bytes).
struct Object_001E12B8 : Object_001E1290 {
    long func_00152810(unsigned long argument);

    unsigned long value_18;
    long value_1C;
    unsigned long value_20;
    unsigned long value_24;
};

// Binds this object to render-target texture slot `argument`, queries its level-0 description, chooses the byte
// stride from the surface format, allocates a staging buffer when the format is not directly lockable, and
// registers the object with the device.
long Object_001E12B8::func_00152810(unsigned long argument)
{
    value_1C = argument;
    if (argument >= (unsigned long)data_00264F70 || !data_00264F68[argument])
        return 0x80070057;

    SurfaceDesc desc;
    memset(&desc, 0, sizeof(desc));
    func_0018E5D0(data_00264F68[argument], 0, &desc);

    long result = 0;
    switch (desc.format) {
    case 12:
    case 14:
    case 15:
        return 0x80004002;
    case 6:
    case 7:
    case 18:
    case 30:
        value_20 = 4;
        break;
    default:
        value_20 = 2;
        break;
    }

    void *texture = data_00264F68[value_1C];
    void *memory = 0;
    if (!data_002650D8->func_00154970((void *)desc.format)) {
        memory = func_00150EA0(desc.width * desc.height * value_20);
        if (!memory)
            result = 0x8007000E;
    }
    if (result >= 0) {
        object = memory;
        value_18 = (unsigned long)texture;
        value_08 = desc.width;
        value_0C = desc.height;
        value_10 = data_002650D8->func_00154930((void *)desc.format);
        data_002650D8->func_00154EE0(this);
    }
    return result;
}
