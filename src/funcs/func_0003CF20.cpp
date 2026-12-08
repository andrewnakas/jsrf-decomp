/* const: 0x4b100 */
/* const: 0x4b104 */
/* const: 0x4b110 */
/* const: 0x4b114 */
/* const: 0x4b120 */
/* const: 0x4b130 */
extern float data_001F8B30;
extern float data_001F8B34;
extern float data_001F8B58;

// atoi.
int func_0017C743(const char *text);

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

    void func_0003C8D0(int code);
    void func_0003CA20(unsigned short code);
    float func_0003CBC0(unsigned short code);
    int func_0003CE10(const char *text);
    void func_0003CF20(const char *text);
};

// Lays out a text at the cursor (+0x4b110) of the current level: two-byte characters (0x80-0x9f; 0x8140 is a wide
// space) through func_0003CA20, the others through func_0003CBC0, spaces as the default width. "$" escapes: "$$" a
// dollar, "$c<digit>" a colour (func_0003C8D0), "$g.." func_0003CE10, "$n" a new line, "$x<3 digits>" the cursor x.
void Object_0003D680::func_0003CF20(const char *text)
{
    while (*text) {
        unsigned short code = *text++;
        code &= 0xff;
        if (code >= 0x80 && code < 0xa0) {
            unsigned short low = *text++;
            low &= 0xff;
            code = code << 8 | low;
            if (code != 0x8140) {
                func_0003CA20(code);
            }
            origin[level].x += data_001F8B30 * position[level].x;
            origin[level].x -= position[level].x * 2.0f;
        } else if (code == '$') {
            char next = *text++;
            switch (next) {
            case 'c':
                func_0003C8D0(*text - '0');
                text++;
                break;
            case 'n':
                origin[level].x = unknown_4b120[level];
                origin[level].y += data_001F8B34 * position[level].y;
                break;
            case 'x': {
                char digits[5];
                digits[0] = *text++;
                digits[1] = *text++;
                digits[2] = *text++;
                digits[4] = 0;
                origin[level].x = func_0017C743(digits);
                break;
            }
            case 'g':
                func_0003CE10(text);
                text += 2;
                break;
            case '$': {
                float advance = func_0003CBC0(next & 0xff);
                origin[level].x += advance;
                origin[level].x -= position[level].x * 4.0f;
                break;
            }
            }
        } else if (code != ' ') {
            float advance = func_0003CBC0(code);
            origin[level].x += advance;
            origin[level].x -= position[level].x * 4.0f;
        } else {
            origin[level].x += data_001F8B58 * position[level].x * 0.532f;
        }
    }
}
