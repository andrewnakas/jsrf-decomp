/* const: 0x4b100 */
/* const: 0x4b130 */
// 0x9c 8-byte records at 0x1F8640: a character code, its cell (from 1), and its width (-1 in +4: no glyph).
struct Record_001F8640 {
    short code;
    unsigned short cell;
    short unknown_04;
    short width;
};

extern Record_001F8640 data_001F8640[0x9c];
extern unsigned short data_001F8B7A;
extern int data_001F8B54;
extern int data_001F8B48;
extern float data_001F8B58;

struct Point_0003D170 {
    float x;
    float y;
};

// The text object (object 0x1166).
struct Object_0003D680 {
    char unknown_00000[0x4b0f0];
    float scales[2];
    unsigned int color[2];
    Point_0003D170 position[2];
    Point_0003D170 origin[2];
    float unknown_4b120[2];
    unsigned int alpha[2];
    int level;

    int func_0003C860(int guess, short code);
    float func_0003D2D0(unsigned short code);
};

// The width of a character: its record's width when it has one in the rows of the font (cells per row at 0x1F8B54,
// rows at 0x1F8B48), otherwise the default at 0x1F8B58, times +0x4b100 of the current level and 0.76. The row stays
// unset when the code has no record, as in retail.
float Object_0003D680::func_0003D2D0(unsigned short code)
{
    int column = code - data_001F8B7A;
    int index = func_0003C860(column, code);
    int row;
    if (index != -1) {
        row = (data_001F8640[index].cell - 1) / data_001F8B54;
        column = (data_001F8640[index].cell - 1) % data_001F8B54;
    }
    if (row < data_001F8B48 && column != -1 && data_001F8640[index].unknown_04 != -1) {
        int width = data_001F8640[index].width;
        // FAKEMATCH: both arms are the same; the test only adds a use of width and level, and the compiler drops it.
        // It steers scratch registers: retail loads the width into ecx (movsx at 0x3D324) and the level of the last
        // return into edx (0x3D34C). A single return gives eax and ecx.
        if (width == level)
            return width * position[level].x * 0.76f;
        return width * position[level].x * 0.76f;
    }
    return data_001F8B58 * position[level].x * 0.76f;
}
