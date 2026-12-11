/* sym: ?func_00011C90@Object_001217D0@@UAEXXZ = 0x00121980 */
extern "C" void *memset(void *destination, int value, unsigned int size);
int func_00024650();
void func_00024620(unsigned int colour, float time);

struct Game {
    int func_000127E0(int index);
    void *func_000128C0(int id);
};

extern Game *data_0022FCE0;
extern unsigned int data_00251EE8;

struct Vector3 {
    float x;
    float y;
    float z;
};

struct Object_00070850 {
    void func_00070960(int value);
};

// Object 0x1de2 (the graffiti screen node; object 0x1de3 is called as one too).
struct Object_00120420 {
    char unknown_0000[0x1d4];
    int value_1d4;
    float slide;
    int slot;
    int value_1e0;
    unsigned int page;
    int pictures[14];
    int value_220;
    int cell;
    char unknown_228[0x23c];
    Vector3 camera;
    char unknown_470[0x49c];
    unsigned short value_90c;
    unsigned char used[0x118];
    unsigned char kinds[0x11a];
    int row;
    int value_b44;
    int column;
    int line;
    char unknown_b50[0x5e8];
    int value_1138;
    char unknown_113c[0x20b2];
    char marks[0x89];
    char unknown_3277[0xe25];
    int slots[0x23];
    int saved;
    char unknown_412c[0x24];
    float timer;
    bool skip;
    char unknown_4155[3];
    float alpha;

    void func_001223B0();
    void func_00124910();
    int func_0012CAA0();
    int func_0012EDC0(int kind, int cell);
    int func_0012F2B0(int page);
    void func_00132F60();
    int func_00132FB0();
};

struct Node {
    Node(Node *owner, int id, unsigned int flags);
    virtual ~Node();
    virtual void func_00011C90();

    void func_00011BE0(Node *node);
    void func_00011C20(Node *node);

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

// The class whose table is at 0x1D9118 (object 0x1de5).
struct Object_001217D0 : Node {
    virtual ~Object_001217D0();
    virtual void func_00011C90();

    int step;
};

// Slot 1: sets object 0x1de2's camera to (-24, 5.4, 100) and its marks (clearing the rest), runs func_00124910 of
// object 0x1de3, then steps the 13-state slot screen: 0 fades out and opens page 8; 1 fades in; 2 waits 299 frames
// (skippable with button 5 after 30); 3 fades the screen alpha in; 4 moves the cursor (func_00132FB0) and picks a
// used cell of the row and column (or turns the page at columns -1 and 7); 5 asks func_0012EDC0 to store the cell's
// kind in its slot (else 12, a message closed with button 5, then 10 and 11 redraw the page); 6 and 7 slide the
// confirmation in and out; 8 confirms (func_0012CAA0: 1 leaves, -1 restores the slot); 9 unlinks the node after the
// fade.
void Object_001217D0::func_00011C90()
{
    Object_00120420 *scene = (Object_00120420 *)data_0022FCE0->func_000128C0(0x1de2);
    Object_00120420 *list = (Object_00120420 *)data_0022FCE0->func_000128C0(0x1de3);
    scene->camera.x = -24.0f;
    scene->camera.y = 5.4f;
    scene->camera.z = 100.0f;
    memset(scene->marks, 0, sizeof(scene->marks));
    scene->marks[10] = 1;
    scene->marks[0] = 1;
    scene->marks[1] = 1;
    scene->marks[0x71] = 1;
    scene->marks[0x86] = 1;
    scene->marks[0x87] = 1;
    list->func_00124910();
    scene->marks[0x72] = 1;
    scene->marks[7] = 1;
    scene->marks[0x6f] = 1;
    scene->marks[8] = 1;
    scene->marks[0x75] = 1;
    scene->marks[0x76] = 1;
    switch (step) {
    case 0:
        step = 1;
        func_00024620(0xff000000, 0.05f);
        scene->value_1d4 = 0;
        scene->alpha = 0.0f;
        scene->func_001223B0();
        scene->page = 8;
        scene->value_b44 = 5;
        scene->func_00132F60();
        scene->pictures[scene->page] = scene->func_0012F2B0(scene->page);
        break;
    case 1:
        if (func_00024650() && data_0022FCE0->func_000127E0(0x1c8)) {
            func_00024620(0, 1.0f / 60.0f);
            step = 2;
            scene->timer = 0.0f;
            scene->skip = false;
        }
        break;
    case 2:
        scene->timer += 1.0f;
        if (scene->timer > 299.0f) {
            scene->timer = 299.0f;
            scene->alpha = 0.0f;
            step = 3;
            break;
        }
        if (scene->timer > 30.0f && !scene->value_1e0 && (data_00251EE8 & 5)) {
            scene->timer = 298.0f;
            scene->skip = true;
            ((Object_00070850 *)scene)->func_00070960(0);
        }
        if (scene->value_1e0) {
            scene->skip = true;
            scene->timer = 299.0f;
        }
        break;
    case 3:
        scene->alpha += 0.08f;
        if (scene->alpha >= 1.0f || scene->skip) {
            scene->alpha = 1.0f;
            scene->skip = false;
            step = 4;
        }
        break;
    case 10:
        scene->pictures[scene->page] = scene->func_0012F2B0(scene->page);
        step = 11;
        break;
    case 11:
        if (data_0022FCE0->func_000127E0(0x1c8)) {
            scene->func_00132F60();
            list->func_00124910();
            step = 4;
        }
        break;
    case 12:
        if (data_00251EE8 & 5) {
            ((Object_00070850 *)scene)->func_00070960(0);
            step = 10;
        }
        break;
    case 4: {
        scene->value_b44 = 5;
        if (scene->value_1e0) {
            break;
        }
        int moved = scene->func_00132FB0();
        if (moved < 0) {
            step = 9;
            func_00024620(0xff000000, 0.05f);
        }
        if (moved <= 0) {
            break;
        }
        if (scene->column >= 0 && scene->column <= 6) {
            if (scene->page < 8) {
                scene->cell = scene->line * 7 + scene->column;
                scene->value_220 = 0;
            } else {
                scene->cell = (scene->line + scene->row * 4) * 7 + scene->column;
                scene->value_220 = 1;
            }
            if (scene->used[scene->cell]) {
                step = 5;
                scene->value_1138 = 1;
            }
            break;
        }
        if (scene->page != 8) {
            break;
        }
        if (scene->column == -1) {
            if (--scene->row < 0) {
                scene->row = 0;
            }
        }
        if (scene->column == 7) {
            scene->row++;
            if (scene->row > 9) {
                scene->row = 9;
            }
        }
        break;
    }
    case 5:
        scene->slot = scene->kinds[scene->cell];
        if (!scene->func_0012EDC0(scene->value_220, scene->cell)) {
            step = 12;
            break;
        }
        scene->saved = scene->slots[scene->slot];
        scene->slots[scene->slot] = scene->cell;
        step = 6;
        scene->value_1138 = 1;
        scene->slide = 0.0f;
        break;
    case 6:
        scene->slide += 0.08f;
        if (scene->slide >= 1.0f) {
            scene->slide = 1.0f;
            step = 8;
        }
        break;
    case 7:
        scene->slide -= 0.08f;
        if (scene->slide <= 0.0f) {
            scene->slide = 0.0f;
            step = 4;
        }
        break;
    case 8:
        if (!scene->value_1e0) {
            int answer = scene->func_0012CAA0();
            if (answer == 1) {
                scene->value_90c = 1;
                step = 9;
                func_00024620(0xff000000, 0.05f);
            } else if (answer == -1) {
                step = 7;
                scene->slots[scene->slot] = scene->saved;
            }
        }
        break;
    case 9:
        if (func_00024650()) {
            func_00011BE0(this);
            func_00011C20(child);
        }
        break;
    }
}
