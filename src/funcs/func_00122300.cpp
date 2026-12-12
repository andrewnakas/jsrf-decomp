struct Point_001223B0 {
    float x;
    float y;
};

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
    char unknown_0000[0x1dc];
    int layout;
    char unknown_01e0[0xbc4];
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

extern Point_001223B0 data_00225DE8[][15];
extern unsigned int data_00226040[];

// Resets the 15 pieces (func_00122240) and the counters after them; the marks at +0x1114 and +0x10D8 to -1 and
// the level at +0x1084 to 3.
// Retail keeps `this` in ecx across the 15 calls to func_00122240 and stores through ecx afterwards: it was
// compiled seeing that the callee leaves ecx alone. With func_00122240's body in this file (it rides along below)
// the compiler knows that too; with a plain declaration it reloads `this`.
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

// Rides along: the body of src/funcs/func_00122240.cpp. Resets the piece `index` of the own set at +0xDA8 to its
// start position in the layout at +0x1DC (data_00225DE8), scale 10 and the layout's colour (data_00226040); the
// single-piece form of func_001223B0.
void Object_00120420::func_00122240(int index)
{
    pieces[index].id = -1;
    pieces[index].x = data_00225DE8[layout][index].x;
    pieces[index].y = data_00225DE8[layout][index].y;
    pieces[index].scale = 10.0f;
    pieces[index].value_18 = 0;
    pieces[index].value_1c = 0;
    pieces[index].value_20 = 0;
    pieces[index].colors[0] = data_00226040[layout];
    pieces[index].colors[1] = data_00226040[layout];
    pieces[index].colors[2] = data_00226040[layout];
    pieces[index].value_06 = 0;
    pieces[index].value_08 = 0;
    pieces[index].flag = 0;
}
