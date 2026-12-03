/* const: 0x4b100 */
/* const: 0x4b110 */
/* const: 0x4b130 */
int func_0017C6EB(const char *text);
void func_001087D0(int handle, unsigned int count, int *values, int value);

struct Object_00039BE0 {
    int func_00039FD0();
};

extern Object_00039BE0 data_001EFFB0;

struct Object_00043700 {
    int func_00043700();
};

extern Object_00043700 data_001FC724;

extern float data_001F8B30;

struct Node {
    Node(Node *owner, int id, unsigned int flags);
    virtual ~Node();
    virtual void func_00011C90();
    virtual void func_00011C90_1();
    virtual void func_00011C80(int argument);
    virtual void func_00011C90_2();
    virtual void func_00011C90_3();
    virtual void func_00011C80_1(int argument);
    virtual void func_00011C90_4();
    virtual void func_00011C90_5();
    virtual void func_00011C80_2(int argument);
    virtual void func_00011C90_6();
    virtual void func_00011C90_7();
    virtual void func_00011C80_3(int argument);
    virtual void func_00011C90_8();
    virtual void func_00011C90_9();
    virtual void func_00011C80_4(int argument);

    unsigned int flags;
    int id;
    unsigned int mask;
    float depth;
    int sortKey;
    char unknown_18[0xc];
    Node *parent;
    Node *child;
    Node *previous;
    Node *next;
    char unknown_34[0x10];
};

struct Point_0003D170 {
    float x;
    float y;
};

// The text drawer (object 0x1166): its state for two levels.
struct Object_0003D680 : Node {
    char unknown_00044[0x4b0bc];
    Point_0003D170 position[2];
    Point_0003D170 origin[2];
    char unknown_4b120[0x10];
    int level;

    void func_0003CA20(unsigned short code);
    float func_0003CBC0(unsigned short code);
    int func_0003CE10(const char *text);
};

// Called by func_0003CF20: reads the two-digit number at `text`, takes func_00039FD0 of 0x1EFFB0 off it (at least 0)
// and draws its digits (func_001087D0, -1 for a missing one) at the current level: as full-width characters
// (func_0003CA20, 26 x the width +0x4b100 ahead, then twice the width back) when func_00043700 of 0x1FC724 gives 0,
// otherwise as plain ones (func_0003CBC0, its advance ahead, then four times the width back). Returns the number.
int Object_0003D680::func_0003CE10(const char *text)
{
    char number[3];
    number[0] = text[0];
    number[1] = text[1];
    number[2] = 0;
    int value = func_0017C6EB(number);
    value -= data_001EFFB0.func_00039FD0();
    if (value < 0)
        value = 0;
    int digits[2];
    func_001087D0(value, 2, digits, -1);
    for (int i = 0; i < 2; i++) {
        if (digits[i] >= 0) {
            if (data_001FC724.func_00043700() == 0) {
                func_0003CA20(digits[i] + 0x824f);
                origin[level].x += data_001F8B30 * position[level].x;
                origin[level].x -= position[level].x * 2;
            } else {
                char character = digits[i] + '0';
                float advance = func_0003CBC0(character);
                origin[level].x += advance;
                origin[level].x -= position[level].x * 4.0f;
            }
        }
    }
    return value;
}
