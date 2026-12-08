/* const: 0x4b100 */
/* const: 0x4b130 */
// 0x9c 8-byte records at 0x1F8640, each starting with a character code.
struct Record_001F8640 {
    short code;
    unsigned short unknown_02;
    short unknown_04;
    short unknown_06;
};

extern Record_001F8640 data_001F8640[0x9c];
// The two groups of 0x28 bytes at 0x1F8B20: how many entries and the first one's index.
struct Group_0003C150 {
    int count;
    int first;
    char unknown_08[0x20];
};

extern Group_0003C150 data_001F8B20[2];
extern int data_001F8B2C;
extern float data_001F8B30;
extern float data_001F8B34;
extern int data_001F8B38;
extern float data_001F8B40;
extern float data_001F8B44;
extern int data_001F8B48;
extern float data_001F8B50;
extern int data_001F8B54;
extern float data_001F8B58;
extern float data_001F8B5C;
extern int data_001F8B60;
extern float data_001F8B68;
extern float data_001F8B6C;
extern unsigned short data_001F8B7A;

// Where a character sits in the font textures: the kind (1 one-byte, 0 two-byte), the texture row, its size and
// its texture coordinates.
struct Box_0003D370 {
    int kind;
    int row;
    char unknown_08[8];
    float width;
    float height;
    float left;
    float top;
    float right;
    float bottom;
};

struct Point_0003D170 {
    float x;
    float y;
};

// The text drawer (object 0x1166): its state for two levels.
struct Object_0003D680 {
    char unknown_00000[0x4b0f0];
    float scale[2];
    unsigned int color[2];
    Point_0003D170 position[2];
    Point_0003D170 origin[2];
    float unknown_4b120[2];
    unsigned int alpha[2];
    int level;

    int func_0003C730(unsigned short code);
    int func_0003C790(int range, short code);
    int func_0003C830(short code);
    int func_0003C860(int guess, short code);
    void func_0003D370(const char *text, Box_0003D370 *box);
};

// Fills `box` for the first character of a text: one-byte characters from the records at 0x1F8640 (their cell,
// left edge and width), two-byte ones (0x80 and up) from func_0003C730 / func_0003C830 / func_0003C790; a character
// outside the grid gets the whole texture.
void Object_0003D680::func_0003D370(const char *text, Box_0003D370 *box)
{
    if (*text) {
        unsigned short code = *text++;
        code &= 0xff;
        if (code < 0x80) {
            int column = code - data_001F8B7A;
            int index = func_0003C860(column, code);
            int row = 0;
            int x;
            int y;
            if (index != -1) {
                int cell = data_001F8640[index].unknown_02 - 1;
                row = cell / data_001F8B54;
                column = cell % data_001F8B54;
                y = column / data_001F8B60;
                x = column % data_001F8B60;
            }
            if (row >= data_001F8B48) {
                column = -1;
                row = 0;
            }
            box->row = row;
            box->kind = 1;
            if (column != -1) {
                short left = data_001F8640[index].unknown_04;
                if (left == -1) {
                    box->width = data_001F8B58 * 0.76f;
                    box->left = x * data_001F8B68;
                    box->right = box->left + data_001F8B68;
                } else {
                    float unit = 1.0f / data_001F8B50;
                    float start = left * unit;
                    float end = data_001F8640[index].unknown_06 * unit;
                    box->width = data_001F8640[index].unknown_06 * position[level].x * 0.76f;
                    box->left = start;
                    box->right = end + start;
                }
                box->height = data_001F8B5C * 0.76f;
                box->top = y * data_001F8B6C;
                box->bottom = box->top + data_001F8B6C;
            } else {
                box->width = data_001F8B58 * 0.76f;
                box->height = data_001F8B5C * 0.76f;
                box->left = 0.0f;
                box->right = 0.0f;
                box->top = 1.0f;
                box->bottom = 1.0f;
            }
        } else {
            unsigned short low = *text;
            low &= 0xff;
            code = code << 8 | low;
            int column;
            int range = func_0003C730(code);
            if (range == 4) {
                column = func_0003C830(code);
            } else if (range == -1) {
                column = -1;
            } else {
                column = func_0003C790(range, code);
            }
            int row = 0;
            int x;
            int y;
            if (column != -1) {
                row = column / data_001F8B2C;
                column = column % data_001F8B2C;
                y = column / data_001F8B38;
                x = column % data_001F8B38;
            }
            if (row >= data_001F8B20[0].count) {
                column = -1;
                row = 0;
            }
            box->width = data_001F8B30;
            box->height = data_001F8B34;
            box->row = row;
            box->kind = 0;
            if (column != -1) {
                box->left = x * data_001F8B40;
                box->top = y * data_001F8B44;
                box->right = data_001F8B40 + box->left;
                box->bottom = data_001F8B44 + box->top;
            } else {
                box->top = 0.0f;
                box->right = 1.0f;
                box->left = 0.0f;
                box->bottom = 1.0f;
            }
        }
    }
}
