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
    void func_000197E0(int *field, int base);
};

extern Object_00016200 data_0022FCE8;

// The graphics interface; slot 4 makes a buffer of the given size.
struct Interface_00251D74 {
    virtual long __stdcall slot0();
    virtual long __stdcall slot1();
    virtual long __stdcall slot2();
    virtual long __stdcall slot3();
    virtual long __stdcall slot4(unsigned int size, int flags, void **buffer);
};

extern Interface_00251D74 *data_00251D74;

// The model base class (table 0x1CAA8C, 0x74 bytes).
struct Object_00047470 {
    Object_00047470();
    virtual ~Object_00047470();

    char unknown_04[0x5c];
    int *unknown_60;
    char unknown_64[0x10];
};

// An entry of a part of the stage object file: its data, the next entry and the data's size.
struct Chunk_00037550 {
    char *data;
    Chunk_00037550 *next;
    unsigned int size;
};

// A part of the stage object file (set up by func_000252E0): its number of entries, then the entries from +0x10.
struct Block_00037550 {
    int unknown_00;
    unsigned int count;
    int unknown_08[2];
    Chunk_00037550 first;
};

// A node of the list of parts (from +0x10 of the file).
struct Part_00037550 {
    Block_00037550 *block;
    Part_00037550 *next;
};

// The objects of a stage (0x60 bytes): their kind, the stage, two sets of textures (0x252790), blocks for the
// models, models (Object_00047470, set up by func_000BAA30), headers (func_0006EA40), frames (func_00019770 of
// 0x22FCE8), two more sets of blocks (the first run through func_000197E0 for some), each with its count, the kept
// .bin file, the buffer for the models and its links in the list at +0x15c8 of object 7.
struct StageObjects_00037550 {
    int kind;
    int stage;
    int *textures;
    int textureCount;
    int *others;
    int otherCount;
    int **blocks;
    int blockCount;
    Object_00047470 **models;
    int modelCount;
    Header_0006EA40 **headers;
    int headerCount;
    Frame_00017860 **frames;
    int frameCount;
    void **items;
    int itemCount;
    int **fields;
    int fieldCount;
    void **extras;
    int extraCount;
    void *file;
    void *buffer;
    StageObjects_00037550 **link;
    StageObjects_00037550 *next;
};

void func_000BAA30(StageObjects_00037550 *objects, unsigned int index, void *data);

// Object 7.
struct Object_000265A0 {
    char unknown_0000[0x15c8];
    StageObjects_00037550 *list;
    StageObjects_00037550 **tail;
    StageObjects_00037550 *objects;
    int kind;
    int stage;
    int step;
    int unknown_15e0;
    void *file;
    Block_00037550 *block;
    Part_00037550 *parts;
    Block_00037550 *current;
    int unknown_15f4;
    int pending;

    int func_00025400();
    int func_00025DD0(const char *path, void **data);
    int func_00037550();
};

// The area of a stage: 1 for stages 1-3, then 2 and up within each of stages 5-8, 9-11 and 12-15; else 0.
__forceinline int area_00037550(int stage)
{
    switch (stage) {
    case 1:
    case 2:
    case 3:
        return 1;
    case 5:
    case 6:
    case 7:
    case 8:
        return stage - 3;
    case 9:
    case 10:
    case 11:
        return stage - 7;
    case 12:
    case 13:
    case 14:
    case 15:
        return stage - 10;
    }
    return 0;
}

// Loads the objects of the stage at +0x15d8 a step at a time (+0x15dc), unless they are already in the list at
// +0x15c8: D:\Media\StgObj\StgObjAK.bin (by area and the kind at +0x15d4; kept) with six parts of blocks, then
// StgObjAK.dat (freed) with two sets of textures and the models (a buffer for all of them first), then appends them
// to the list. Returns 1 once done (and clears +0x15f8), else 0.
int Object_000265A0::func_00037550()
{
    Chunk_00037550 *chunk;
    Block_00037550 *block;
    unsigned int i;
    switch (step) {
    case 0:
        for (StageObjects_00037550 *other = list; other; other = other->next) {
            if (other->stage == stage) {
                step = 35;
                return 0;
            }
        }
        objects = new StageObjects_00037550;
        memset(objects, 0, sizeof(StageObjects_00037550));
        objects->kind = kind;
        objects->stage = stage;
        step = 1;
        break;
    case 1: {
        char path[0x100];
        func_00145CCB(path, "D:\\Media\\StgObj\\StgObj%1d%1d.bin", area_00037550(stage), objects->kind);
        if (func_00025DD0(path, &file))
            step = 2;
        break;
    }
    case 2:
        if (!func_00025400())
            break;
        func_000252E0((Block_000252E0 *)file);
        parts = (Part_00037550 *)((char *)file + 0x10);
        step = 4;
        break;
    case 4:
        unknown_15e0 = 0;
        step = 5;
    case 5:
        this->block = parts->block;
        parts = parts->next;
        func_000252E0((Block_000252E0 *)this->block);
        chunk = &(block = current = this->block)->first;
        objects->blocks = new int *[block->count];
        step = 6;
    case 6:
        for (i = 0; i < block->count; i++) {
            if (chunk->size)
                objects->blocks[i] = (int *)chunk->data;
            else
                objects->blocks[i] = 0;
            objects->blockCount++;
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
        chunk = &(block = current = this->block)->first;
        objects->headers = new Header_0006EA40 *[block->count];
        step = 9;
    case 9:
        for (i = 0; i < block->count; i++) {
            if (chunk->size) {
                objects->headers[i] = (Header_0006EA40 *)chunk->data;
                func_0006EA40(objects->headers[i]);
            } else {
                objects->headers[i] = 0;
            }
            objects->headerCount++;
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
        chunk = &(block = current = this->block)->first;
        objects->frames = new Frame_00017860 *[block->count];
        step = 12;
    case 12:
        for (i = 0; i < block->count; i++) {
            if (chunk->size) {
                objects->frames[i] = (Frame_00017860 *)chunk->data;
                data_0022FCE8.func_00019770(objects->frames[i], (int)objects->frames[i]);
            } else {
                objects->frames[i] = 0;
            }
            objects->frameCount++;
            chunk = chunk->next;
        }
        step = 13;
        break;
    case 13:
        step = 14;
    case 14:
        this->block = parts->block;
        parts = parts->next;
        func_000252E0((Block_000252E0 *)this->block);
        chunk = &(block = current = this->block)->first;
        objects->items = new void *[block->count];
        step = 15;
    case 15:
        for (i = 0; i < block->count; i++) {
            if (chunk->size)
                objects->items[i] = chunk->data;
            else
                objects->items[i] = 0;
            objects->itemCount++;
            chunk = chunk->next;
        }
        step = 16;
    case 16:
        step = 17;
    case 17:
        this->block = parts->block;
        parts = parts->next;
        func_000252E0((Block_000252E0 *)this->block);
        chunk = &(block = current = this->block)->first;
        objects->fields = new int *[block->count];
        step = 18;
    case 18:
        for (i = 0; i < block->count; i++) {
            if (chunk->size) {
                switch (objects->kind) {
                case 2:
                    if (i <= 4)
                        data_0022FCE8.func_000197E0((int *)chunk->data, (int)chunk->data);
                    break;
                case 3:
                    if (i >= 7 && i <= 0x12)
                        data_0022FCE8.func_000197E0((int *)chunk->data, (int)chunk->data);
                    break;
                }
                objects->fields[i] = (int *)chunk->data;
            } else {
                objects->fields[i] = 0;
            }
            objects->fieldCount++;
            chunk = chunk->next;
        }
        step = 19;
    case 19:
        step = 20;
    case 20:
        this->block = parts->block;
        parts = parts->next;
        func_000252E0((Block_000252E0 *)this->block);
        chunk = &(block = current = this->block)->first;
        objects->extras = new void *[block->count];
        step = 21;
    case 21:
        for (i = 0; i < block->count; i++) {
            if (chunk->size)
                objects->extras[i] = chunk->data;
            else
                objects->extras[i] = 0;
            objects->extraCount++;
            chunk = chunk->next;
        }
        step = 3;
    case 3:
        objects->file = file;
        file = 0;
        step = 22;
    case 22: {
        char path[0x100];
        func_00145CCB(path, "D:\\Media\\StgObj\\StgObj%1d%1d.dat", area_00037550(stage), objects->kind);
        if (func_00025DD0(path, &file))
            step = 23;
        break;
    }
    case 23:
        if (!func_00025400())
            break;
        func_000252E0((Block_000252E0 *)file);
        parts = (Part_00037550 *)((char *)file + 0x10);
        step = 25;
        break;
    case 25:
        unknown_15e0 = 0;
        step = 26;
    case 26:
        this->block = parts->block;
        parts = parts->next;
        func_000252E0((Block_000252E0 *)this->block);
        chunk = &(block = current = this->block)->first;
        objects->textures = new int[block->count];
        step = 30;
    case 27:
        for (i = 0; i < block->count; i++) {
            if (chunk->size)
                objects->textures[i] = data_00252790.func_0006E1C0(chunk->data);
            else
                objects->textures[i] = 0;
            objects->textureCount++;
            chunk = chunk->next;
        }
        step = 28;
        break;
    case 28:
        unknown_15e0 = 0;
        step = 29;
    case 29:
        this->block = parts->block;
        parts = parts->next;
        func_000252E0((Block_000252E0 *)this->block);
        chunk = &(block = current = this->block)->first;
        objects->others = new int[block->count];
        step = 30;
    case 30:
        for (i = 0; i < block->count; i++) {
            if (chunk->size)
                objects->others[i] = data_00252790.func_0006E1C0(chunk->data);
            else
                objects->others[i] = 0;
            objects->otherCount++;
            chunk = chunk->next;
        }
        step = 31;
        break;
    case 31:
        unknown_15e0 = 0;
        step = 32;
    case 32:
        this->block = parts->block;
        parts = parts->next;
        func_000252E0((Block_000252E0 *)this->block);
        chunk = &(block = current = this->block)->first;
        objects->models = new Object_00047470 *[block->count];
        step = 33;
    case 33: {
        unsigned int size = 0;
        Chunk_00037550 *entry = chunk;
        for (i = 0; i < block->count; i++) {
            if (entry->size)
                size += ((unsigned int *)entry->data)[1];
            entry = entry->next;
        }
        data_00251D74->slot4(size, 0, &objects->buffer);
        for (i = 0; i < block->count; i++) {
            if (chunk->size) {
                char *data = chunk->data + 0x10;
                func_0006E970((Header_0006E970 *)chunk->data, (Entry_0006E970 *)data);
                objects->models[i] = new Object_00047470;
                func_000BAA30(objects, i, data);
                objects->models[i]->unknown_60 = objects->blocks[i];
            } else {
                objects->models[i] = 0;
            }
            objects->modelCount++;
            chunk = chunk->next;
        }
        step = 34;
        break;
    }
    case 34:
        objects->link = tail;
        *tail = objects;
        tail = &objects->next;
        objects = 0;
        func_000243B0(file);
        file = 0;
        step = 35;
        break;
    case 35:
        pending = 0;
        return 1;
    }
    return 0;
}
