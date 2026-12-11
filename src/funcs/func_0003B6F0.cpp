// An entry of the stage tables (see func_0003A690).
struct Entry_0003A690 {
    union {
        int value;
        float scale;
    };
    unsigned char bytes[3];
};

// The saved state: 0x3508 bytes from +0x4, with a second copy at +0x350c.
struct Save_0003B6F0 {
    char unknown_0000[0xc];
    int unknown_0c;
    char unknown_0010[0x2a88];
    Entry_0003A690 entries[0x10][4][5];
    char unknown_3498[0x70];
};

extern unsigned char data_00231D40[];

struct Object_00039BE0 {
    virtual ~Object_00039BE0();

    Save_0003B6F0 save;
    Save_0003B6F0 backup;

    void func_0003B6F0();
};

// Copies the state out to 0x231D40 and restores it from the backup at +0x350c, keeping the 16 x 4 x 5 entries (the
// table func_0003A690 reads) and +0xc of the state it copied out.
void Object_00039BE0::func_0003B6F0()
{
    Save_0003B6F0 *image = (Save_0003B6F0 *)data_00231D40;
    *image = save;
    save = backup;
    for (unsigned int i = 0; i < 0x10; i++) {
        for (int j = 0; j < 4; j++) {
            for (int k = 0; k < 5; k++) {
                save.entries[i][j][k] = image->entries[i][j][k];
            }
        }
    }
    save.unknown_0c = image->unknown_0c;
}
