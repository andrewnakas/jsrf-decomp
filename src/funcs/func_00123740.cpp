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
    char unknown_01e0[0xbc8];
    Piece_001223B0 pieces[15];
    char unknown_1078[0xa6];
    unsigned short value_111e;

    void func_00122240(int index);
    void func_00123740(int index, int id);
};

extern Point_001223B0 data_00225DE8[][15];
extern unsigned int data_00226040[];

// Gives the piece `index` the id `id`, first resetting it (func_00122240) when it had none (a negative id); clears
// its flag and +0x06 and copies +0x111E into its +0x08.
// Retail keeps `this` in ecx across the call to func_00122240 and reads +0x111E through it afterwards: it was
// compiled seeing that the callee leaves ecx alone. With func_00122240's body in this file (it rides along below)
// the compiler knows that too; with a plain declaration it reloads `this`.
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
