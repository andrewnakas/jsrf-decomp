/* fuzzy: 32.5 */
/* const: 0x1f0300 */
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

struct LockedBox {
    long rowPitch;
    long slicePitch;
    void *bits;
};

long __stdcall func_0018E660(void *volume, unsigned int level, LockedBox *lock, const void *box, unsigned long flags);
int __stdcall func_00145F8B(void *file, void *buffer, unsigned long size, unsigned long *done, void *overlapped);
unsigned long func_00024340(void *file, void *buffer, unsigned long size);
void *__stdcall func_0014A83E(unsigned long flags, unsigned long size);
int __stdcall func_0014A85B(void *handle);
unsigned long __fastcall func_0014E4F0(unsigned long format, unsigned long size);
long func_0014EE50(unsigned long format, unsigned long size, void *swizzled, void *linear, unsigned long depth);

// Loads level `level` of the volume texture `volume` described by `desc`: locks it (func_0018E660) and fills
// width x width x depth texels (the width from the low and the depth from the high 16 bits of the size, both
// halved per level, the depth at least 1). Kind bit 0x2000000 reads the file `desc->data` straight in
// (formats with bits 0x1F0300, func_00145F8B) or through a 32-byte aligned buffer and swizzles it; kind bit
// 0x1000000 and formats with bits 0x1F0300 copy from `*cursor`; the rest are swizzled from `*cursor`
// (func_0014EE50). `*cursor` advances past what was read from it. Returns 0, or 0x8007000E when the buffer
// cannot be allocated. `format` is not used.
// Retail passes `desc` in eax and `volume` in edx (custom convention from link-time code generation) and the
// other three on the stack, removed by the caller; here all five are stack parameters.
long func_0014F1E0(const TextureDesc *desc, void *volume, unsigned long format, unsigned int level,
                   const unsigned char **cursor)
{
    unsigned long kind = desc->format & 0xF000000;
    LockedBox lock;
    unsigned long depth;
    unsigned long width;
    unsigned long size;

    func_0018E660(volume, level, &lock, 0, 0);
    depth = (desc->size >> 16) >> level;
    width = (desc->size & 0xFFFF) >> level;
    if (!depth) {
        depth = 1;
    }
    size = func_0014E4F0(desc->format, width) * depth;
    if (kind & 0x2000000) {
        void *memory;
        unsigned char *aligned;
        if (desc->format & 0x1F0300) {
            unsigned long done = 0;
            func_00145F8B(desc->data, lock.bits, size, &done, 0);
            return 0;
        }
        memory = func_0014A83E(0x40, size + 0x20);
        if (!memory) {
            return 0x8007000E;
        }
        aligned = (unsigned char *)(((unsigned long)memory + 0x1F) & ~0x1F);
        func_00024340(desc->data, aligned, size);
        func_0014EE50(desc->format, width, lock.bits, aligned, depth);
        func_0014A85B(memory);
        return 0;
    }
    if ((kind & 0x1000000) || (desc->format & 0x1F0300)) {
        memcpy(lock.bits, *cursor, size);
    } else {
        func_0014EE50(desc->format, width, lock.bits, (void *)*cursor, depth);
    }
    *cursor += size;
    return 0;
}
