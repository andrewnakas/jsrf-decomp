/* fuzzy: 20.8 */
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
    char unknown_0000[0xda4];
    int value_da4;
    Piece_001223B0 pieces[15];
    int value_1078;
    int value_107c;
    int value_1080;
    int level;
    char unknown_1088[0x50];
    int value_10d8;
    char unknown_10dc[4];
    int value_10e0;
    int value_10e4;
    int value_10e8;
    int value_10ec;
    int value_10f0;
    int value_10f4;
    int value_10f8;
    int value_10fc;
    int value_1100;
    int value_1104;
    int value_1108;
    int value_110c;
    char unknown_1110[4];
    int value_1114;
    unsigned char value_1118;
    char unknown_1119;
    unsigned short value_111a;
    unsigned short value_111c;
    unsigned short value_111e;

    void func_00122240(int index);
    void func_00122300();
};

// Resets the 15 pieces (func_00122240) and the counters after them; the marks at +0x1114 and +0x10D8 to -1 and
// the level at +0x1084 to 3.
// Non-matching: retail keeps `this` in ecx across the 15 calls to func_00122240 (that callee leaves ecx alone) and
// stores through ecx afterwards; the compiler cannot assume a thiscall keeps ecx, so this C++ reloads `this`.
void Object_00120420::func_00122300()
{
    for (int i = 0; i < 15; i++) {
        func_00122240(i);
    }
    value_da4 = 0;
    value_10e0 = 0;
    value_10e4 = 0;
    value_10e8 = 0;
    value_10ec = 0;
    value_10f0 = 0;
    value_10f4 = 0;
    value_1108 = 0;
    value_110c = 0;
    value_1118 = 0;
    value_111a = 0;
    value_111c = 0;
    value_111e = 0;
    value_1078 = 0;
    value_107c = 0;
    value_1080 = 0;
    value_1104 = 0;
    value_1100 = 0;
    value_10fc = 0;
    value_10f8 = 0;
    value_1114 = -1;
    value_10d8 = -1;
    level = 3;
}
