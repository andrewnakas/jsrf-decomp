/* sym: ?func_00011C90@Object_00109B60@@UAEXXZ = 0x0010A0E0 */
struct Game {
    int func_000127E0(int index);
};

extern Game *data_0022FCE0;

struct Node {
    virtual ~Node();
    virtual void func_00011C90();

    char unknown_04[0x3c];
};

// The direct child of Node (table 0x1D2060, constructor func_00109900, destructor func_00109B60).
struct Object_00109B60 : Node {
    virtual void func_00011C90();

    char unknown_040[0x34];
    int value;
    int current;
    int target;
    int special;
    char unknown_084[8];
    unsigned int state;
    unsigned int timer;
    float alpha;
    float frameAlpha;
    float grow;
    int pulseCount;
    float scale;

    void func_0010A050();
};

// Slot 1: drives the fade, pulse and spin state machine of the rank badge, polling func_0010A050 in states 0 and 2-7.
void Object_00109B60::func_00011C90()
{
    switch (state) {
    case 0:
        if ((unsigned int)data_0022FCE0->func_000127E0(12) > 1) {
            scale = 1.4f;
        }
        state = 2;
    case 2:
        func_0010A050();
        break;
    case 3:
        frameAlpha += 1.0f / 30.0f;
        if (frameAlpha >= 1.0f) {
            frameAlpha = 1.0f;
        }
        alpha += 1.0f / 30.0f;
        grow = alpha;
        if (alpha >= 1.0f) {
            alpha = 1.0f;
            pulseCount = 0;
            state = 5;
        }
        func_0010A050();
        break;
    case 4:
        grow += 1.0f / 30.0f;
        if (grow >= 1.0f) {
            grow = 1.0f;
            pulseCount++;
            timer = 0;
            if (pulseCount < 2) {
                state = 5;
            } else {
                state = 2;
            }
        }
        func_0010A050();
        break;
    case 5:
        timer++;
        if (timer >= 10) {
            timer = 0;
            grow = 0.0f;
            state = 4;
        }
        func_0010A050();
        break;
    case 6:
        alpha -= 1.0f / 30.0f;
        if (alpha <= 0.0f) {
            alpha = 0.0f;
            state = 3;
        }
        func_0010A050();
        break;
    case 7:
        alpha -= 1.0f / 30.0f;
        if (alpha <= 0.0f) {
            alpha = 0.0f;
            state = 2;
        }
        frameAlpha = alpha;
        func_0010A050();
        break;
    case 8:
        alpha += 1.0f / 30.0f;
        frameAlpha += 1.0f / 30.0f;
        if (frameAlpha >= 1.0) {
            frameAlpha = 1.0f;
        }
        if (alpha >= 1.0f) {
            alpha = 1.0f;
        }
        special++;
        if (special >= 9) {
            special = 0;
        }
        timer++;
        if (timer >= 180) {
            alpha = 0.0f;
            grow = 0.0f;
            pulseCount = 0;
            frameAlpha = 1.0f;
            state = 3;
            target = value;
            special = -1;
        }
        break;
    }
}
