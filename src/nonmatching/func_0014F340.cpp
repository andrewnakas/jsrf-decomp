/* fuzzy: 36.4 */
// Slots 2 to 7 of the table at data_00264F78 (0x10 bytes each): an object, its size and format, and its
// reference count.
struct Slot_0014E580 {
    void *object;
    unsigned long unknown_04;
    unsigned long unknown_08;
    unsigned long references;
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

struct Resource;

// A tile record as func_0018CE80 reads it and func_0018E160 sets it (6 dwords): flags, memory, size, pitch,
// offset and one more word.
struct Tile_0014F340 {
    unsigned long words[6];
};

void *operator new(unsigned int size);
void operator delete(void *memory);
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

// Gives `*surface` a depth surface of `width` x `height` in `format`, sharing one already in the slot table
// at `table` (slots 2 to 7 with that size and format; its reference count goes up) or making one: a 0x18-byte
// header (operator new, func_001BBCA5) over 2 (format 0x30) or 4 bytes per pixel of memory (func_00199B40,
// flag 0x4000), registered with func_001929E0, placed in the first free tile slot 2 to 7 (func_0018CE80) after
// the highest tile in use and recorded in the table with one reference. The tile is compressed (bit 31 clear)
// when the back buffer (func_0018D620 index 0) is twice the size of the front buffer (index -1) both ways.
// Returns 0, 0x8007000E (`*surface` 0) when the memory cannot be allocated, or 0x80004005 (`*surface` 0, the
// header and memory freed) when no tile slot is free.
// Retail passes `height` in eax and `width` in ecx (custom convention from link-time code generation) and the
// other three on the stack, removed by the caller; here all five are stack parameters.
long func_0014F340(unsigned long width, unsigned long height, unsigned long format, void **surface,
                   unsigned long *table)
{
    void *back = 0;
    void *front;
    unsigned long supersampled = 0;
    Slot_0014E580 *slots = (Slot_0014E580 *)table;
    void *object;
    void *memory;
    unsigned long index;
    unsigned long i;

    func_0018D620(0, 0, &back);
    if (back) {
        func_00192990(back);
        front = 0;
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
    for (i = 2; i < 8; i++) {
        if (slots[i].unknown_04 == width && slots[i].unknown_04 == height && slots[i].unknown_08 == format) {
            *surface = slots[i].object;
            slots[i].references++;
            return 0;
        }
    }

    object = operator new(0x18);
    func_001BBCA5(width, height, format, object, 0, 0);
    memory = func_00199B40((format != 0x30 ? 4 : 2) * width * height, 0x4000);
    if (!memory) {
        *surface = 0;
        return 0x8007000E;
    }
    func_001929E0((Resource *)object, memory);
    *surface = object;

    index = 0;
    for (i = 2; i < 8; i++) {
        Tile_0014F340 tile = {0, 0, 0, 0, 0, 0};
        func_0018CE80(i, tile.words);
        if (!tile.words[1]) {
            index = i;
            break;
        }
    }
    if (!index) {
        func_00199B60(memory);
        operator delete(object);
        *surface = 0;
        return 0x80004005;
    }

    func_0018E160(index, 0);
    SurfaceDesc desc = {0, 0, 0, 0, 0, 0, 0};
    func_0018E730(object, &desc);
    Tile_0014F340 highest = {0, 0, 0, 0, 0, 0};
    func_0018CE80(1, highest.words);
    for (i = 2; i < 8; i++) {
        Tile_0014F340 tile = {0, 0, 0, 0, 0, 0};
        func_0018CE80(i, tile.words);
        if (tile.words[1] && tile.words[4] > highest.words[4]) {
            highest = tile;
        }
    }
    Tile_0014F340 created = {0, 0, 0, 0, 0, 0};
    created.words[0] = format == 0x30 ? 0x80000001 : 0x84000001;
    if (supersampled) {
        created.words[0] &= 0x7FFFFFFF;
    }
    created.words[1] = (unsigned long)memory;
    created.words[2] = desc.size;
    created.words[3] = desc.size / desc.height;
    created.words[4] = ((highest.words[2] >> 6) + highest.words[4] + 0xFF) & 0xFFFFFF00;
    created.words[5] = 0;
    func_0018E160(index, &created);
    slots[index].unknown_08 = format;
    slots[index].object = object;
    slots[index].unknown_04 = desc.width;
    slots[index].references = 1;
    return 0;
}
