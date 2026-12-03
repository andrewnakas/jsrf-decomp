/* const: 0x20000 */
struct Block_0003B640 {
    int unknown_00[0x20];
};

// The saved state: 0x3508 bytes from +0x4.
struct Save_0003B420 {
    char unknown_0000[0xc];
    int unknown_0c;
    unsigned int flags;
    char unknown_0014[0x80];
    int values[0x10];
    int grid[3][8];
    char unknown_0134[0x2840];
    Block_0003B640 block;
    char unknown_29f4[0xb14];
};

extern unsigned char data_00231D40[];
extern Block_0003B640 data_002346B4;

struct Object_00039BE0 {
    virtual ~Object_00039BE0();

    Save_0003B420 save;

    void func_0003AED0();
    void func_0003B420();
};

// Called by func_0007CAE0: copies the state out to 0x231D40 and runs func_0003AED0 on it, then takes back from there
// flag 0x20000 of +0x10, the sixteen values at +0x94, the 3 x 8 grid at +0xd4 and +0xc, and the block at 0x2346B4.
void Object_00039BE0::func_0003B420()
{
    Save_0003B420 *image = (Save_0003B420 *)data_00231D40;
    *image = save;
    func_0003AED0();
    save.flags = image->flags & 0x20000;
    unsigned int i;
    for (i = 0; i < 0x10; i++)
        save.values[i] = image->values[i];
    for (i = 0; i < 8; i++) {
        save.grid[0][i] = image->grid[0][i];
        save.grid[1][i] = image->grid[1][i];
        save.grid[2][i] = image->grid[2][i];
    }
    save.unknown_0c = image->unknown_0c;
    save.block = data_002346B4;
}
