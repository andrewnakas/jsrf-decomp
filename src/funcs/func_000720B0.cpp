/* sym: ?func_00011C90@Object_00072710@@UAEXXZ = 0x000720B0 */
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

int func_00024650();

struct Object_00072710 : Node {
    virtual ~Object_00072710();
    virtual void func_00011C90();
    virtual void func_00011C80(int argument);

    unsigned int state;
    float time;
    float heights[10];
    float alpha;
    float fade;
    float speed;
    unsigned int minutes;
    unsigned int seconds;
    unsigned int frames;

    void Lower(float *height)
    {
        if (*height > -1100.0f) {
            *height -= speed;
        }
    }
};

// Slot 1 of the table at 0x1CCAE0: the credits roll. Every state but 0 counts frames into seconds and minutes and
// advances the time by 0.8. State 0 resets the clock, the fade and the ten line heights (960 + 1024 * i) and goes to 1;
// 1 lowers each line still above -1100 by the speed and goes to 2 at time 10728; 2 raises the fade by 2 up to 255 and
// goes to 3 at time 11064; 3 lowers the alpha by 3 and at 0 goes to 5; 4 goes to 5 once func_00024650 says so.
void Object_00072710::func_00011C90()
{
    if (3088.0f <= time && 5111.0f > time) {
        speed = 0.8f;
    } else if (5111.0f <= time) {
        speed = 0.8f;
    } else {
        speed = 0.8f;
    }
    if (state != 0) {
        if (++frames >= 60) {
            frames = 0;
            if (++seconds >= 60) {
                seconds = 0;
                minutes++;
            }
        }
        time += 0.8f;
    }
    switch (state) {
    case 0:
        time = 0;
        frames = 0;
        seconds = 0;
        minutes = 0;
        fade = 0;
        heights[0] = 960.0f;
        heights[1] = 1984.0f;
        heights[2] = 3008.0f;
        heights[3] = 4032.0f;
        heights[4] = 5056.0f;
        heights[5] = 6080.0f;
        heights[6] = 7104.0f;
        heights[7] = 8128.0f;
        heights[8] = 9152.0f;
        heights[9] = 10176.0f;
        alpha = 255.0f;
        state = 1;
        break;
    case 1:
        Lower(&heights[0]);
        Lower(&heights[1]);
        Lower(&heights[2]);
        Lower(&heights[3]);
        Lower(&heights[4]);
        Lower(&heights[5]);
        Lower(&heights[6]);
        Lower(&heights[7]);
        Lower(&heights[8]);
        Lower(&heights[9]);
        if (time >= 10728.0f) {
            state = 2;
        }
        break;
    case 2:
        if (fade < 255.0f) {
            fade += 2.0f;
            if (fade >= 255.0f) {
                fade = 255.0f;
            }
        } else {
            fade = 255.0f;
        }
        if (time >= 11064.0f) {
            state = 3;
        }
        break;
    case 3:
        alpha -= 3.0f;
        if (alpha <= 0.0f) {
            alpha = 0;
            state = 5;
        }
        break;
    case 4:
        if (func_00024650()) {
            state = 5;
        }
        break;
    }
}
