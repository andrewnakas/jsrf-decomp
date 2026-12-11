/* fuzzy: 46.8 */
// One of the 15 pieces of a player (0x30 bytes).
struct Piece_001223B0 {
    int id;
    unsigned char flag;
    char unknown_05;
    unsigned short value_06;
    unsigned short value_08;
    char unknown_0a[2];
    float x;
    float y;
    float scale;
    int value_18;
    int value_1c;
    int value_20;
    unsigned int colors[3];
};

struct Object_00120420 {
    char unknown_0000[0xda8];
    Piece_001223B0 pieces[15];
    char unknown_1078[0xa6];
    unsigned short value_111e;

    void func_00122240(int index);
    void func_00123740(int index, int id);
};

// Gives the piece `index` the id `id`, first resetting it (func_00122240) when it had none (a negative id); clears
// its flag and +0x06 and copies +0x111E into its +0x08.
// Non-matching: retail keeps `this` in ecx across the call to func_00122240 (that callee leaves ecx alone) and
// reads +0x111E through it afterwards; the compiler cannot assume a thiscall keeps ecx, so this C++ reloads `this`.
void Object_00120420::func_00123740(int index, int id)
{
    if (pieces[index].id < 0) {
        func_00122240(index);
    }
    pieces[index].id = id;
    pieces[index].value_06 = 0;
    pieces[index].flag = 0;
    pieces[index].value_08 = value_111e;
}
