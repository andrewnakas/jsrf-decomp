/* sym: ??0Object_00047470@@QAE@XZ = 0x00048100 */
extern "C" void *memset(void *destination, int value, unsigned int size);
int func_00145CCB(char *buffer, const char *format, ...);
void func_000243B0(void *address);

struct Block_000252E0;

void func_000252E0(Block_000252E0 *block);

struct Header_0006E970;
struct Entry_0006E970;

void __stdcall func_0006E970(Header_0006E970 *header, Entry_0006E970 *entry);

struct Header_0006EA40;

void __stdcall func_0006EA40(Header_0006EA40 *header);

struct Object_0006E130 {
    int func_0006E1C0(void *data);
};

extern Object_0006E130 data_00252790;

struct Frame_00017860;

struct Object_00016200 {
    void func_00019770(Frame_00017860 *frame, int base);
};

extern Object_00016200 data_0022FCE8;

struct Block_0003EE20;

void func_0003EE20(Block_0003EE20 *block);

struct Frame_000479D0;
struct Device_00251D6C;
struct Interface_00251D74;

extern Device_00251D6C *data_00251D6C;
extern Interface_00251D74 *data_00251D74;

// The model base class (table 0x1CAA8C, 0x74 bytes); slot 1 builds it from model data.
struct Object_00047470 {
    Object_00047470();
    virtual ~Object_00047470();
    virtual void func_00048190(void *first, void *second, Frame_000479D0 *frame);

    char unknown_04[0xc];
    int unknown_10;
    char unknown_14[4];
    int unknown_18;
    char unknown_1c[8];
    unsigned int flags;
    char unknown_28[0x1c];
    int unknown_44;
    char unknown_48[0x18];
    int *unknown_60;
    char unknown_64[0x10];
};

// An entry of a part of the car object file: its data, the next entry and the data's size.
struct Chunk_00026780 {
    char *data;
    Chunk_00026780 *next;
    unsigned int size;
};

// A part of the car object file (set up by func_000252E0): its number of entries, then the entries from +0x10.
struct Block_00026780 {
    int unknown_00;
    unsigned int count;
    int unknown_08[2];
    Chunk_00026780 first;
};

// A node of the list of parts (from +0x10 of the file).
struct Part_00026780 {
    Block_00026780 *block;
    Part_00026780 *next;
};

// The car objects of a stage (0x70 bytes): their number, blocks, two sets of textures (0x252790), two sets of
// models (Object_00047470), more blocks, frames (func_00019770 of 0x22FCE8), blocks for func_0003EE20 and two more
// sets of blocks, each with its count, the kept .bin file and its links in the list at +0x161c of object 7.
struct CarObjects_00026780 {
    int id;
    void **blocks;
    int blockCount;
    int *textures;
    int textureCount;
    int *others;
    int otherCount;
    int **firstBlocks;
    int firstBlockCount;
    int **secondBlocks;
    int secondBlockCount;
    Object_00047470 **firstModels;
    int firstModelCount;
    Object_00047470 **secondModels;
    int secondModelCount;
    int unknown_3c[2];
    Frame_00017860 **frames;
    int frameCount;
    Block_0003EE20 **items;
    int itemCount;
    void **extras;
    int extraCount;
    void **lasts;
    int lastCount;
    void *file;
    CarObjects_00026780 **link;
    CarObjects_00026780 *next;
};

// Object 7.
struct Object_000265A0 {
    char unknown_0000[0x161c];
    CarObjects_00026780 *list;
    CarObjects_00026780 **tail;
    CarObjects_00026780 *car;
    int id;
    int step;
    int unknown_1630;
    void *file;
    Block_00026780 *block;
    Part_00026780 *parts;
    int pending;

    int func_00025400();
    int func_00025DD0(const char *path, void **data);
    int func_00026780();
};

// Loads the car objects of number +0x1628 a step at a time (+0x162c), unless they are already in the list at
// +0x161c: D:\Media\StgObj\CarObjNN.bin (kept) with eight parts of blocks (the frames handed to func_00019770 of
// 0x22FCE8, another part to func_0003EE20), then CarObjNN.dat (freed) with two sets of textures and two sets of
// models, then appends them to the list. Returns 1 once done (and clears +0x1640), else 0.
int Object_000265A0::func_00026780()
{
    Chunk_00026780 *chunk;
    Block_00026780 *block;
    unsigned int i;
    switch (step) {
    case 0:
        for (CarObjects_00026780 *other = list; other; other = other->next) {
            if (other->id == id) {
                step = 44;
                return 0;
            }
        }
        car = new CarObjects_00026780;
        memset(car, 0, sizeof(CarObjects_00026780));
        car->id = id;
        step = 1;
        break;
    case 1: {
        char path[0x100];
        func_00145CCB(path, "D:\\Media\\StgObj\\CarObj%02d.bin", car->id);
        if (!func_00025DD0(path, &file))
            break;
        step = 2;
    }
    case 2:
        if (!func_00025400())
            break;
        func_000252E0((Block_000252E0 *)file);
        parts = (Part_00026780 *)((char *)file + 0x10);
        step = 4;
        break;
    case 4:
        step = 5;
    case 5:
        this->block = parts->block;
        parts = parts->next;
        func_000252E0((Block_000252E0 *)this->block);
        chunk = &(block = this->block)->first;
        car->blocks = new void *[block->count];
        step = 6;
    case 6:
        for (i = 0; i < block->count; i++) {
            if (chunk->size) {
                car->blocks[i] = chunk->data;
            } else {
                car->blocks[i] = 0;
            }
            car->blockCount++;
            chunk = chunk->next;
        }
        step = 7;
        break;
    case 7:
        step = 8;
    case 8:
        this->block = parts->block;
        parts = parts->next;
        func_000252E0((Block_000252E0 *)this->block);
        chunk = &(block = this->block)->first;
        car->firstBlocks = new int *[block->count];
        step = 9;
    case 9:
        for (i = 0; i < block->count; i++) {
            if (chunk->size) {
                car->firstBlocks[i] = (int *)chunk->data;
            } else {
                car->firstBlocks[i] = 0;
            }
            car->firstBlockCount++;
            chunk = chunk->next;
        }
        step = 10;
        break;
    case 10:
        step = 11;
    case 11:
        this->block = parts->block;
        parts = parts->next;
        func_000252E0((Block_000252E0 *)this->block);
        chunk = &(block = this->block)->first;
        car->secondBlocks = new int *[block->count];
        step = 12;
    case 12:
        for (i = 0; i < block->count; i++) {
            if (chunk->size) {
                car->secondBlocks[i] = (int *)chunk->data;
            } else {
                car->secondBlocks[i] = 0;
            }
            car->secondBlockCount++;
            chunk = chunk->next;
        }
        step = 16;
        break;
    case 16:
        step = 17;
    case 17:
        this->block = parts->block;
        parts = parts->next;
        func_000252E0((Block_000252E0 *)this->block);
        chunk = &(block = this->block)->first;
        car->frames = new Frame_00017860 *[block->count];
        step = 18;
    case 18:
        for (i = 0; i < block->count; i++) {
            if (chunk->size) {
                car->frames[i] = (Frame_00017860 *)chunk->data;
                data_0022FCE8.func_00019770(car->frames[i], (int)car->frames[i]);
            } else {
                car->frames[i] = 0;
            }
            car->frameCount++;
            chunk = chunk->next;
        }
        step = 19;
        break;
    case 19:
        step = 20;
    case 20:
        this->block = parts->block;
        parts = parts->next;
        func_000252E0((Block_000252E0 *)this->block);
        chunk = &(block = this->block)->first;
        car->items = new Block_0003EE20 *[block->count];
        step = 21;
    case 21:
        for (i = 0; i < block->count; i++) {
            if (chunk->size) {
                car->items[i] = (Block_0003EE20 *)chunk->data;
                func_0003EE20(car->items[i]);
            } else {
                car->items[i] = 0;
            }
            car->itemCount++;
            chunk = chunk->next;
        }
        step = 22;
        break;
    case 22:
        step = 23;
    case 23:
        this->block = parts->block;
        parts = parts->next;
        func_000252E0((Block_000252E0 *)this->block);
        chunk = &(block = this->block)->first;
        car->extras = new void *[block->count];
        step = 24;
    case 24:
        for (i = 0; i < block->count; i++) {
            if (chunk->size) {
                car->extras[i] = chunk->data;
            } else {
                car->extras[i] = 0;
            }
            car->extraCount++;
            chunk = chunk->next;
        }
        step = 25;
        break;
    case 25:
        step = 26;
    case 26:
        this->block = parts->block;
        parts = parts->next;
        func_000252E0((Block_000252E0 *)this->block);
        chunk = &(block = this->block)->first;
        car->lasts = new void *[block->count];
        step = 27;
    case 27:
        for (i = 0; i < block->count; i++) {
            if (chunk->size) {
                car->lasts[i] = chunk->data;
            } else {
                car->lasts[i] = 0;
            }
            car->lastCount++;
            chunk = chunk->next;
        }
        step = 3;
        break;
    case 3:
        car->file = file;
        file = 0;
        step = 28;
    case 28: {
        char path[0x100];
        func_00145CCB(path, "D:\\Media\\StgObj\\CarObj%02d.dat", car->id);
        if (!func_00025DD0(path, &file))
            break;
        step = 29;
    }
    case 29:
        if (!func_00025400())
            break;
        func_000252E0((Block_000252E0 *)file);
        parts = (Part_00026780 *)((char *)file + 0x10);
        step = 31;
        break;
    case 31:
        step = 32;
    case 32:
        this->block = parts->block;
        parts = parts->next;
        func_000252E0((Block_000252E0 *)this->block);
        chunk = &(block = this->block)->first;
        car->textures = new int[block->count];
        step = 33;
    case 33:
        for (i = 0; i < block->count; i++) {
            if (chunk->size) {
                car->textures[i] = data_00252790.func_0006E1C0(chunk->data);
            } else {
                car->textures[i] = 0;
            }
            car->textureCount++;
            chunk = chunk->next;
        }
        step = 34;
        break;
    case 34:
        step = 35;
    case 35:
        this->block = parts->block;
        parts = parts->next;
        func_000252E0((Block_000252E0 *)this->block);
        chunk = &(block = this->block)->first;
        car->others = new int[block->count];
        step = 36;
    case 36:
        for (i = 0; i < block->count; i++) {
            if (chunk->size) {
                car->others[i] = data_00252790.func_0006E1C0(chunk->data);
            } else {
                car->others[i] = 0;
            }
            car->otherCount++;
            chunk = chunk->next;
        }
        step = 37;
        break;
    case 37:
        step = 38;
    case 38:
        this->block = parts->block;
        parts = parts->next;
        func_000252E0((Block_000252E0 *)this->block);
        chunk = &(block = this->block)->first;
        car->firstModels = new Object_00047470 *[block->count];
        step = 39;
    case 39:
        for (i = 0; i < block->count; i++) {
            if (chunk->size) {
                char *data = chunk->data + 0x10;
                func_0006E970((Header_0006E970 *)chunk->data, (Entry_0006E970 *)data);
                car->firstModels[i] = new Object_00047470;
                car->firstModels[i]->flags &= ~2;
                car->firstModels[i]->flags |= 2;
                car->firstModels[i]->unknown_18 = 2;
                car->firstModels[i]->func_00048190(data_00251D6C, data_00251D74, (Frame_000479D0 *)data);
                car->firstModels[i]->unknown_44 = car->textures[0];
                car->firstModels[i]->unknown_10 = 2;
                car->firstModels[i]->unknown_60 = car->firstBlocks[i];
            } else {
                car->firstModels[i] = 0;
            }
            car->firstModelCount++;
            chunk = chunk->next;
        }
        step = 40;
        break;
    case 40:
        step = 41;
    case 41:
        this->block = parts->block;
        parts = parts->next;
        func_000252E0((Block_000252E0 *)this->block);
        chunk = &(block = this->block)->first;
        car->secondModels = new Object_00047470 *[block->count];
        step = 42;
    case 42:
        for (i = 0; i < block->count; i++) {
            if (chunk->size) {
                char *data = chunk->data + 0x10;
                func_0006E970((Header_0006E970 *)chunk->data, (Entry_0006E970 *)data);
                car->secondModels[i] = new Object_00047470;
                car->secondModels[i]->func_00048190(data_00251D6C, data_00251D74, (Frame_000479D0 *)data);
                car->secondModels[i]->unknown_10 = 2;
                car->secondModels[i]->unknown_60 = car->secondBlocks[i];
            } else {
                car->secondModels[i] = 0;
            }
            car->secondModelCount++;
            chunk = chunk->next;
        }
        step = 43;
        break;
    case 43:
        car->link = tail;
        *tail = car;
        tail = &car->next;
        car = 0;
        func_000243B0(file);
        file = 0;
        step = 44;
        break;
    case 44:
        pending = 0;
        return 1;
    }
    return 0;
}
