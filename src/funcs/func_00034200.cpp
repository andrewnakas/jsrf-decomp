/* sym: ??0Object_00047470@@QAE@XZ = 0x00048100 */
extern "C" void *memset(void *destination, int value, unsigned int size);
extern "C" void *memcpy(void *destination, const void *source, unsigned int size);
int __stdcall func_00145A5D(void *address, unsigned long size, unsigned long type);
int func_00145CCB(char *buffer, const char *format, ...);

struct Block_000252E0;

void func_000252E0(Block_000252E0 *block);

struct Header_0006E970;
struct Entry_0006E970;

void __stdcall func_0006E970(Header_0006E970 *header, Entry_0006E970 *entry);

struct Object_0006E130 {
    int func_0006E1C0(void *data);
};

extern Object_0006E130 data_00252790;

struct Game {
    int func_000127E0(int id);
};

extern Game *data_0022FCE0;
extern int data_0021C510[];
extern int data_0021C4B0[];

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

    char unknown_04[0x20];
    unsigned int flags;
    char unknown_28[0x38];
    int *unknown_60;
    char unknown_64[0x10];
};

// An entry of a part of the icon file: its data, the next entry and the data's size.
struct Chunk_00034200 {
    char *data;
    Chunk_00034200 *next;
    unsigned int size;
};

// A part of the icon file (set up by func_000252E0): the entries from +0x10.
struct Block_00034200 {
    int unknown_00[4];
    Chunk_00034200 first;
};

// A node of the list of parts (from +0x10 of the file).
struct Part_00034200 {
    Block_00034200 *block;
    Part_00034200 *next;
};

// A slot of a character icon: 0 its character, 1 a mark, 2-3 textures (0x252790), 4-6 copied blocks, 7-9 models.
union Slot_00034200 {
    int value;
    int texture;
    int *block;
    Object_00047470 *model;
};

// A character icon (0x30 bytes), linked from +0x1658 of object 7.
struct Icon_00034200 {
    Slot_00034200 slots[10];
    Icon_00034200 **link;
    Icon_00034200 *next;
};

// Object 7.
struct Object_000265A0 {
    char unknown_0000[0x1658];
    Icon_00034200 *icons;
    Icon_00034200 **tail;
    Icon_00034200 *icon;
    unsigned int index;
    int step;
    int unknown_166c;
    void *file;
    Block_00034200 *block;
    Part_00034200 *parts;
    int pending;

    int func_00025400();
    int func_00025DD0(const char *path, void **data);
    int func_00033B70(int key);
    int func_00034200();
};

// Loads the icons of the characters a step at a time (+0x1668), going on from character +0x1664 (of 32, each mapped
// by func_000127E0 of the game and the tables 0x21C510 / 0x21C4B0) to the next one not in the list at +0x1658
// (func_00033B70): D:\Media\Disp\charicon\charNN.dat with three parts as func_00033C50 loads them (its icons marked
// 1 in slot 1), linked at the tail +0x165C. Returns 1 once all are done (and clears +0x167C), else 0.
int Object_000265A0::func_00034200()
{
    Chunk_00034200 *chunk;
    Block_00034200 *block;
    unsigned int i;
    switch (step) {
    case 0:
        step = 1;
    case 1:
        this->block = parts->block;
        parts = parts->next;
        func_000252E0((Block_000252E0 *)this->block);
        chunk = &(block = this->block)->first;
        step = 2;
    case 2:
        for (i = 2; i < 4; i++) {
            if (chunk->size)
                icon->slots[i].texture = data_00252790.func_0006E1C0(chunk->data);
            else
                icon->slots[i].texture = 0;
            chunk = chunk->next;
        }
        step = 3;
        break;
    case 3:
        step = 4;
    case 4:
        this->block = parts->block;
        parts = parts->next;
        func_000252E0((Block_000252E0 *)this->block);
        chunk = &(block = this->block)->first;
        step = 5;
    case 5:
        for (i = 4; i < 7; i++) {
            if (chunk->size) {
                icon->slots[i].block = new int[chunk->size];
                memcpy(icon->slots[i].block, chunk->data, chunk->size);
            } else {
                icon->slots[i].block = 0;
            }
            chunk = chunk->next;
        }
        step = 6;
        break;
    case 6:
        step = 7;
    case 7:
        this->block = parts->block;
        parts = parts->next;
        func_000252E0((Block_000252E0 *)this->block);
        chunk = &(block = this->block)->first;
        step = 8;
    case 8:
        for (i = 7; i < 10; i++) {
            if (chunk->size) {
                char *data = chunk->data + 0x10;
                func_0006E970((Header_0006E970 *)chunk->data, (Entry_0006E970 *)data);
                icon->slots[i].model = new Object_00047470;
                icon->slots[i].model->func_00048190(data_00251D6C, data_00251D74, (Frame_000479D0 *)data);
                icon->slots[i].model->unknown_60 = icon->slots[i - 3].block;
                icon->slots[i].model->flags &= ~1;
            } else {
                icon->slots[i].model = 0;
            }
            chunk = chunk->next;
        }
        step = 9;
        break;
    case 9:
        icon->link = tail;
        *tail = icon;
        tail = &icon->next;
        icon = 0;
        func_00145A5D(file, 0, 0x8000);
        file = 0;
        step = 10;
        break;
    case 12:
        if (!func_00025400())
            break;
        func_000252E0((Block_000252E0 *)file);
        parts = (Part_00034200 *)((char *)file + 0x10);
        step = 0;
        break;
    case 10:
        for (; index < 0x20; index++) {
            int character = data_0022FCE0->func_000127E0(index + 13);
            if (character == -1)
                continue;
            int id = data_0021C4B0[data_0021C510[character]];
            if (func_00033B70(id))
                continue;
            icon = new Icon_00034200;
            memset(icon, 0, sizeof(Icon_00034200));
            icon->slots[0].value = id;
            icon->slots[1].value = 1;
            char path[0x100];
            func_00145CCB(path, "D:\\Media\\Disp\\charicon\\char%02d.dat", icon->slots[0].value);
            if (func_00025DD0(path, &file))
                step = 12;
            break;
        }
        if (index < 0x20) {
            step = 12;
            break;
        }
        step = 13;
    case 13:
        pending = 0;
        return 1;
    }
    return 0;
}
