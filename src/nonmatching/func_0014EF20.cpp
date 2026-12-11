/* fuzzy: 41.2 */
/* const: 0x1c0300 */
/* const: 0x1f0300 */
/* const: 0x30000 */
extern "C" void *memcpy(void *destination, const void *source, unsigned int size);
// A texture description: its data (a file for kind 0x2000000, otherwise the texels), the size (width in the low
// 16 bits, height or depth in the high 16 bits), the format word (kind in bits 24-27, layout flags, format in
// the low nibble) and the level count.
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

struct LockedRect {
    long pitch;
    void *bits;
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

long __stdcall func_0018E630(void *texture, unsigned int level, LockedRect *lock, const void *rect,
                             unsigned long flags);
long __stdcall func_0018E5D0(void *texture, unsigned int level, SurfaceDesc *desc);
long __stdcall func_001BBE7C(void *destination, unsigned long destinationFormat, unsigned long destinationPitch,
                             unsigned long width, unsigned long height, const void *source,
                             unsigned long sourceFormat, unsigned long sourcePitch, float alpha,
                             unsigned long flags);
unsigned long func_00024340(void *file, void *buffer, unsigned long size);
void *__stdcall func_0014A83E(unsigned long flags, unsigned long size);
int __stdcall func_0014A85B(void *handle);
unsigned long __fastcall func_0014E4F0(unsigned long format, unsigned long size);
unsigned long __fastcall func_0014E540(unsigned long format, unsigned long width);
long func_0014EE50(unsigned long format, unsigned long size, void *swizzled, void *linear, unsigned long depth);

// Loads level `level` of a texture described by `desc`, reading from `*cursor` and advancing it (or from the
// file `desc->data` for kind 0x2000000).
// - Kinds other than 0x3000000: locks the level of `target` (func_0018E630) and fills it: kind 0x2000000 reads
//   the file straight in (formats with bits 0x1F0300) or through a 32-byte aligned buffer and swizzles it
//   (func_0014EE50); kind 0x1000000 and formats with bits 0x30000 copy; block formats (bits 0x1C0300) go
//   through func_001BBE7C with the level's description (func_0018E5D0); the rest are swizzled. Returns 0, or
//   0x8007000E when the buffer cannot be allocated.
// - Kind 0x3000000: `target` points at a destination pointer, which is filled the same way (func_001BBE7C with
//   the format `extra`) and advanced by the level size; returns the level size.
// Retail passes `desc` in eax (custom convention from link-time code generation) and the other five on the
// stack, removed by the caller; here all six are stack parameters.
long func_0014EF20(const TextureDesc *desc, void *target, unsigned long format, unsigned int level,
                   const unsigned char **cursor, unsigned long extra)
{
    unsigned long kind = desc->format & 0xF000000;
    unsigned long flags;
    unsigned long width;
    unsigned long size;
    unsigned long pitch;

    if (kind != 0x3000000) {
        LockedRect lock;
        func_0018E630(target, level, &lock, 0, 0);
        width = desc->size >> level;
        flags = desc->format;
        size = func_0014E4F0(flags, width);
        if (kind == 0x2000000) {
            void *memory;
            unsigned char *aligned;
            if (flags & 0x1F0300) {
                func_00024340(desc->data, lock.bits, size);
                return 0;
            }
            memory = func_0014A83E(0x40, size + 0x20);
            if (!memory) {
                return 0x8007000E;
            }
            aligned = (unsigned char *)(((unsigned long)memory + 0x1F) & ~0x1F);
            func_00024340(desc->data, aligned, size);
            func_0014EE50(desc->format, desc->size >> level, lock.bits, aligned, 0);
            func_0014A85B(memory);
            return 0;
        }
        if (kind != 0x1000000) {
            if (flags & 0x1C0300) {
                SurfaceDesc surface = {0, 0, 0, 0, 0, 0, 0};
                pitch = width * 2;
                flags &= 0xF;
                if (flags == 5 || flags == 6) {
                    pitch *= 2;
                }
                func_0018E5D0(target, level, &surface);
                func_001BBE7C(lock.bits, surface.format, lock.pitch, surface.width, surface.height, *cursor, format,
                              pitch, 0.0f, surface.format == 0xE || surface.format == 0xF);
                *cursor += surface.height * pitch;
                return 0;
            }
            if (!(flags & 0x30000)) {
                func_0014EE50(flags, width, lock.bits, (void *)*cursor, 0);
                *cursor += size;
                return 0;
            }
        }
        memcpy(lock.bits, *cursor, size);
        *cursor += size;
        return 0;
    }

    unsigned char **destination = (unsigned char **)target;
    width = desc->size >> level;
    flags = desc->format;
    size = func_0014E4F0(flags, width);
    if (flags & 0x1C0300) {
        pitch = width * 2;
        if ((flags & 0xF) == 5 || (flags & 0xF) == 6) {
            pitch *= 2;
        }
        func_001BBE7C(*destination, extra, func_0014E540(flags, width), width, width, *cursor, format, pitch, 0.0f,
                      extra == 0xE || extra == 0xF);
        *cursor += width * pitch;
        *destination += size;
        return size;
    }
    if (flags & 0x30000) {
        memcpy(*destination, *cursor, size);
        *cursor += size;
        *destination += size;
        return size;
    }
    func_0014EE50(flags, width, *destination, (void *)*cursor, 0);
    *cursor += size;
    *destination += size;
    return size;
}
