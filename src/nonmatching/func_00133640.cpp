/* fuzzy: 94.0 */
struct Object_00120420 {
    char unknown_000[0xb44];
    int area;
    int stage;
    int level;

    void func_00133640();
};

extern int data_0022C608[];

void func_0003D610(float x, float y, float scale, unsigned int color, float width, float height, int text);

// Draws the number (area * 4 + level) * 7 + stage + 1 (+0xb44, +0xb4c, +0xb48) as three digits from data_0022C608
// at (344, 409), 12 apart, in white at 0.8 by 0.5.
void Object_00120420::func_00133640()
{
    int value = (area * 4 + level) * 7 + stage + 1;
    int hundreds;
    int tens = 0;
    int ones;
    if (value >= 100) {
        hundreds = value / 100;
        tens = (value - hundreds * 100) / 10;
        ones = value - (tens + hundreds * 10) * 10;
    } else {
        hundreds = 0;
        if (value >= 10) {
            tens = value / 10;
            ones = value - tens * 10;
        } else {
            ones = value & 0xf;
        }
    }
    func_0003D610(344.0f, 409.0f, 1.0f, 0xffffffff, 0.8f, 0.5f, data_0022C608[hundreds]);
    func_0003D610(356.0f, 409.0f, 1.0f, 0xffffffff, 0.8f, 0.5f, data_0022C608[tens]);
    func_0003D610(368.0f, 409.0f, 1.0f, 0xffffffff, 0.8f, 0.5f, data_0022C608[ones]);
}
