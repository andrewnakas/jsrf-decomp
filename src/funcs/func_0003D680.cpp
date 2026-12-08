/* const: 0x4b100 */
/* const: 0x4b104 */
extern float data_001F8B30;
extern float data_001F8B58;
extern const float data_001CA480;
extern const float data_001CA484;
extern const float data_001CA48C;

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

    float func_0003D2D0(unsigned short code);
    float func_0003D680(float factor, const char *text);
};

// The width of a text at `factor`: two-byte characters (0x80-0x9f) count the wide width at 0x1F8B30, "$" escapes
// ("$c" takes one more byte) count nothing, spaces the default width at 0x1F8B58, the others their advance
// (func_0003D2D0); measured with the level-0 position at (1, 1).
float Object_0003D680::func_0003D680(float factor, const char *text)
{
    float width = 0.0f;
    float x = position[0].x;
    float y = position[0].y;
    position[0].x = 1.0f;
    position[0].y = 1.0f;
    while (*text) {
        unsigned short code = *text++;
        code &= 0xff;
        if (code >= 0x80 && code < 0xa0) {
            text++;
            width = data_001F8B30 + width - data_001CA48C;
        } else if (code == '$') {
            char next = *text++;
            if (next == 'c') {
                text++;
            }
        } else {
            float advance;
            if (code != ' ') {
                advance = func_0003D2D0(code);
            } else {
                advance = data_001CA480 * data_001F8B58;
            }
            width = advance + width - data_001CA484;
        }
    }
    float result = width * factor;
    position[0].x = x;
    position[0].y = y;
    return result;
}
