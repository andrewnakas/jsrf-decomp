/* const: 0x12c98 */
/* const: 0x25850 */
/* const: 0x4b0f0 */
/* const: 0x4b0f8 */
/* const: 0x4b110 */
/* const: 0x4b114 */
/* const: 0x4b100 */
/* const: 0x4b104 */
/* const: 0x12c70 */
/* const: 0x4b130 */
// 0x9c 8-byte records at 0x1F8640, each starting with a character code.
struct Record_001F8640 {
    short code;
    unsigned short unknown_02;
    short unknown_04;
    short unknown_06;
};

extern Record_001F8640 data_001F8640[0x9c];
extern int data_001F8B20;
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
extern unsigned short data_001F8B7C;
extern int data_001F8B98;

struct Point_0003D170 {
    float x;
    float y;
};

// A queued character (0x30 bytes): the kind (1 one-byte), the texture row, the origin, its size and texture
// coordinates, the scale and the colour.
struct Box_0003CBC0 {
    int kind;
    int row;
    Point_0003D170 origin;
    float width;
    float height;
    float left;
    float top;
    float right;
    float bottom;
    float scale;
    unsigned int color;
};

// The characters queued for one level: how many per texture row and the boxes of each row.
struct Queue_0003CBC0 {
    int counts[10];
    Box_0003CBC0 boxes[10][0x140];
    char unknown_25828[0x28];
};

// The text drawer (object 0x1166): its queues and its state for two levels.
struct Object_0003D680 {
    char unknown_00000[0x12c70];
    Queue_0003CBC0 queues[1];
    char unknown_384c0[0x12c30];
    float scale[2];
    unsigned int color[2];
    Point_0003D170 position[2];
    Point_0003D170 origin[2];
    float unknown_4b120[2];
    unsigned int alpha[2];
    int level;

    int func_0003C860(int guess, short code);
    float func_0003CBC0(unsigned short code);
};

// The index of the record holding a character code, searching outward from `guess` (above it first), or -1. Its
// callers load `this`; it does not use it.
int Object_0003D680::func_0003C860(int guess, short code)
{
    int result = -1;
    for (int i = 0; i < 0x9c; i++) {
        if (guess + i < 0x9c && code == data_001F8640[guess + i].code) {
            result = guess + i;
            break;
        }
        if (guess - i > 0 && code == data_001F8640[guess - i].code) {
            result = guess - i;
            break;
        }
    }
    return result;
}

// Queues one-byte character `code` (codes from 0x80 are looked up past the second base at 0x1F8B7C) in the current
// level's row for its cell: the level's origin, scale and colour, the size from the records at 0x1F8640 and its
// texture coordinates (the whole texture for a character outside the grid). Returns the box's width, or 0 when the
// row already holds 0x13f characters.
float Object_0003D680::func_0003CBC0(unsigned short code)
{
    float result = 0.0f;
    int column;
    if (code < 0x80)
        column = code - data_001F8B7A;
    else
        column = code - data_001F8B7C + data_001F8B98;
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
    int count = queues[level].counts[row];
    if (count < 0x13f) {
        Box_0003CBC0 *box = &queues[level].boxes[row][count];
        box->color = color[level];
        box->origin.x = origin[level].x;
        box->origin.y = origin[level].y;
        box->scale = scale[level];
        box->row = row;
        box->kind = 1;
        if (column != -1) {
            short left = data_001F8640[index].unknown_04;
            if (left == -1) {
                box->width = data_001F8B58 * position[level].x * 0.76f;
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
            box->height = data_001F8B5C * position[level].y * 0.76f;
            box->top = y * data_001F8B6C;
            box->bottom = box->top + data_001F8B6C;
        } else {
            box->width = data_001F8B58 * position[level].x * 0.76f;
            box->height = data_001F8B5C * position[level].y * 0.76f;
            box->left = 0.0f;
            box->right = 0.0f;
            box->top = 1.0f;
            box->bottom = 1.0f;
        }
        queues[level].counts[row]++;
        result = box->width;
    }
    return result;
}
