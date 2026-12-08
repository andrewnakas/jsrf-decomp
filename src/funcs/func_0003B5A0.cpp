struct Block_0003B640 {
    int unknown_00[0x20];
};

// An entry of the stage tables (see func_0003A690).
struct Entry_0003A690 {
    union {
        int value;
        float scale;
    };
    unsigned char bytes[3];
};

// The saved state: 0x3508 bytes from +0x4.
struct Save_0003B5A0 {
    char unknown_0000[0xc];
    int unknown_0c;
    char unknown_0010[0x2964];
    Block_0003B640 block;
    char unknown_29f4[0xa4];
    Entry_0003A690 entries[0x10][4][5];
    char unknown_3498[0x70];
};

extern unsigned char data_00231D40[];
extern Block_0003B640 data_002346B4;

struct Object_00039BE0 {
    virtual ~Object_00039BE0();

    Save_0003B5A0 save;

    void func_0003AED0();
    void func_0003B5A0();
};

// Copies the state out to 0x231D40, runs func_0003AED0 on it, then takes back from there the 16 x 4 x 5 entries
// (the table func_0003A690 reads) and +0xc, and the block at 0x2346B4.
void Object_00039BE0::func_0003B5A0()
{
    Save_0003B5A0 *image = (Save_0003B5A0 *)data_00231D40;
    *image = save;
    func_0003AED0();
    for (unsigned int i = 0; i < 0x10; i++) {
        for (int j = 0; j < 4; j++) {
            for (int k = 0; k < 5; k++) {
                save.entries[i][j][k] = image->entries[i][j][k];
            }
        }
    }
    save.unknown_0c = image->unknown_0c;
    save.block = data_002346B4;
}
