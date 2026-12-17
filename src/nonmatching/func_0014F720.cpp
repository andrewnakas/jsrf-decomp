/* fuzzy: 48.7 */
// A texture file's description: its data (a file for kind 0x2000000, otherwise the texels), the size (width in
// the low 16 bits, height in the high 16 bits), the format word (kind in bits 24-27, layout flags, format in
// the low nibble) and the level count.
struct TextureDesc {
    void *data;
    unsigned long size;
    unsigned long format;
    unsigned long levels;
};

struct SurfaceDesc {
    unsigned long format;
    unsigned long type;
    unsigned long usage;
    unsigned long size;
    unsigned long multisample;
    unsigned long width;
    unsigned long height;
};

extern void **data_00264F68;
extern void **data_00264F6C;
extern unsigned long data_00264F78[0x20];

long __stdcall func_0018CBF0(unsigned long width, unsigned long height, unsigned long levels, unsigned long usage,
                             unsigned long format, unsigned long pool, void **texture);
long __stdcall func_0018CC20(unsigned long width, unsigned long height, unsigned long depth, unsigned long levels,
                             unsigned long usage, unsigned long format, unsigned long pool, void **volume);
long __stdcall func_00199A60(unsigned int adapter, unsigned long deviceType, unsigned long adapterFormat,
                             unsigned long usage, unsigned long resourceType, unsigned long checkFormat);
long __stdcall func_00199AE0(unsigned int adapter, unsigned long deviceType, unsigned long adapterFormat,
                             unsigned long renderTargetFormat, unsigned long depthStencilFormat);
long __stdcall func_0018D620(int index, unsigned long type, void **surface);
long __stdcall func_0018E730(void *surface, SurfaceDesc *desc);
long func_0014EF20(const TextureDesc *desc, void *target, unsigned long format, unsigned int level,
                   const unsigned char **cursor, unsigned long extra);
long func_0014F1E0(const TextureDesc *desc, void *volume, unsigned long format, unsigned int level,
                   const unsigned char **cursor);
long func_0014F340(unsigned long width, unsigned long height, unsigned long format, void **surface,
                   unsigned long *table);

// The Direct3D device wrapper: table 0x1E0F00 (121 slots), constructor 0x14CDB0, 0xE4 bytes.
struct Object_001E0F00 {
    virtual long __stdcall func_0014F720(unsigned long argument1, unsigned long argument2);  // slot 14

    long func_0014E730(unsigned long unused, const TextureDesc *desc, unsigned long *first, unsigned long *second);
    void func_0014F640(unsigned int index);
    void *func_00154900(unsigned int index, int second);

    unsigned long unknown_04[13];
    unsigned long value_38;
    unsigned long value_3C;

    unsigned long value3C() const
    {
        return value_3C;
    }
};

// Slot 14: creates texture `argument1` from the description at `argument2` after func_0014E730 has checked it
// and picked its two format codes, releasing what the entry held (func_0014F640) unless the description is of
// kind 0x3000000:
// - plain textures (no flag 0x8000, 0x1000 or 0x800): size x size with the level count (flag 0x400) or 1,
//   every level loaded by func_0014EF20; kind 0x3000000 instead fills the memory `argument1` points at (it
//   must not be a small index) and returns the bytes written;
// - flag 0x8000: a volume texture (depth from the high half of the size, at least 1), levels from
//   func_0014F1E0;
// - flag 0x800: an empty size x size texture in the second format code;
// - flag 0x1000: a render target in the device's format (+0x38, or func_00154900 for the format's low nibble)
//   that must match the depth format; when it is larger than the back buffer (func_0018D620,
//   func_0018E730) a depth surface (func_0014F340, format +0x3C) goes to the table at data_00264F6C.
// The texture goes to the table at data_00264F68. Returns the last result.
// Retail calls func_0014EF20, func_0014F1E0 and func_0014F340 with arguments in eax/edx/ecx (custom convention
// from link-time code generation; see those units); here they take stack parameters.
long __stdcall Object_001E0F00::func_0014F720(unsigned long argument1, unsigned long argument2)
{
    const TextureDesc *desc = (const TextureDesc *)argument2;
    unsigned long format = 0xFFFFFFFF;
    unsigned long extra = 0xFFFFFFFF;
    unsigned long kind;
    unsigned long flags;
    unsigned long levels;
    const unsigned char *cursor;
    unsigned int i;
    long result;

    result = func_0014E730(argument1, desc, &format, &extra);
    if (result < 0) {
        return result;
    }
    kind = desc->format & 0xF000000;
    if (kind != 0x3000000) {
        func_0014F640(argument1);
    }
    flags = desc->format & 0xFFFF00;
    if (!(flags & 0x9800)) {
        levels = (flags & 0x400) ? desc->levels : 1;
        if (kind != 0x3000000) {
            void *texture = 0;
            result = func_0018CBF0(desc->size, desc->size, levels, 0, format, 0, &texture);
            if (result < 0) {
                return result;
            }
            cursor = (const unsigned char *)desc->data;
            for (i = 0; i < levels; i++) {
                func_0014EF20(desc, texture, format, i, &cursor, 0xFFFFFFFF);
            }
            data_00264F68[argument1] = texture;
            return result;
        }
        if (argument1 & 0xFFFF0000) {
            unsigned char *destination = (unsigned char *)argument1;
            long total = 0;
            cursor = (const unsigned char *)desc->data;
            for (i = 0; i < levels; i++) {
                total += func_0014EF20(desc, &destination, format, i, &cursor, extra);
            }
            return total;
        }
        return 0x80070057;
    }
    if (flags & 0x8000) {
        void *volume = 0;
        unsigned long depth;
        levels = (flags & 0x400) ? desc->levels : 1;
        depth = desc->size >> 16;
        if (!depth) {
            depth = 1;
        }
        result = func_0018CC20(desc->size & 0xFFFF, desc->size & 0xFFFF, depth, levels, 0, format, 0, &volume);
        if (result < 0) {
            return result;
        }
        cursor = (const unsigned char *)desc->data;
        for (i = 0; i < levels; i++) {
            func_0014F1E0(desc, volume, format, i, &cursor);
        }
        data_00264F68[argument1] = volume;
        return result;
    }
    if (flags & 0x800) {
        void *texture = 0;
        result = func_0018CBF0(desc->size, desc->size, 1, 0, extra, 0, &texture);
        if (result < 0) {
            return result;
        }
        data_00264F68[argument1] = texture;
        return result;
    }
    if (flags & 0x1000) {
        void *target = 0;
        void *surface;
        SurfaceDesc back;
        unsigned long targetFormat = value_38;
        if (desc->format & 0xF) {
            targetFormat = (unsigned long)func_00154900(desc->format & 0xF, 1);
        }
        result = func_0018CBF0(desc->size, desc->size, 1, 1, targetFormat, 0, &target);
        if (result < 0) {
            return result;
        }
        result = func_00199A60(0, 1, value_38, 1, 3, targetFormat);
        if (result < 0) {
            return result;
        }
        surface = 0;
        func_0018D620(0, 0, &surface);
        func_0018E730(surface, &back);
        if (desc->size > back.width || desc->size > back.height) {
            void *depth;
            result = func_00199AE0(0, 1, value_38, value_38, value3C());
            if (result < 0) {
                return result;
            }
            depth = 0;
            result = func_0014F340(desc->size, desc->size, value3C(), &depth, data_00264F78);
            if (result < 0) {
                return result;
            }
            data_00264F6C[argument1] = depth;
        }
        data_00264F68[argument1] = target;
    }
    return result;
}
