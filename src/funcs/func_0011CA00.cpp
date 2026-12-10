/* sym: ??0Object_0011CC70@@QAE@PAUNode@@HI@Z = 0x0011CA00 */
/* sym: ??0Node@@QAE@PAU0@HI@Z = 0x00012100 */
/* sym: ??1Node@@UAE@XZ = 0x00011000 */
/* sym: ??1Object_0011CC70@@UAE@XZ = 0x0011CC70 */
/* sym: ?func_00011C90@Object_0011CC70@@UAEXXZ = 0x0011CC80 */
/* sym: ?func_00011C80@Object_0011CC70@@UAEXH@Z = 0x0011CF10 */
/* sym: ?func_00011C90_4@Object_0011CC70@@UAEXXZ = 0x000AECC0 */
/* sym: ?func_00011C80_2@Object_0011CC70@@UAEXH@Z = 0x000B3DE0 */

struct Game {
    void *func_000128C0(int id);
};

extern Game *data_0022FCE0;

void *func_00025700(unsigned int index, int first, int second, int third);

struct Vector3 {
    float x;
    float y;
    float z;
};

struct Model_0011CA00 {
    char unknown_00[0x24];
    unsigned int flags;
};

struct Sprite_0011CDE0 {
    char unknown_00[0x24];
    unsigned int flags;
};

struct Animated_0011CF10 {
    char unknown_00[0x24];
    unsigned int flags;
};

struct Animation_0011CC80 {
    short unknown_0;
    short frames;
};

struct Object_00074E50 {
    int func_00074E50(int index);
    int func_00074EA0(int index, int entry);
};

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

// The class whose table is at 0x1D8898 (destructor 0x11CC70): menu UI node for entry 13 of 0x128a.
struct Object_0011CC70 : Node {
    Object_0011CC70(Node *owner, int id, unsigned int flags);
    virtual ~Object_0011CC70();
    virtual void func_00011C90();
    virtual void func_00011C80(int argument);
    virtual void func_00011C90_4();
    virtual void func_00011C80_2(int argument);

    int unknown_44;
    int current;
    int shown;
    int values[3];
    int shownValues[3];
    Model_0011CA00 *model_68;
    Model_0011CA00 *models[3];
    char unknown_78[0xc];
    Vector3 position;
    Sprite_0011CDE0 *sprites[2];
    Animated_0011CF10 *model_98;
    Animated_0011CF10 *model_9c;
    void *anim_a0;
    int unknown_a4;
    int unknown_a8;
    Model_0011CA00 *model_ac;
    Animation_0011CC80 *animation;
    float frame;
    int unknown_b8;
    float speed;
    float timer;
    unsigned int state;
    int unknown_c8;
};

// Initializes the menu node: queries entry 13 and its 3 values from object 0x128a, loads its
// UI models and animations from group 0x12 via func_00025700, sets initial flag bits at +0x24,
// and sets default position/speed/timer fields.
Object_0011CC70::Object_0011CC70(Node *owner, int id, unsigned int flags) : Node(owner, id, flags)
{
    Object_00074E50 *menu = (Object_00074E50 *)data_0022FCE0->func_000128C0(0x128a);
    for (int i = 0; i < 3; i++) {
        models[i] = 0;
    }
    for (int k = 0; k < 1; k++) {
        sprites[k] = 0;
    }
    model_98 = 0;
    model_9c = 0;
    position.x = -32.0f;
    position.y = 24.0f;
    position.z = 1220.0f;
    state = 0;
    unknown_c8 = 0;

    current = menu->func_00074E50(13);
    shown = current;
    for (int j = 0; j < 3; j++) {
        values[j] = menu->func_00074EA0(13, j);
        shownValues[j] = values[j];
    }

    models[0] = (Model_0011CA00 *)func_00025700(0x12, 0, 2, 0x3a);
    if (models[0]) {
        models[0]->flags &= ~1;
    }
    models[1] = (Model_0011CA00 *)func_00025700(0x12, 0, 2, 0x39);
    if (models[1]) {
        models[1]->flags &= ~1;
    }
    models[2] = (Model_0011CA00 *)func_00025700(0x12, 0, 2, 0x38);
    if (models[2]) {
        models[2]->flags &= ~1;
    }
    model_68 = (Model_0011CA00 *)func_00025700(0x12, 0, 2, 0x37);
    if (model_68) {
        model_68->flags &= ~1;
        model_68->flags |= 1;
        model_68->flags &= ~8;
    }
    model_ac = (Model_0011CA00 *)func_00025700(0x12, 0, 2, 0x36);
    if (model_ac) {
        model_ac->flags &= ~1;
        model_ac->flags |= 1;
    }
    animation = (Animation_0011CC80 *)func_00025700(0x12, 0, 3, 0);
    frame = 0.0f;

    sprites[0] = (Sprite_0011CDE0 *)func_00025700(0x12, 0, 2, 0x3b);
    if (sprites[0]) {
        sprites[0]->flags &= ~1;
        sprites[0]->flags |= 1;
    }
    sprites[1] = (Sprite_0011CDE0 *)func_00025700(0x12, 0, 2, 0x3c);
    if (sprites[1]) {
        sprites[1]->flags &= ~1;
        sprites[1]->flags |= 1;
    }
    model_98 = (Animated_0011CF10 *)func_00025700(0x12, 0, 2, 0x3d);
    if (model_98) {
        model_98->flags &= ~1;
        model_98->flags |= 1;
    }
    model_9c = (Animated_0011CF10 *)func_00025700(0x12, 0, 2, 0x3e);
    if (model_9c) {
        model_9c->flags &= ~1;
        model_9c->flags |= 1;
    }

    anim_a0 = func_00025700(0x12, 0, 3, 1);
    unknown_a4 = 0;
    unknown_a8 = 0;
    unknown_b8 = 0;
    speed = 1.0f;
    timer = 0.5f;
}
