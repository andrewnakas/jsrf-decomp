/* const: 0x25850 */
/* const: 0x4b0f0 */
/* const: 0x4b0f8 */
/* const: 0x4b100 */
/* const: 0x4b104 */
/* const: 0x4b110 */
/* const: 0x4b114 */
/* const: 0x4b130 */
struct Glyph_001F7088 {
    short code;
    short unknown_02;
};

extern Glyph_001F7088 data_001F7088[];
extern int data_001F8B88;

// The first codes of the five glyph ranges.
extern unsigned short data_001F8B70[5];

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

struct Point_0003D170 {
    float x;
    float y;
};

// A queued character (0x30 bytes): its kind (0 two-byte), texture row, place, size, texture coordinates, scale and
// colour.
struct Char_0003CA20 {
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

// The queue of a level: how many characters each texture row holds and the characters.
struct Queue_0003CA20 {
    int counts[10];
    Char_0003CA20 chars[10][0x140];
    char unknown_25828[0x28];
};

// The text drawer (object 0x1166): its state for two levels.
struct Object_0003D680 {
    char unknown_00000[0x48];
    Queue_0003CA20 queues[2];
    char unknown_4b0e8[8];
    float scale[2];
    unsigned int color[2];
    Point_0003D170 position[2];
    Point_0003D170 origin[2];
    float unknown_4b120[2];
    unsigned int alpha[2];
    int level;

    int func_0003C730(unsigned short code);
    int func_0003C790(int range, short code);
    void func_0003CA20(unsigned short code);
};

// Queues the two-byte character `code` on the current level: finds its glyph (func_0003C730, then the glyph list at
// 0x1F7088 for range 4 or func_0003C790), its texture row and cell, and appends it to that row with the level's
// colour, place, scale and size, unless the row already holds 0x13f characters. A character outside the grid goes
// to row 0 with the whole texture.
// Retail keeps the code in edx across the call to func_0003C730 and compares and passes it from there: it was
// compiled seeing that the callee leaves edx alone. With func_0003C730's body in this file (it rides along below)
// the compiler knows that too; with a plain declaration it reloads the code.
void Object_0003D680::func_0003CA20(unsigned short code)
{
    int column;
    int range = func_0003C730(code);
    if (range == 4) {
        column = -1;
        for (int i = 0; i < data_001F8B88; i++) {
            if ((short)code == data_001F7088[i].code) {
                column = i;
                break;
            }
        }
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
    if (queues[level].counts[row] < 0x13f) {
        Char_0003CA20 *c = &queues[level].chars[row][queues[level].counts[row]];
        c->color = color[level];
        c->origin.x = origin[level].x;
        c->origin.y = origin[level].y;
        c->scale = scale[level];
        c->width = data_001F8B30 * position[level].x;
        c->height = data_001F8B34 * position[level].y;
        c->row = row;
        c->kind = 0;
        if (column != -1) {
            c->left = x * data_001F8B40;
            c->top = y * data_001F8B44;
            c->right = data_001F8B40 + c->left;
            c->bottom = data_001F8B44 + c->top;
        } else {
            c->left = 0.0f;
            c->top = 0.0f;
            c->right = 1.0f;
            c->bottom = 1.0f;
        }
        queues[level].counts[row]++;
    }
}

// Rides along: the body of src/funcs/func_0003C730.cpp. The range a character code falls in by the first codes at
// 0x1F8B70: -1 below the first, 0 to 3 between them, 4 at or above the last. Its callers load `this`; it does not
// use it.
int Object_0003D680::func_0003C730(unsigned short code)
{
    if (code < data_001F8B70[0])
        return -1;
    if (code < data_001F8B70[1])
        return 0;
    if (code < data_001F8B70[2])
        return 1;
    if (code < data_001F8B70[3])
        return 2;
    return code < data_001F8B70[4] ? 3 : 4;
}
