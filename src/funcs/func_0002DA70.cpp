int __stdcall func_00145A5D(void *address, unsigned long size, unsigned long type);

struct Object_00039BE0 {
    int func_0003A870(int row, int column, int page);
};

extern Object_00039BE0 data_001EFFB0;

// A part of the 1 MB texture page (in 128 x 32 pixel cells): column, row, width and height.
struct Rect_0002DA70 {
    unsigned int x;
    unsigned int y;
    unsigned int width;
    unsigned int height;
};

extern Rect_0002DA70 data_001EE5A0[];
extern void *data_00230DBC;
extern void *data_00230DC0;

struct Object_000265A0 {
    char unknown_0000[0x1888];
    void *data;
    char unknown_188c[4];
    int page;
    int row;
    int slot;

    void func_0002DA70(int index, int part);
};

// Called by the loader 0x2DBE0: copies the pixels of part `index` (moved down two cells per `part`) into the page at
// data_00230DBC (1024 pixels a line), from the loaded block at +0x1888, which is then freed (func_00145A5D), or, when
// func_0003A870 of 0x1EFFB0 gives a value for the slot, from the block at data_00230DC0.
void Object_000265A0::func_0002DA70(int index, int part)
{
    unsigned int *pixels = (unsigned int *)data;
    unsigned int i = 0;
    unsigned int y = data_001EE5A0[index].y + part * 2;
    unsigned int width = data_001EE5A0[index].width;
    unsigned int height = data_001EE5A0[index].height;
    unsigned int line;
    unsigned int x = data_001EE5A0[index].x;
    unsigned int column;
    if (!data_001EFFB0.func_0003A870(row, slot, page)) {
        for (line = y * 32; line < (y + height) * 32; line++) {
            unsigned int *texture = (unsigned int *)data_00230DBC;
            for (column = x * 128; column < (x + width) * 128; column++)
                texture[line * 1024 + column] = pixels[i++];
        }
        func_00145A5D(data, 0, 0x8000);
    } else {
        for (line = y * 32; line < (y + height) * 32; line++) {
            unsigned int *texture = (unsigned int *)data_00230DBC;
            for (column = x * 128; column < (x + width) * 128; column++)
                texture[line * 1024 + column] = ((unsigned int *)data_00230DC0)[i++];
        }
    }
}
