/* sym: ?func_00011C90@Object_0010D820@@UAEXXZ = 0x0010DA30 */
struct Node {
    virtual ~Node();
    virtual void func_00011C90();
    virtual void func_00011C90_1();
    virtual void func_00011C80(int argument);

    unsigned int flags;
    int id;
    unsigned int mask;
    float depth;
    char unknown_14[0x2c];
};

struct Game {
    void *func_000128C0(int id);
    int func_000127E0(int index);
};

extern Game *data_0022FCE0;

struct Object_00107FE0 {
    int func_00107AB0();
    int func_001084E0(int index);
    void func_00108640(int index, int value);
};

struct Sprite_0010D820 {
    short unknown_00;
    short frameCount;
};

void func_001071C0(unsigned int id, int first, int second, float third);
void func_001087D0(int handle, unsigned int count, int *values, int value);

struct Object_0010D820 : Node {
    virtual ~Object_0010D820();
    virtual void func_00011C90();

    char unknown_040[8];
    Sprite_0010D820 *sprite;
    float frame;
    char unknown_050[0x68];
    int count;
    int shown;
    int last;
    int unknown_c4;
    int unknown_c8;
    int unknown_cc;
    int digits[2];
    int value_d8;
    int value_dc;
    float scale;
    char unknown_0e4[8];
    int state;
    unsigned int timer;
    float position[3];
    int ownerId;
};

// Updates the count from the owner, spawns icons when it changes, updates the two digits, and advances the state.
void Object_0010D820::func_00011C90()
{
    Object_00107FE0 *owner = (Object_00107FE0 *)data_0022FCE0->func_000128C0(ownerId);
    count = owner->func_001084E0(5);
    if (shown != count) {
        if (shown < count) {
            unknown_c4 = count - shown;
            for (int i = 0; i < unknown_c4; i++) {
                func_001071C0(ownerId, 0, 0, 30.0f - (float)i * 40.0f);
            }
        } else {
            unknown_c8 = shown - count;
            if (unknown_c8 == 1) {
                func_001071C0(ownerId, 1, 3, 0.0f);
            } else {
                unknown_c8 /= 5;
                for (int i = 0; i < unknown_c8; i++) {
                    func_001071C0(ownerId, 1, 3, (float)i * 60.0f);
                }
            }
        }
        shown = count;
    }
    func_001087D0(count, 2, digits, 0);
    switch (state) {
    case 0:
        value_dc = owner->func_00107AB0();
        if ((unsigned int)data_0022FCE0->func_000127E0(0xc) > 1) {
            scale = 1.4f;
        }
        timer = 0;
        state = 1;
    case 1:
        if (unknown_cc != 0) {
            timer++;
            if (timer >= 30) {
                if (count < value_d8) {
                    shown++;
                    count++;
                    owner->func_00108640(5, count);
                    unknown_cc--;
                } else {
                    unknown_cc = 0;
                }
                timer = 0;
            }
        }
        break;
    case 2:
        frame += 1.0f;
        if (frame > (float)sprite->frameCount - 1.0f) {
            frame = 0.0f;
            state = 1;
        }
        break;
    }
}
