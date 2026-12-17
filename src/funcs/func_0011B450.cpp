/* sym: ??0Object_0011AC40@@QAE@PAUNode@@HI@Z = 0x0011B450 */
/* sym: ??0Node@@QAE@PAU0@HI@Z = 0x00012100 */
/* sym: ??1Object_0011AC40@@UAE@XZ = 0x0011AC40 */
/* sym: ??1Node@@UAE@XZ = 0x00011000 */
/* sym: ?func_00011C90@Object_0011AC40@@UAEXXZ = 0x0011BA00 */
/* sym: ?func_00011C80@Object_0011AC40@@UAEXH@Z = 0x0011AC50 */
/* sym: ?func_00011C90_4@Object_0011AC40@@UAEXXZ = 0x000AECC0 */
/* sym: ?func_00011C80_2@Object_0011AC40@@UAEXH@Z = 0x000B3DE0 */
/* sym: ?func_00011C90_8@Object_0011AC40@@UAEXXZ = 0x000AECC0 */
/* sym: ?func_00011C80_4@Object_0011AC40@@UAEXH@Z = 0x000B3DE0 */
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

struct Vector3 {
    float x;
    float y;
    float z;
};

struct Sprite_0011B450 {
    char unknown_00[0x24];
    unsigned int flags;
};

struct Game {
    void func_000127C0(int index, unsigned int value);
    int func_000127E0(int index);
};

struct Object_0011B240 {
    void func_0011B240();
};

extern Game *data_0022FCE0;
extern Vector3 data_00220A58;
extern int data_0021C510[];

void *func_00025700(unsigned int index, int first, int second, int third);
void func_00024600(int colour);
void func_00024620(unsigned int colour, float time);

// One of the 24 menu entries.
struct Entry_0011B450 {
    int index;
    int unknown_04;
    int enabled;
    char unknown_0c[0x14];
};

struct Pair_0011B450 {
    int first;
    int second;
};

// The class whose table is at 0x1D7D00: overrides slots 1, 3, 7, 9, 13, 15 of Node.
struct Object_0011AC40 : Node {
    Object_0011AC40(Node *owner, int id, unsigned int flags);
    virtual ~Object_0011AC40();
    virtual void func_00011C90();
    virtual void func_00011C80(int argument);
    virtual void func_00011C90_4();
    virtual void func_00011C80_2(int argument);
    virtual void func_00011C90_8();
    virtual void func_00011C80_4(int argument);

    unsigned int state;
    int value_48;
    Vector3 position;
    int kind;
    int current;
    Sprite_0011B450 *models[24];
    Sprite_0011B450 *parts[7];
    Sprite_0011B450 *model_dc;
    void *values;
    Entry_0011B450 entries[24];
    Pair_0011B450 pairs[10];
};

// Sets game value 0x1af to 0, takes the default position and the kind for game value 0xd (data_0021C510), fills the
// entries (func_0011B240) and starts on the entry of that kind when it is enabled, else on the first enabled one
// (game value 0x1ac); clears the ten pairs at +0x3e4 to (0, 15) but for -1 in pairs 4 and 5, creates the 24 entry
// models (0xd6 on), the seven parts (0x18 on), model 0x17 and the values (third kind 3), and fades in from black.
Object_0011AC40::Object_0011AC40(Node *owner, int id, unsigned int flags) : Node(owner, id, flags)
{
    state = 0;
    value_48 = 0;
    data_0022FCE0->func_000127C0(0x1af, 0);
    position.x = data_00220A58.x;
    position.y = data_00220A58.y;
    position.z = data_00220A58.z;
    kind = data_0021C510[data_0022FCE0->func_000127E0(0xd)];
    ((Object_0011B240 *)this)->func_0011B240();
    current = 0;
    int found = 0;
    int i;
    for (i = 0; i < 24; i++) {
        if (entries[i].index == kind) {
            if (entries[i].enabled) {
                current = i;
                found = 1;
            }
            break;
        }
    }
    if (!found) {
        current = 0;
        while (entries[current].enabled != 1) {
            current++;
        }
    }
    data_0022FCE0->func_000127C0(0x1ac, current);
    for (i = 0; i < 10; i++) {
        pairs[i].first = 0;
        pairs[i].second = 15;
    }
    pairs[4].first = -1;
    pairs[5].first = -1;
    for (i = 0; i < 24; i++) {
        models[i] = (Sprite_0011B450 *)func_00025700(10, 0, 1, i + 0xd6);
        if (models[i]) {
            models[i]->flags &= ~1;
            models[i]->flags |= 1;
        }
    }
    for (i = 0; i < 7; i++) {
        parts[i] = (Sprite_0011B450 *)func_00025700(15, 0, 1, i + 0x18);
        if (parts[i]) {
            parts[i]->flags &= ~1;
            parts[i]->flags |= 1;
        }
    }
    model_dc = (Sprite_0011B450 *)func_00025700(15, 0, 1, 0x17);
    if (model_dc) {
        model_dc->flags &= ~1;
        model_dc->flags |= 1;
    }
    values = func_00025700(15, 0, 3, 0);
    func_00024600(0xff000000);
    func_00024620(0, 1.0f / 12.0f);
}
