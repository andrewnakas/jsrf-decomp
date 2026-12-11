/* const: 0x1C0300 */
// A texture description: its data, the size (width in the low 16 bits, height or depth in the high 16 bits),
// the format word (the format index in the low four bits, the usage flags above it) and the number of mip levels.
struct TextureDesc {
    void *data;
    union {
        unsigned long size;
        struct {
            unsigned short width;
            unsigned short height;
        };
    };
    unsigned long format;
    unsigned long levels;
};

// The Direct3D device wrapper: table 0x1E0F00 (121 slots), constructor 0x14CDB0, 0xE4 bytes.
struct Object_001E0F00 {
    virtual long __stdcall func_0014E600(unsigned long desc);  // slot 116
};

// The bytes of one square level of the given width in the given format (also out of line at 0x14E4F0): the
// compressed formats take 8 or 16 bytes per 4x4 block, the others 1, 2 or 4 bytes per texel.
static inline unsigned long LevelSize(unsigned long width, unsigned long format)
{
    if (format & 0x1c0300) {
        switch (format & 0xf) {
        case 4:
        case 6:
            return (width * width >> 4) * 16;
        default:
            return (width * width >> 4) * 8;
        }
    }
    switch (format & 0xf) {
    case 5:
    case 6:
        return width * width * 4;
    case 15:
        return width * width;
    default:
        return width * width * 2;
    }
}

// The total bytes of a texture over all its mip levels (a volume texture when bit 0x8000 is set).
long __stdcall Object_001E0F00::func_0014E600(unsigned long argument)
{
    const TextureDesc *desc = (const TextureDesc *)argument;
    unsigned long format = desc->format;
    unsigned long total = 0;
    unsigned long levels = (format & 0x400) ? desc->levels : 1;
    if (format & 0x8000) {
        unsigned long width = desc->width;
        unsigned long depth = desc->height;
        for (unsigned long i = 0; i < levels; i++) {
            total += LevelSize(width, desc->format) * depth;
            depth >>= 1;
            width >>= 1;
            if (!depth)
                depth = 1;
        }
    } else {
        unsigned long width = desc->size;
        for (unsigned long i = 0; i < levels; i++) {
            total += LevelSize(width, desc->format);
            width >>= 1;
        }
    }
    return total;
}
