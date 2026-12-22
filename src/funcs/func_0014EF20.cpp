/* sym: ??0Swizzle@@QAE@KKK@Z = 0x0014EA40 */
/* const: 0x1c0300 */
/* const: 0x1f0300 */
/* const: 0x30000 */
// The texture loader family: func_0014F720 (slot 14 of the device wrapper, called only through its table) and the
// six functions it reaches, written as static functions: func_0014EF20, func_0014F1E0 and func_0014F340 (called
// only by func_0014F720), func_0014EE50 and func_0014E4F0 (called only by func_0014EF20 and func_0014F1E0) and
// func_0014E540 (called only by func_0014EF20). Retail passes some of their arguments in registers (custom
// convention); with every caller in view the compiler picks a static function's registers itself (MATCHING_GUIDE,
// "Functions with a `conv` entry"). All seven functions compile to retail's bytes from this one source.
// Parameter orders: the order of a static callee's parameters changes the registers its callers pick while the
// callee's own code stays the same. func_0014EE50 is (swizzled, linear, size, format, depth) and func_0014E540
// (width, format); both are static with every caller in this unit, so the order is not observable outside it.
extern "C" void *memcpy(void *destination, const void *source, unsigned int size);
extern "C" void *memset(void *destination, int value, unsigned int size);
void *operator new(unsigned int size);
void operator delete(void *memory);

// A texture file's description: its data (a file for kind 0x2000000, otherwise the texels), the size (width in
// the low 16 bits, height or depth in the high 16 bits), the format word (kind in bits 24-27, layout flags,
// format in the low nibble) and the level count.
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

struct LockedBox {
    long rowPitch;
    long slicePitch;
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

struct Slot_0014E580 {
    void *object;
    unsigned long unknown_04;
    unsigned long unknown_08;
    unsigned long references;
};

struct Resource;

struct Tile_0014F340 {
    unsigned long words[6];
};

// A 0x24-byte description that its constructor (0x14EA40) fills from a width, a height and a depth.
struct Swizzle {
    char unknown_00[0x24];

    Swizzle(unsigned long width, unsigned long height, unsigned long depth);
};

extern void **data_00264F68;
extern void **data_00264F6C;
extern unsigned long data_00264F78[0x20];

long __stdcall func_0014EAC0(Swizzle *swizzle, void *swizzled, void *linear, unsigned long bits);
long __stdcall func_0014EC20(Swizzle *swizzle, void *swizzled, void *linear, unsigned long bits);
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
long __stdcall func_0018E660(void *volume, unsigned int level, LockedBox *lock, const void *box, unsigned long flags);
int __stdcall func_00145F8B(void *file, void *buffer, unsigned long size, unsigned long *done, void *overlapped);
long __stdcall func_0018D620(int index, unsigned long type, void **surface);
unsigned long __stdcall func_00192990(void *object);
long __stdcall func_0018E730(void *surface, SurfaceDesc *desc);
void __stdcall func_001BBCA5(unsigned long width, unsigned long height, unsigned long format, void *surface,
                             void *data, unsigned long pitch);
void *__stdcall func_00199B40(unsigned long size, unsigned long protect);
void __stdcall func_001929E0(Resource *resource, void *data);
long __stdcall func_0018CE80(unsigned long index, unsigned long *out);
long __stdcall func_0018E160(unsigned long index, void *object);
void __stdcall func_00199B60(void *memory);
long __stdcall func_0018CBF0(unsigned long width, unsigned long height, unsigned long levels, unsigned long usage,
                             unsigned long format, unsigned long pool, void **texture);
long __stdcall func_0018CC20(unsigned long width, unsigned long height, unsigned long depth, unsigned long levels,
                             unsigned long usage, unsigned long format, unsigned long pool, void **volume);
long __stdcall func_00199A60(unsigned int adapter, unsigned long deviceType, unsigned long adapterFormat,
                             unsigned long usage, unsigned long resourceType, unsigned long checkFormat);
long __stdcall func_00199AE0(unsigned int adapter, unsigned long deviceType, unsigned long adapterFormat,
                             unsigned long renderTargetFormat, unsigned long depthStencilFormat);

// The Direct3D device wrapper: table 0x1E0F00 (121 slots), constructor 0x14CDB0, 0xE4 bytes.
struct Object_001E0F00 {
    virtual long __stdcall func_0014F720(unsigned long argument1, unsigned long argument2);  // slot 14

    long func_0014E730(unsigned long unused, const TextureDesc *desc, unsigned long *first, unsigned long *second);
    void func_0014F640(unsigned int index);
    void *func_00154900(unsigned int index, int second);

    unsigned long unknown_04[13];
    unsigned long value_38;
    unsigned long value_3C;
};

// The byte size of a square `size` x `size` image in texture format `format`: block-compressed formats
// (any of bits 0x1C0300) take 8 bytes per 4x4 block, 16 when (format & 0xF) is 4 or 6; the others take
// 2 bytes per pixel, 4 when (format & 0xF) is 5 or 6, 1 when it is 15.
// Retail passes `format` in ecx and `size` in eax; compiled here as a static function it gets the same registers.
// With the parameter order (size, format) func_0014F1E0 loads ecx before eax for the call, as retail does (0x14F22A).
static unsigned long func_0014E4F0(unsigned long size, unsigned long format)
{
    if (format & 0x1C0300) {
        switch (format & 0xF) {
        case 4:
        case 6:
            return size * size / 16 * 16;
        }
        return size * size / 16 * 8;
    }
    switch (format & 0xF) {
    case 5:
    case 6:
        return size * size * 4;
    case 15:
        return size * size;
    }
    return size * size * 2;
}

// The byte size of a row of `width` pixels in texture format `format`: block-compressed formats (any of
// bits 0x1C0300) take 8 bytes per 4-pixel block, 16 when (format & 0xF) is 4 or 6; the others take 2 bytes
// per pixel, 4 when (format & 0xF) is 5 or 6, 1 when it is 15.
// Retail passes `format` in ecx and `width` in eax; compiled here as a static function it gets the same registers.
static unsigned long func_0014E540(unsigned long width, unsigned long format)
{
    if (format & 0x1C0300) {
        switch (format & 0xF) {
        case 4:
        case 6:
            return width / 4 * 16;
        }
        return width / 4 * 8;
    }
    switch (format & 0xF) {
    case 5:
    case 6:
        return width * 4;
    case 15:
        return width;
    }
    return width * 2;
}

// Converts a `size` x `size` image of texture format `format` between `swizzled` and `linear` with a
// size x size x 1 description (func_0014EAC0), or, when bit 0x8000 of the format is set, with a
// size x size x `depth` description (func_0014EC20). The bits per pixel come from (format & 0xF): 32 for 5
// and 6, 8 for 15, 16 otherwise.
// Retail passes `format` in ecx, `size` in eax, `swizzled` in ebx and `linear` in edi and only `depth` on the
// stack, removed by the caller; compiled here as a static function it gets the same registers. Retail returns
// whatever the callee left in eax.
// Each case of the format switch has its own call and return: retail repeats the whole call and epilogue
// per case in both halves (VC7 still merges the three calls of the last switch, which ends the function).
static long func_0014EE50(void *swizzled, void *linear, unsigned long size, unsigned long format, unsigned long depth)
{
    if (!(format & 0x8000)) {
        Swizzle swizzle(size, size, 1);
        switch (format & 0xF) {
        case 5:
        case 6:
            return func_0014EAC0(&swizzle, swizzled, linear, 0x20);
        case 15:
            return func_0014EAC0(&swizzle, swizzled, linear, 8);
        default:
            return func_0014EAC0(&swizzle, swizzled, linear, 0x10);
        }
    } else {
        Swizzle swizzle(size, size, depth);
        switch (format & 0xF) {
        case 5:
        case 6:
            return func_0014EC20(&swizzle, swizzled, linear, 0x20);
        case 15:
            return func_0014EC20(&swizzle, swizzled, linear, 8);
        default:
            return func_0014EC20(&swizzle, swizzled, linear, 0x10);
        }
    }
}

// Loads level `level` of a texture described by `desc`, reading from `*cursor` and advancing it (or from the
// file `desc->data` for kind 0x2000000).
// - Kinds other than 0x3000000: locks the level of `target` (func_0018E630) and fills it: kind 0x2000000 reads
//   the file straight in (formats with bits 0x1F0300) or through a 32-byte aligned buffer and swizzles it
//   (func_0014EE50); kind 0x1000000 and formats with bits 0x30000 copy; block formats (bits 0x1C0300) go
//   through func_001BBE7C with the level's description (func_0018E5D0); the rest are swizzled. Returns 0, or
//   0x8007000E when the buffer cannot be allocated.
// - Kind 0x3000000: `target` points at a destination pointer, which is filled the same way (func_001BBE7C with
//   the format `extra`) and advanced by the level size; returns the level size.
// Retail passes `desc` in eax and the other five on the stack, removed by the caller; compiled here as a
// static function it gets the same registers (with the conversion flag computed as in the other block branch;
// the inline `extra == 0xE || extra == 0xF` argument gave `extra` a register too). The kind 0x3000000 branch
// reads the width, format and level size into locals of its own (w, f, n): retail keeps that width in esi and
// `extra`, then the destination pointer, in edi (0x14F0F8-0x14F170); shared with the other branch's locals they
// went to ebx/edi/ecx. The block-compressed arm has no `return` of its own and the swizzle arm sits in the `else`
// with it, so both reach the one `return n` (the copy arm keeps its own): with three returns VC7 kept the level size
// in ebx; with this shape it spills it to [esp+0x10] and reloads it at 0x14F167 and 0x14F1C5, as retail does.
static long func_0014EF20(const TextureDesc *desc, void *target, unsigned long format, unsigned int level,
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
        flags = desc->format;
        width = desc->size >> level;
        size = func_0014E4F0(width, flags);
        if (kind == 0x2000000) {
            if (flags & 0x1F0300) {
                func_00024340(desc->data, lock.bits, size);
                return 0;
            }
            void *memory = func_0014A83E(0x40, size + 0x20);
            if (memory) {
                unsigned char *aligned = (unsigned char *)(((unsigned long)memory + 0x1F) & ~0x1F);
                func_00024340(desc->data, aligned, size);
                func_0014EE50(lock.bits, aligned, desc->size >> level, desc->format, 0);
                func_0014A85B(memory);
                return 0;
            }
            return 0x8007000E;
        } else if (kind == 0x1000000) {
            memcpy(lock.bits, *cursor, size);
            *cursor += size;
            return 0;
        } else if (flags & 0x1C0300) {
            pitch = width * 2;
            flags &= 0xF;
            if (flags == 5 || flags == 6) {
                pitch <<= 1;
            }
            SurfaceDesc surface;
            memset(&surface, 0, sizeof(surface));
            func_0018E5D0(target, level, &surface);
            int conversion = 0;
            if (surface.format == 0xE || surface.format == 0xF) {
                conversion = 1;
            }
            func_001BBE7C(lock.bits, surface.format, lock.pitch, surface.width, surface.height, *cursor, format,
                          pitch, 0.0f, conversion);
            *cursor += surface.height * pitch;
            return 0;
        } else if (flags & 0x30000) {
            memcpy(lock.bits, *cursor, size);
            *cursor += size;
            return 0;
        } else {
            func_0014EE50(lock.bits, (void *)*cursor, width, flags, 0);
            *cursor += size;
            return 0;
        }
    }

    unsigned char **destination = (unsigned char **)target;
    unsigned long w = desc->size >> level;
    unsigned long f = desc->format;
    unsigned long n = func_0014E4F0(w, f);
    if (f & 0x1C0300) {
        pitch = w * 2;
        if ((f & 0xF) == 5 || (f & 0xF) == 6) {
            pitch <<= 1;
        }
        int conversion = 0;
        if (extra == 0xE || extra == 0xF) {
            conversion = 1;
        }
        func_001BBE7C(*destination, extra, func_0014E540(w, f), w, w, *cursor, format, pitch, 0.0f,
                      conversion);
        *cursor += w * pitch;
        *destination += n;
    } else {
        if (f & 0x30000) {
            memcpy(*destination, *cursor, n);
            *cursor += n;
            *destination += n;
            return n;
        }
        func_0014EE50(*destination, (void *)*cursor, w, f, 0);
        *cursor += n;
        *destination += n;
    }
    return n;
}

// Loads level `level` of the volume texture `volume` described by `desc`: locks it (func_0018E660) and fills
// width x width x depth texels (the width from the low and the depth from the high 16 bits of the size, both
// halved per level, the depth at least 1). Kind bit 0x2000000 reads the file `desc->data` straight in
// (formats with bits 0x1F0300, func_00145F8B) or through a 32-byte aligned buffer and swizzles it; kind bit
// 0x1000000 and formats with bits 0x1F0300 copy from `*cursor`; the rest are swizzled from `*cursor`
// (func_0014EE50). `*cursor` advances past what was read from it. Returns 0, or 0x8007000E when the buffer
// cannot be allocated. `format` is not used.
// Retail passes `desc` in eax and `volume` in edx and the other three on the stack, removed by the caller;
// compiled here as a static function it gets the same registers.
// Shape from retail: the kind (bits 24-27, stored to [esp+0x10] at 0x14F1F9) is masked once; the width is read
// before the depth; the level size comes from one func_0014E4F0 call before the kind test (0x14F22E, times the
// depth into ebp); the three copy/swizzle arms share one `*cursor += size` (retail 0x14F2F5 and the jumps into it).
// `memory` belongs to the kind 0x2000000 block and `done` to the arm that reads straight in; retail keeps `memory` at
// [esp+0x14] and `done`, `aligned` and the kind at [esp+0x10].
static long func_0014F1E0(const TextureDesc *desc, void *volume, unsigned long format, unsigned int level,
                   const unsigned char **cursor)
{
    unsigned long kind = desc->format & 0xF000000;
    LockedBox lock;
    func_0018E660(volume, level, &lock, 0, 0);
    // FAKEMATCH: the one-pass loop (every path returns inside it) keeps `level` live to the end of the function, so
    // the compiler does not give its argument slot to `done`. Retail puts `done` in the local slot [esp+0x10] (0x14F257,
    // 0x14F25F) and never reuses the argument slots; without the loop `done` goes to [esp+0x2C].
    for (int once = 0; once < 1; once++) {
        unsigned long width = (desc->size & 0xFFFF) >> level;
        unsigned long depth = desc->height >> level;
        if (!depth) {
            depth = 1;
        }
        unsigned long size = func_0014E4F0(width, desc->format) * depth;
        if (kind & 0x2000000) {
            void *memory;
            if (desc->format & 0x1F0300) {
                unsigned long done = 0;
                func_00145F8B(desc->data, lock.bits, size, &done, 0);
                return 0;
            }
            memory = func_0014A83E(0x40, size + 0x20);
            if (memory) {
                unsigned char *aligned = (unsigned char *)(((unsigned long)memory + 0x1F) & ~0x1F);
                func_00024340(desc->data, aligned, size);
                func_0014EE50(lock.bits, aligned, width, desc->format, depth);
                func_0014A85B(memory);
                return 0;
            }
            return 0x8007000E;
        }
        if (kind & 0x1000000) {
            memcpy(lock.bits, *cursor, size);
        } else if (desc->format & 0x1F0300) {
            memcpy(lock.bits, *cursor, size);
        } else {
            func_0014EE50(lock.bits, (void *)*cursor, width, desc->format, depth);
        }
        *cursor += size;
        return 0;
    }
    return 0;
}

// Gives `*surface` a depth surface of `width` x `height` in `format`, sharing one already in the slot table
// at `table` (slots 2 to 7 with that size and format; its reference count goes up) or making one: a 0x18-byte
// header (operator new, func_001BBCA5) over 2 (format 0x30) or 4 bytes per pixel of memory (func_00199B40,
// flag 0x4000), registered with func_001929E0, placed in the first free tile slot 2 to 7 (func_0018CE80) after
// the highest tile in use and recorded in the table with one reference. The tile is compressed (bit 31 clear)
// when the back buffer (func_0018D620 index 0) is twice the size of the front buffer (index -1) both ways.
// Returns 0, 0x8007000E (`*surface` 0) when the memory cannot be allocated, or 0x80004005 (`*surface` 0, the
// header and memory freed) when no tile slot is free.
// Retail passes `height` in eax and `width` in ecx and the other three on the stack, removed by the caller;
// compiled here as a static function it gets the same registers.
static __forceinline unsigned long findFreeTile()
{
    for (unsigned long index = 2; index < 8; index++) {
        Tile_0014F340 tile;
        memset(&tile, 0, sizeof(tile));
        func_0018CE80(index, tile.words);
        if (!tile.words[1]) {
            return index;
        }
    }
    return 0;
}

static long func_0014F340(unsigned long width, unsigned long height, unsigned long format, void **surface,
                   unsigned long *table)
{
    unsigned long supersampled = 0;
    void *back = 0;
    Slot_0014E580 *slots = (Slot_0014E580 *)table;
    func_0018D620(0, 0, &back);
    if (back) {
        func_00192990(back);
        void *front = 0;
        func_0018D620(-1, 0, &front);
        if (front) {
            SurfaceDesc backDesc;
            SurfaceDesc frontDesc;
            func_00192990(front);
            func_0018E730(back, &backDesc);
            func_0018E730(front, &frontDesc);
            if (backDesc.width == frontDesc.width * 2 && backDesc.height == frontDesc.height * 2) {
                supersampled = 1;
            }
        }
    }
    for (unsigned long i = 2; i < 8; i++) {
        if (slots[i].unknown_04 == width && slots[i].unknown_04 == height && slots[i].unknown_08 == format) {
            *surface = slots[i].object;
            slots[i].references++;
            return 0;
        }
    }
    void *object = operator new(0x18);
    func_001BBCA5(width, height, format, object, 0, 0);
    void *memory = func_00199B40((format != 0x30 ? 4 : 2) * width * height, 0x4000);
    if (memory) {
        func_001929E0((Resource *)object, memory);
        *surface = object;
        unsigned long index = findFreeTile();
        if (index) {
            func_0018E160(index, 0);
            SurfaceDesc desc;
            memset(&desc, 0, sizeof(desc));
            func_0018E730(object, &desc);
            Tile_0014F340 highest;
            memset(&highest, 0, sizeof(highest));
            func_0018CE80(1, highest.words);
            for (unsigned long i = 2; i < 8; i++) {
                Tile_0014F340 tile;
                memset(&tile, 0, sizeof(tile));
                func_0018CE80(i, tile.words);
                if (tile.words[1] && tile.words[4] > highest.words[4]) {
                    highest = tile;
                }
            }
            Tile_0014F340 created;
            memset(&created, 0, sizeof(created));
            created.words[0] = (format == 0x30 ? 0 : 0x4000000) | 0x80000001;
            if (supersampled) {
                created.words[0] &= 0x7FFFFFFF;
            }
            created.words[3] = desc.size / desc.height;
            created.words[1] = (unsigned long)memory;
            created.words[2] = desc.size;
            created.words[4] = ((highest.words[2] >> 6) + highest.words[4] + 0xFF) & 0xFFFFFF00;
            created.words[5] = 0;
            func_0018E160(index, &created);
            slots[index].unknown_08 = format;
            slots[index].object = object;
            slots[index].unknown_04 = desc.width;
            slots[index].references = 1;
            return 0;
        }
        func_00199B60(memory);
        operator delete(object);
        *surface = 0;
        return 0x80004005;
    }
    *surface = 0;
    return 0x8007000E;
}

// Slot 14: creates texture `index` from the description `desc` after func_0014E730 has checked it
// and picked its two format codes, releasing what the entry held (func_0014F640) unless the description is of
// kind 0x3000000:
// - plain textures (no flag 0x8000, 0x1000 or 0x800): size x size with the level count (flag 0x400) or 1,
//   every level loaded by func_0014EF20; kind 0x3000000 instead fills the memory `index` points at (it
//   must not be a small index) and returns the bytes written;
// - flag 0x8000: a volume texture (depth from the high half of the size, at least 1), levels from
//   func_0014F1E0;
// - flag 0x800: an empty size x size texture in the second format code;
// - flag 0x1000: a render target in the device's format (+0x38, or func_00154900 for the format's low nibble)
//   that must match the depth format; when it is larger than the back buffer (func_0018D620,
//   func_0018E730) a depth surface (func_0014F340, format +0x3C) goes to the table at data_00264F6C.
// The texture goes to the table at data_00264F68. Returns the last result.
// Every failed step returns its result through the one exit at the end, as in retail. The new texture, the
// destination/source pointers of kind 0x3000000 and the back buffer are locals: retail keeps them in the dead
// argument slots (`index` and `desc`), which the compiler only does when no argument has its address taken.
static __forceinline long createTexture(unsigned long width, unsigned long height, unsigned long levels,
                                        unsigned long usage, unsigned long format, unsigned long pool, void **texture)
{
    *texture = 0;
    return func_0018CBF0(width, height, levels, usage, format, pool, texture);
}

static __forceinline long createVolume(unsigned long width, unsigned long height, unsigned long depth,
                                       unsigned long levels, unsigned long usage, unsigned long format,
                                       unsigned long pool, void **volume)
{
    *volume = 0;
    return func_0018CC20(width, height, depth, levels, usage, format, pool, volume);
}

// Forwarding helpers for two adapter queries, as the methods of a C++ header do (MATCHING_GUIDE, "Calls and
// results"): their parameters are copies, which gives the scratch registers retail uses from 0x14F998 on.
static __forceinline long checkFormat(unsigned int adapter, unsigned long deviceType, unsigned long adapterFormat,
                                      unsigned long usage, unsigned long resourceType, unsigned long checkedFormat)
{
    return func_00199A60(adapter, deviceType, adapterFormat, usage, resourceType, checkedFormat);
}

static __forceinline long checkDepthMatch(unsigned int adapter, unsigned long deviceType,
                                          unsigned long adapterFormat, unsigned long renderTargetFormat,
                                          unsigned long depthStencilFormat)
{
    return func_00199AE0(adapter, deviceType, adapterFormat, renderTargetFormat, depthStencilFormat);
}

long __stdcall Object_001E0F00::func_0014F720(unsigned long argument1, unsigned long argument2)
{
    long result;
    const TextureDesc *desc = (const TextureDesc *)argument2;
    struct Formats { unsigned long extra; unsigned long format; } formats;
    formats.extra = formats.format = 0xFFFFFFFF;
    result = func_0014E730(argument1, desc, &formats.format, &formats.extra);
    if (result >= 0) {
        unsigned long kind = desc->format & 0xF000000;
        if (kind != 0x3000000) {
            func_0014F640(argument1);
        }
        unsigned long word = desc->format;
        unsigned long flags = word & 0xFFFF00;
        if (!(flags & 0x9800)) {
            unsigned long levels = (flags & 0x400) ? desc->levels : 1;
            if (kind != 0x3000000) {
                void *texture;
                result = createTexture(desc->size, desc->size, levels, 0, formats.extra, 0, &texture);
                if (result >= 0) {
                    const unsigned char *cursor = (const unsigned char *)desc->data;
                    for (unsigned int i = 0; i < levels; i++) {
                        func_0014EF20(desc, texture, formats.format, i, &cursor, 0xFFFFFFFF);
                    }
                    data_00264F68[argument1] = texture;
                }
            } else if (argument1 & 0xFFFF0000) {
                long total = 0;
                const unsigned char *source = (const unsigned char *)desc->data;
                unsigned char *destination = (unsigned char *)argument1;
                for (unsigned int i = 0; i < levels; i++) {
                    total += func_0014EF20(desc, &destination, formats.format, i, &source, formats.extra);
                }
                return total;
            } else {
                result = 0x80070057;
            }
        } else if (flags & 0x8000) {
            unsigned long levels = (flags & 0x400) ? desc->levels : 1;
            unsigned short sourceDepth = desc->height;
            unsigned long depth = sourceDepth ? sourceDepth : 1;
            void *texture;
            result = createVolume(desc->width, desc->width, depth, levels, 0, formats.extra, 0, &texture);
            if (result >= 0) {
                const unsigned char *cursor = (const unsigned char *)desc->data;
                for (unsigned int i = 0; i < levels; i++) {
                    func_0014F1E0(desc, texture, formats.format, i, &cursor);
                }
                data_00264F68[argument1] = texture;
            }
        } else if (flags & 0x800) {
            void *texture;
            result = createTexture(desc->size, desc->size, 1, 0, formats.extra, 0, &texture);
            if (result >= 0) {
                data_00264F68[argument1] = texture;
            }
        } else if (flags & 0x1000) {
            // The new texture goes through the second format code's stack word: retail clears [esp+0x14] (0x14F948),
            // passes its address (0x14F95D) and reads the texture back from it (0x14FA15).
            formats.format = 0;
            unsigned long targetFormat = value_38;
            if (word & 0xF) {
                targetFormat = (unsigned long)func_00154900(word & 0xF, 1);
            }
            result = func_0018CBF0(desc->size, desc->size, 1, 1, targetFormat, 0, (void **)&formats.format);
            if (result >= 0) {
                // FAKEMATCH: the one-pass loop, left by its `return`, keeps `desc` in esi and `result` in edi in the whole
                // function, as retail does (0x14F72E, 0x14F751). Without it the two registers are swapped everywhere (52
                // instructions) or, with a `return` in the 0x800 arm, that arm gets its own copy of the shared store.
                for (int once = 0; once < 1; once++) {
                    result = checkFormat(0, 1, value_38, 1, 3, targetFormat);
                    if (result >= 0) {
                        SurfaceDesc back;
                        void *backBuffer = 0;
                        func_0018D620(0, 0, &backBuffer);
                        func_0018E730(backBuffer, &back);
                        if (desc->size > back.width || desc->size > back.height) {
                            result = checkDepthMatch(0, 1, value_38, value_38, value_3C);
                            if (result >= 0) {
                                void *depth = 0;
                                result = func_0014F340(desc->size, desc->size, value_3C, &depth, data_00264F78);
                                if (result >= 0) {
                                    data_00264F6C[argument1] = depth;
                                }
                            }
                        }
                        if (result >= 0) {
                            data_00264F68[argument1] = (void *)formats.format;
                        }
                    }
                    return result;
                }
            }
        }
    }
    return result;
}
