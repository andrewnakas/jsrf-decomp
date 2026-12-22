/* fuzzy: 90.7 */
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
    float scale() { return position[level].x; }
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
    if (row < data_001F8B48 && column != -1 && data_001F8640[index].unknown_04 != -1)
    {
        // FAKEMATCH: the volatile reads of level steer the fmul operand order: retail loads the width (fild at
        // 0x3D336) and the default (fld [0x1F8B58] at 0x3D352) and multiplies by the scale from memory (fmul
        // [edi+eax*8+0x4b100] at 0x3D33A, 0x3D358); through scale() the scale is loaded first. Left: the width temp
        // and the second level read swap ecx/edx.
        int w = data_001F8640[index].width;
        return w * position[*(volatile int *)&level].x * 0.76f;
    }
    // FAKEMATCH: same steer as above.
    return data_001F8B58 * position[*(volatile int *)&level].x * 0.76f;
}
