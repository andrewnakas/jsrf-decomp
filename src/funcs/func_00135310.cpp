// Member slot of the 0x1DE828 class (0x38 bytes); the number at +0xc (-1 for none).
struct Slot_00135310 {
    char unknown_00[0xc];
    int number;
    char unknown_10[0x28];
};

struct Object_00134880 {
    char unknown_000[0x54c];
    Slot_00135310 slots[4];

    void func_00135310(int port);
};

extern int data_0022C790[];

void func_0003D610(float x, float y, float scale, unsigned int color, float width, float height, int text);

// Member of the 0x1DE828 class: draws "NO." (in full-width letters) and the port's number plus 1 (+0xc of its
// slot) in up to three digits from data_0022C790 at x 426, 446 and 466, on the port's line (100 + 102 per port);
// a row of dashes when the number is negative.
void Object_00134880::func_00135310(int port)
{
    float y = port * 102.0f;
    y += 100.0f;
    int number = slots[port].number;
    if (number < 0) {
        func_0003D610(360.0f, y, 5.0f, 0xffb40000, 0.8f, 0.8f, (int)"-----------");
        return;
    }
    number++;
    int hundreds;
    int tens;
    int units;
    if (number >= 100) {
        hundreds = number / 100;
        tens = (number - hundreds * 100) / 10;
        units = number - (tens + hundreds * 10) * 10;
    } else {
        hundreds = 0;
        if (number >= 10) {
            tens = number / 10;
            units = number - tens * 10;
        } else {
            tens = 0;
            units = number & 0xf;
        }
    }
    func_0003D610(360.0f, y, 5.0f, 0xffb40000, 0.8f, 0.8f, (int)"\x82m\x82n.");
    int shown = 0;
    if (hundreds > 0) {
        func_0003D610(426.0f, y, 5.0f, 0xffb40000, 0.8f, 0.8f, data_0022C790[hundreds]);
        shown = 1;
    }
    if (tens > 0 || shown) {
        func_0003D610(446.0f, y, 5.0f, 0xffb40000, 0.8f, 0.8f, data_0022C790[tens]);
    }
    func_0003D610(466.0f, y, 5.0f, 0xffb40000, 0.8f, 0.8f, data_0022C790[units]);
}
