/* sym: ?func_00011C90@Object_0006CEE0@@UAEXXZ = 0x0006D770 */
struct Vector3 {
    float x;
    float y;
    float z;
};

int func_000256C0(unsigned int index, int argument);
void func_00118800();
int func_00119540(int group, int index, void *position);
int func_000FE620(int index);
void func_00024620(unsigned int color, float step);

struct Game {
    void func_000127C0(int index, unsigned int value);
};

extern Game *data_0022FCE0;

// A sound by kind: its group and index (group -1: none).
struct Sound_0006D770 {
    int group;
    int index;
};

extern const Sound_0006D770 data_001CC198[];

// The six sounds the class may hold (0x1CC300).
extern const int data_001CC300[6];

// The two points the object starts its move from.
extern Vector3 data_0020C7A0;
extern Vector3 data_0020C7AC;

struct Node {
    void func_00011BE0(Node *node);
    void func_00011C20(Node *node);
    virtual ~Node();
    virtual void func_00011C90();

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

// What the record's entries point at: a kind.
struct Item_0006D770 {
    int kind;
};

// The record at +0x5c: the current entry (+0x4) of the entries at +0x34.
struct Record_0006D770 {
    char unknown_00[4];
    int current;
    char unknown_08[0x2c];
    Item_0006D770 *items[1];
};

// The class whose table is at 0x1CC5D0 (constructor 0x6D9A0, destructor 0x6CEE0; 0x188 bytes).
struct Object_0006CEE0 : Node {
    virtual ~Object_0006CEE0();
    virtual void func_00011C90();

    int unknown_044;
    int unknown_048;
    int kind;
    int unknown_050;
    int third;
    int step;
    Record_0006D770 *record;
    char unknown_060[0x10];
    int *sound;
    char unknown_074[8];
    int timer;
    char unknown_080[0x20];
    Vector3 from;
    Vector3 to;
    int unknown_0b8;
    char unknown_0bc[4];
    int moving;
    int first;
    char unknown_0c8[0xa4];
    int ready;

    void func_0006CF80();
    int func_0006D0E0();
};

// Slot 1 of the table at 0x1CC5D0: step 0 waits for need 8 of its kind and runs func_0006CF80; 1 goes to 2; 2 runs
// func_00118800; 3 plays its sound (0x1CC198); 4 runs func_0006D0E0 and follows the sound of the current entry's kind
// (func_000FE620): with +0xc4 up to 1, once it played (1 or 3) and then stands at 2, starts the move from the points
// at 0x20C7A0 / 0x20C7AC and sets the game's entry 0x197; from 3 on starts it at once. Once func_0006D0E0 says so and
// the sound is over, counts +0x7c down and at 0 fades in (1/60) and takes itself out.
void Object_0006CEE0::func_00011C90()
{
    switch (step) {
    case 0:
        if (func_000256C0(8, kind)) {
            func_0006CF80();
            step++;
        }
        break;
    case 1:
        step = 2;
        break;
    case 2:
        func_00118800();
        step++;
        break;
    case 3:
        if (sound && data_001CC198[*sound].group >= 0)
            func_00119540(data_001CC198[*sound].group, data_001CC198[*sound].index, 0);
        step++;
        break;
    case 4: {
        int done = func_0006D0E0();
        int playing = data_001CC300[record->items[record->current]->kind];
        if (first <= 1) {
            int state = func_000FE620(playing);
            if (state == 1 || state == 3)
                ready = 1;
            if (!moving && ready && state == 2) {
                moving = 1;
                unknown_0b8 = 0;
                to = data_0020C7AC;
                from = data_0020C7A0;
                data_0022FCE0->func_000127C0(0x197, 1);
            }
        } else if (first >= 3) {
            moving = 1;
            unknown_0b8 = 0;
            to = data_0020C7AC;
            from = data_0020C7A0;
        }
        if (done && !func_000FE620(playing)) {
            if (--timer <= 0) {
                func_00024620(0, 0.016666668f);
                func_00011BE0(this);
                func_00011C20(child);
            }
        }
        break;
    }
    }
}
