/* fuzzy: 88.7 */
// The texture the graffiti is drawn into (at +0xb60): slot 4 locks it, slot 5 unlocks it.
struct Texture_0012EEF0 {
    virtual long __stdcall slot0();
    virtual long __stdcall slot1();
    virtual long __stdcall slot2();
    virtual long __stdcall slot3();
    virtual long __stdcall slot4(int **bits, int first, int second);
    virtual long __stdcall slot5();
};

// A saved piece of a record (0x30 bytes): its id, -1 when the slot is empty.
struct Piece_0012EEF0 {
    int id;
    char unknown_04[0x2c];
};

struct Object_00120420 {
    char unknown_0000[0x1dc];
    int layout;
    char unknown_01e0[0x980];
    Texture_0012EEF0 *texture;
    char unknown_0b64[0x2714];
    Piece_0012EEF0 records[5][15];

    void func_0012CB40(int kind, int value);
    int func_0012D120(int kind, int drive, const unsigned short *title);
    int func_0012EEF0(int drive, const unsigned short *title);
};

// The size of a layout's picture (12 bytes): columns, rows and the row length in the loaded block.
struct Layout_0012EDC0 {
    unsigned int columns;
    unsigned int rows;
    int stride;
};

struct Corner_00120F40 {
    float x;
    float y;
};

extern Layout_0012EDC0 data_0022855C[];
extern Corner_00120F40 data_00225B74[];
extern unsigned int data_002284B8[];
extern unsigned char data_0025B0D8[];
extern void *data_0025B110;
extern void *data_0025B114;
extern void *data_00258F74;
extern void *data_00258F78;
extern void *data_00258F7C;
extern void *data_00258F80;
extern void *data_00258F84;

// Loads the graffiti save `title` on `drive` (func_0012CB40, then func_0012D120 with kind 0x55): when that fails,
// marks every piece of the five records at +0x3278 empty and gives 0. When the save is for this layout (first
// header byte), copies its picture (data_0025B114, the layout's size from data_0022855C) into the texture at +0xb60
// at the layout's corner (1024 pixels a row) and its data_002284B8[layout] words (data_0025B110) into the layout's
// buffer (data_00258F74..data_00258F84) and gives 1; else 0.
int Object_00120420::func_0012EEF0(int drive, const unsigned short *title)
{
    func_0012CB40(drive, (int)title);
    if (!func_0012D120(0x55, drive, title)) {
        for (int i = 0; i < 15; i++) {
            records[0][i].id = -1;
            records[1][i].id = -1;
            records[2][i].id = -1;
            records[3][i].id = -1;
            records[4][i].id = -1;
        }
        return 0;
    }
    if (data_0025B0D8[0] != layout) {
        return 0;
    }
    int *lock;
    texture->slot4(&lock, 0, 0);
    int *bits = lock;
    for (unsigned int row = 0; row < data_0022855C[layout].rows; row++) {
        for (unsigned int column = 0; column < data_0022855C[layout].columns; column++) {
            float base = (row + data_00225B74[layout].y) * 1024.0f;
            bits[(int)(base + (column + data_00225B74[layout].x))] =
                ((int *)data_0025B114)[data_0022855C[layout].stride * row + column];
        }
    }
    texture->slot5();
    unsigned short *words;
    switch (layout) {
    case 0:
        words = (unsigned short *)data_0025B110;
        for (unsigned int i = 0; i < data_002284B8[layout]; i++) {
            ((unsigned short *)data_00258F74)[i] = words[i];
        }
        break;
    case 1:
        words = (unsigned short *)data_0025B110;
        for (unsigned int i = 0; i < data_002284B8[layout]; i++) {
            ((unsigned short *)data_00258F78)[i] = words[i];
        }
        break;
    case 2:
        words = (unsigned short *)data_0025B110;
        for (unsigned int i = 0; i < data_002284B8[layout]; i++) {
            ((unsigned short *)data_00258F7C)[i] = words[i];
        }
        break;
    case 3:
        words = (unsigned short *)data_0025B110;
        for (unsigned int i = 0; i < data_002284B8[layout]; i++) {
            ((unsigned short *)data_00258F80)[i] = words[i];
        }
        break;
    case 4:
        words = (unsigned short *)data_0025B110;
        for (unsigned int i = 0; i < data_002284B8[layout]; i++) {
            ((unsigned short *)data_00258F84)[i] = words[i];
        }
        break;
    }
    return 1;
}
