/* fuzzy: 74.5 */
struct Object_00120420 {
    char unknown_0000[0x90d];
    unsigned char owned[0x118];
    unsigned char badges[0x11b];
    int kind;
    char unknown_0b44[4];
    int row;
    int column;
    char unknown_0b50[0x3608];
    float fade;

    void func_00133450();
};

extern char data_001DE168[];
extern int data_0022C608[];
extern int data_0022C630[];

void func_0003D610(float x, float y, float scale, unsigned int color, float width, float height, int text);

// Draws the number of the selected piece (kind * 28 + row * 7 + column + 1) as three digits at (336..360, 412)
// after the label at data_001DE168, faded in by +0x4158 while it is below 1, and its badge at x 392 when the
// piece is owned.
void Object_00120420::func_00133450()
{
    unsigned int color;
    unsigned int badgeColor;
    if (fade >= 1.0f) {
        color = 0xffffffff;
        badgeColor = 0xff00ff00;
    } else {
        badgeColor = (int)(fade * 255.0f) << 24;
        color = badgeColor | 0xffffff;
        badgeColor |= 0xff00;
    }
    int line = row;
    if (line >= 0 && line <= 6) {
        int number = (kind * 4 + column) * 7 + line + 1;
        int hundreds;
        int ones;
        int tens;
        if (number >= 100) {
            hundreds = number / 100;
            tens = (number - number / 100 * 100) / 10;
            ones = number - (hundreds * 10 + tens) * 10;
        } else {
            hundreds = 0;
            if (number >= 10) {
                tens = number / 10;
                ones = number - tens * 10;
            } else {
                tens = 0;
                ones = number & 0xf;
            }
        }
        func_0003D610(304.0f, 412.0f, 1.0f, color, 0.8f, 0.6f, (int)data_001DE168);
        func_0003D610(336.0f, 412.0f, 1.0f, color, 0.8f, 0.6f, data_0022C608[hundreds]);
        func_0003D610(348.0f, 412.0f, 1.0f, color, 0.8f, 0.6f, data_0022C608[tens]);
        func_0003D610(360.0f, 412.0f, 1.0f, color, 0.8f, 0.6f, data_0022C608[ones]);
        if (owned[number]) {
            func_0003D610(392.0f, 412.0f, 1.0f, badgeColor, 1.0f, 0.6f, data_0022C630[badges[number]]);
        }
    }
}
