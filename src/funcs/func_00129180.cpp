/* sym: ?func_00011C90@Object_00127E60@@UAEXXZ = 0x00129180 */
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

// An entry of data_00227768: a camera position of the canvas.
struct Entry_00227768 {
    float x;
    float y;
    float z;
};

// One character of the typed name (0x30 bytes): its code, -1 when empty.
struct Letter_00129180 {
    int code;
    char unknown_04[0x2c];
};

// An entry of data_0022C150 (0x2c bytes): the corners of a view area.
struct Edges_001308D0 {
    float left;
    float top;
    char unknown_08[0x1c];
    float right;
    float bottom;
};

// What func_00147532 hands the next program (0xc00 bytes): its kind first.
struct Launch_0006EFF0 {
    unsigned int kind;
    int value_4;
    int value_8;
    int value_c;
    char unknown_010[0xbf0];
};

// Object 0x1de2, the graffiti menu.
struct Object_00120420 {
    char unknown_0000[0x1c8];
    int menu;
    int screen;
    int zoomDir;
    int phase;
    float fade;
    int slot;
    int busy;
    unsigned int mode;
    int results[9];
    int substep;
    char unknown_0210[0x4];
    int step;
    int used;
    int piece;
    char unknown_0220[0x230];
    int value_450;
    char unknown_0454[0x1c];
    unsigned int glow;
    unsigned char fading;
    char unknown_0475[0x3];
    Entry_00227768 camera;
    char unknown_0484[0x48a];
    unsigned char marks_90e[0x118];
    unsigned char slots_a26[0x118];
    char unknown_0b3e[0x2];
    int page;
    int stage;
    int column;
    int row;
    char unknown_0b50[0x24];
    unsigned int zoom;
    char unknown_0b78[0xc];
    float view[6];
    char unknown_0b9c[0x2c];
    float value_bc8;
    int value_bcc;
    char unknown_0bd0[0x1d8];
    Letter_00129180 letters[15];
    char unknown_1078[0xa0];
    unsigned char flag_1118;
    char unknown_1119[0x1f];
    int chosen;
    char unknown_113c[0x1d60];
    unsigned char shown[0x80];
    float frames[0x80];
    unsigned char kinds[0x80];
    unsigned char flags_319c[0x46];
    unsigned char layerShown[12];
    unsigned char shown2[0x89];
    char unknown_3277[0xe11];
    int saved[5];
    int pieces[5];
    char unknown_40b0[0xa0];
    float time;
    unsigned char held;
    char unknown_4155[0x3];
    float alpha;

    void func_00120420();
    void func_00120510();
    void func_00120600(int player);
    void func_00120670(int player);
    void func_00120960(int player);
    void func_00122300();
    void func_001226B0();
    void func_00122840();
    void func_00122A50();
    void func_00122AE0();
    void func_00122B30();
    void func_00122E20();
    void func_00123060();
    void func_00123120();
    void func_00123B50();
    int func_00123C80();
    void func_00124910();
    void func_0012BE10();
    int func_0012C9D0();
    int func_0012DEA0(int player, int slot);
    int func_0012DF40(int player);
    int func_0012EDC0(int used, int piece);
    int func_0012F1D0(int mode);
    int func_0012F2B0(int state);
    void func_001302F0();
    void func_001303F0();
    void func_001307C0();
    void func_001308B0();
    void func_001316F0();
    void func_00132550();
    void func_00132580();
    void func_00132BC0();
    void func_00132F60();
    int func_00132FB0();
    int func_00133280();
    int func_001343C0(int index);
};

struct Object_00070850 {
    void func_00070960(int index);
};

struct Game {
    void func_000127C0(int id, unsigned int value);
    int func_000127E0(int id);
    void *func_000128C0(int id);
};

struct Row_00127E60 {
    int x[5];
    int y[5];
};

// The graffiti menu task (object 0x1de2 is its scene).
struct Object_00127E60 : Node {
    virtual void func_00011C90();

    int state;
    int player;
    int returnState;
    int value_50;
    int value_54;
    int value_58;
    int value_5c;
    char unknown_060[0x1c];
    int loading;
    int savedPiece;
    int choice;
    float fade;
    Row_00127E60 rows[4];
    int letters;

    void func_00127FD0();
    void func_001282C0();
    int func_0012F2F0();
};

extern "C" void *memset(void *destination, int value, unsigned int size);

int func_00024650();
void func_00024620(unsigned int color, float step);
unsigned long __stdcall func_00127F70(void *parameter);
unsigned long __stdcall func_00147532(const char *path, Launch_0006EFF0 *launch);
void *__stdcall func_00147F53(void *attributes, unsigned long stackSize, unsigned long(__stdcall *start)(void *),
                              void *parameter, unsigned long flags, unsigned long *id);

extern Game *data_0022FCE0;
extern unsigned int data_00251EE8;
extern int data_00227ABC[];
extern Entry_00227768 data_00227768[];
extern float data_0022782C[];
extern Edges_001308D0 data_0022C150[];

// Slot 1: one frame of the graffiti menu. Pulses the glow at +0x470, clears the scene's shown flags and lights
// the ones of the current menu, then runs the task state +0x44: opening (scene phase +0x1d4: fade in, camera
// move, load or quit), the main menu (+0x1c8, step +0x214: choosing a piece and a slot, saving it in a thread of
// its own) and the screen at +0x1cc (zoom +0xb74 with the view at +0xb84, name entry, the edit screens).
void Object_00127E60::func_00011C90()
{
    Object_00120420 *scene = (Object_00120420 *)data_0022FCE0->func_000128C0(0x1de2);
    Object_00120420 *list = (Object_00120420 *)data_0022FCE0->func_000128C0(0x1de3);
    scene->value_450 = 0xff;
    if (scene->fading == 0) {
        if (++scene->glow >= 0xff) {
            scene->glow = 0xff;
            scene->fading = 1;
        }
    } else {
        if (--scene->glow <= 0x32) {
            scene->glow = 0x32;
            scene->fading = 0;
        }
    }
    for (int i = 0; i < 0x80; i++) {
        scene->shown[i] = 0;
        scene->frames[i] = 0.0f;
        scene->kinds[i] = 0;
    }
    for (int j = 0; j < 0x46; j++) {
        scene->flags_319c[j] = 0;
    }
    memset(scene->layerShown, 0, sizeof(scene->layerShown));
    memset(scene->shown2, 0, sizeof(scene->shown2));
    scene->layerShown[0] = 1;
    scene->shown[0] = 0;
    scene->layerShown[1] = 1;
    scene->layerShown[data_00227ABC[scene->slot]] = 1;
    switch (scene->value_bcc) {
    case 3:
        scene->shown[0x15] = 1;
        break;
    case 2:
        scene->shown[0x13] = 1;
        break;
    case 1:
        scene->shown[0x14] = 1;
        break;
    }
    if (scene->screen != 3 || scene->zoomDir == 0) {
        scene->camera.z = data_00227768[scene->zoom * 5 + player].z;
    }
    letters = 0;
    for (int j = 0; j < 15; j++) {
        if (scene->letters[j].code >= 0) {
            letters++;
        }
    }
    switch (state) {
    case 0:
        state = 1;
        scene->time = 0.0f;
        scene->phase = 1;
        return;
    case 4: {
        int answer = scene->func_001343C0(0);
        if (answer == 1) {
            func_00011BE0(this);
            func_00011C20(child);
            return;
        }
        if (answer == -1) {
            state = returnState;
        }
        return;
    }
    case 1:
        switch (scene->phase) {
        case 1:
            if (func_00024650()) {
                scene->phase = 4;
                scene->time = 0.0f;
                scene->held = 0;
                func_00024620(0, 1.0f / 60.0f);
            }
            return;
        case 4:
            scene->time += 1.0f;
            if (scene->time > 299.0f) {
                scene->phase = 5;
                scene->alpha = 0.0f;
                scene->time = 299.0f;
                return;
            }
            if (scene->time > 30.0f) {
                if (scene->busy == 0 && (data_00251EE8 & 5)) {
                    scene->time = 298.0f;
                    scene->held = 1;
                    ((Object_00070850 *)scene)->func_00070960(0);
                }
            }
            if (scene->busy != 0) {
                scene->time = 299.0f;
                scene->held = 1;
            }
            return;
        case 5:
            scene->alpha += 0.08f;
            if (scene->alpha >= 1.0f || scene->held) {
                scene->alpha = 1.0f;
                scene->held = 0;
                scene->phase = 0;
                func_0012F2F0();
            }
            return;
        case 0: {
            int answer = func_0012F2F0();
            if (answer < 0) {
                func_00024620(0xff000000, 0.05f);
                scene->phase = 2;
                return;
            }
            if (answer > 0) {
                if (scene->func_0012DF40(player) != 1) {
                    scene->phase = 6;
                    return;
                }
                Object_00120420 *menu = (Object_00120420 *)data_0022FCE0->func_000128C0(0x1de2);
                state = 2;
                menu->value_bc8 = -482.0f;
                value_54 = 0;
                value_50 = 0;
                scene->slot = player;
                scene->menu = 0;
                scene->func_00132BC0();
                scene->func_00122300();
                scene->screen = 0x11;
                scene->camera.x = data_00227768[player].x;
                scene->camera.y = data_00227768[player].y;
                scene->camera.z = data_00227768[player].z;
                func_00024620(0xff000000, 0.05f);
                state = 5;
            }
            break;
        }
        case 6: {
            unsigned char buttons = *(unsigned char *)&data_00251EE8;
            if (!(buttons & 5)) {
                if (buttons & 0xa) {
                    ((Object_00070850 *)scene)->func_00070960(2);
                    Launch_0006EFF0 launch;
                    launch.kind = 2;
                    launch.value_4 = 0;
                    launch.value_8 = 0;
                    launch.value_c = 0;
                    func_00147532(0, &launch);
                }
            } else {
                ((Object_00070850 *)scene)->func_00070960(0);
                scene->phase = 0;
                Object_00120420 *menu = (Object_00120420 *)data_0022FCE0->func_000128C0(0x1de2);
                state = 2;
                menu->value_bc8 = -482.0f;
                value_54 = 0;
                value_50 = 0;
                scene->slot = player;
                scene->menu = 0;
                scene->func_00132BC0();
                scene->func_00122300();
                scene->screen = 0x11;
                scene->camera.x = data_00227768[player].x;
                scene->camera.y = data_00227768[player].y;
                scene->camera.z = data_00227768[player].z;
                func_00024620(0xff000000, 0.05f);
                state = 5;
            }
            return;
        }
        case 2:
            if (func_00024650()) {
                func_00011BE0(this);
                func_00011C20(child);
            }
            return;
        case 3:
            return;
        }
        return;
    case 5:
        if (func_00024650()) {
            state = 2;
            func_00024620(0, 1.0f / 60.0f);
        }
        return;
    case 2:
        scene->value_bcc = 0;
        switch (scene->menu) {
        case 4:
            scene->shown2[10] = 1;
            scene->shown2[0] = 1;
            scene->shown2[1] = 1;
            break;
        case 3:
            scene->shown[0x52] = 1;
            scene->shown[0x53] = 1;
            scene->shown[0x7f] = 1;
            scene->shown[0x3d] = 1;
            scene->camera.z = data_0022782C[player];
            break;
        case 2:
            if (scene->busy == 0) {
                scene->func_00132BC0();
            }
            scene->shown[0x11] = 1;
            scene->shown[0x12] = 1;
            break;
        }
        scene->screen = 0x11;
        if (scene->phase == 0 && scene->busy == 0) {
            func_00127FD0();
        }
        func_001282C0();
        if (scene->phase == 1 && func_00024650()) {
            scene->phase = 0;
            func_00024620(0, 1.0f / 60.0f);
        }
        return;
    case 3:
        scene->value_bcc = 0;
        switch (scene->menu) {
        case 4:
            scene->shown2[10] = 1;
            scene->shown2[0] = 1;
            scene->shown2[1] = 1;
            scene->stage = 5;
            switch (scene->step) {
            case -1:
                if (func_00024650()) {
                    scene->func_0012F2B0(8);
                    scene->step = 0xd;
                }
                break;
            case 0xd:
                if (data_0022FCE0->func_000127E0(0x1c8)) {
                    func_00024620(0, 1.0f / 60.0f);
                    scene->func_00120600(player);
                    scene->func_00120670(player);
                    scene->func_001307C0();
                    scene->func_00120420();
                    scene->func_00132550();
                    scene->step = 0;
                }
                break;
            case 2:
                if (func_00024650() && loading) {
                    func_00024620(0, 1.0f / 60.0f);
                    scene->step = 0;
                    Object_00120420 *menu = (Object_00120420 *)data_0022FCE0->func_000128C0(0x1de2);
                    state = 2;
                    menu->value_bc8 = -482.0f;
                    scene->menu = 2;
                } else if (loading == 0) {
                    loading = 1;
                    scene->func_00120510();
                    scene->func_00132580();
                    scene->func_001303F0();
                    scene->func_00120960(player);
                }
                break;
            case 3:
                scene->mode = 8;
                scene->results[8] = scene->func_0012F1D0(8);
                scene->func_00132F60();
                list->func_00124910();
                scene->step = 0;
                break;
            case 0: {
                if (scene->busy != 0) {
                    break;
                }
                int answer = scene->func_00132FB0();
                if (answer < 0) {
                    func_00024620(0xff000000, 0.05f);
                    scene->step = 2;
                    loading = 0;
                    return;
                }
                if (answer > 0) {
                    if (scene->column >= 0 && scene->column <= 6) {
                        scene->step = 1;
                        scene->chosen = 1;
                        if (scene->mode < 8) {
                            scene->piece = scene->row * 7 + scene->column;
                            scene->used = 0;
                        } else {
                            scene->piece = (scene->row + scene->page * 4) * 7 + scene->column;
                            scene->used = 1;
                        }
                        choice = scene->slots_a26[scene->piece];
                        if (scene->marks_90e[scene->piece] == 0) {
                            choice = -1;
                        }
                        if (scene->func_0012DEA0(player, choice) != 1) {
                            scene->step = 9;
                            return;
                        }
                        if (scene->marks_90e[scene->piece]) {
                            scene->step = 5;
                        }
                    } else if (scene->mode == 8) {
                        if (scene->column == -1 && --scene->page < 0) {
                            scene->page = 0;
                        }
                        if (scene->column == 7 && ++scene->page > 9) {
                            scene->page = 9;
                        }
                    }
                }
                break;
            }
            case 7:
            case 8:
            case 9:
                if (data_00251EE8 & 5) {
                    ((Object_00070850 *)scene)->func_00070960(0);
                    scene->step = 3;
                }
                break;
            case 5:
                choice = scene->slots_a26[scene->piece];
                scene->slot = choice;
                if (scene->func_0012EDC0(scene->used, scene->piece) == 0) {
                    scene->step = 7;
                    return;
                }
                savedPiece = scene->pieces[scene->slot];
                scene->pieces[scene->slot] = scene->piece;
                scene->slot = player;
                scene->step = 0xa;
                scene->fade = 0.0f;
                break;
            case 0xa:
                scene->fade += 0.08f;
                if (scene->fade >= 1.0f) {
                    scene->fade = 1.0f;
                    scene->step = 1;
                }
                break;
            case 0xb:
                scene->fade -= 0.08f;
                if (scene->fade <= 0.0f) {
                    scene->fade = 0.0f;
                    scene->step = 0;
                }
                break;
            case 1: {
                int answer = 0;
                if (scene->busy != 0) {
                    break;
                }
                if (data_00251EE8 & 0x4000) {
                    scene->chosen = 0;
                    ((Object_00070850 *)scene)->func_00070960(3);
                }
                if (data_00251EE8 & 0x8000) {
                    scene->chosen = 1;
                    ((Object_00070850 *)scene)->func_00070960(3);
                }
                if (scene->chosen < 0 || scene->chosen > 1) {
                    scene->chosen = 1;
                }
                if (data_00251EE8 & 5) {
                    if (scene->chosen == 0) {
                        answer = 1;
                        ((Object_00070850 *)scene)->func_00070960(0);
                    } else {
                        answer = -1;
                        ((Object_00070850 *)scene)->func_00070960(2);
                    }
                }
                if (data_00251EE8 & 0xa) {
                    ((Object_00070850 *)scene)->func_00070960(2);
                    scene->step = choice == -1 ? 0 : 0xb;
                    scene->pieces[choice] = savedPiece;
                } else if (answer == 1) {
                    scene->step = 6;
                    data_0022FCE0->func_000127C0(0x1c6, scene->used);
                    data_0022FCE0->func_000127C0(0x1c7, scene->piece);
                    data_0022FCE0->func_000127C0(0x1c9, 0);
                    unsigned long id;
                    func_00147F53(0, 0, func_00127F70, 0, 0, &id);
                    return;
                } else if (answer < 0) {
                    scene->step = choice == -1 ? 0 : 0xb;
                    scene->pieces[choice] = savedPiece;
                }
                break;
            }
            case 6:
                if (data_0022FCE0->func_000127E0(0x1c9)) {
                    scene->pieces[choice] = savedPiece;
                    func_00024620(0xff000000, 0.05f);
                    scene->step = 2;
                    loading = 0;
                    return;
                }
                break;
            }
            break;
        case 3:
            scene->shown[0x52] = 1;
            scene->shown[0x53] = 1;
            if (scene->screen == 9) {
                scene->shown[0x7e] = 1;
            } else if (scene->screen == 0xd) {
                scene->shown[0x7f] = 1;
            } else if (scene->screen != 8) {
                scene->shown[0x7d] = 1;
            }
            scene->shown[0x3d] = 1;
            scene->camera.z = data_0022782C[player];
            break;
        case 2:
            scene->shown[0x11] = 1;
            scene->shown[0x12] = 1;
            break;
        }
        if (scene->busy == 0) {
            scene->func_00132BC0();
            if (scene->menu != 4 && scene->screen != 6 && scene->screen != 8
                && (scene->screen != 3 || scene->zoomDir == 0) && (data_00251EE8 & 0xa)) {
                Object_00120420 *menu = (Object_00120420 *)data_0022FCE0->func_000128C0(0x1de2);
                state = 2;
                menu->value_bc8 = -482.0f;
                ((Object_00070850 *)scene)->func_00070960(2);
                return;
            }
        }
        func_001282C0();
        switch (scene->screen) {
        case 4: {
            int answer = scene->func_00133280();
            if (answer == 1) {
                scene->func_001316F0();
                Object_00120420 *menu = (Object_00120420 *)data_0022FCE0->func_000128C0(0x1de2);
                state = 2;
                menu->value_bc8 = -482.0f;
                return;
            }
            if (answer == -1) {
                Object_00120420 *menu = (Object_00120420 *)data_0022FCE0->func_000128C0(0x1de2);
                state = 2;
                menu->value_bc8 = -482.0f;
                return;
            }
            return;
        }
        case 6: {
            if (scene->menu == 4) {
                return;
            }
            if (scene->step == -1) {
                if (func_00024650()) {
                    func_00024620(0, 1.0f / 60.0f);
                    scene->menu = 4;
                    scene->step = -1;
                    scene->stage = 5;
                    scene->mode = 8;
                    scene->func_00132F60();
                    func_00024620(0xff000000, 0.05f);
                }
                return;
            }
            int answer = scene->func_0012C9D0();
            if (answer == 1) {
                scene->step = -1;
                func_00024620(0xff000000, 0.05f);
                scene->mode = 8;
                scene->func_00132F60();
                return;
            }
            if (answer == -1) {
                Object_00120420 *menu = (Object_00120420 *)data_0022FCE0->func_000128C0(0x1de2);
                state = 2;
                menu->value_bc8 = -482.0f;
                return;
            }
            return;
        }
        case 7: {
            if (scene->phase == 1) {
                scene->shown[0x20] = 1;
                scene->shown[0x24] = 1;
                scene->shown[0x23] = 1;
                scene->shown[0x1e] = 1;
                if (func_00024650()) {
                    func_00011BE0(this);
                    func_00011C20(child);
                }
                return;
            }
            int answer = scene->func_001343C0(1);
            if (answer == 1) {
                func_00024620(0xff000000, 0.05f);
                scene->phase = 1;
                return;
            }
            if (answer == -1) {
                Object_00120420 *menu = (Object_00120420 *)data_0022FCE0->func_000128C0(0x1de2);
                state = 2;
                menu->value_bc8 = -482.0f;
                return;
            }
            return;
        }
        case 1:
            scene->func_001302F0();
            if (scene->busy == 0) {
                scene->value_bcc = 3;
            }
            return;
        case 8:
            switch (scene->substep) {
            case 0:
                fade += 0.08f;
                if (fade >= 1.0f) {
                    fade = 1.0f;
                    scene->substep = 1;
                }
                scene->func_00123B50();
                return;
            case 1:
                scene->flag_1118 = 1;
                if (scene->busy == 0 && scene->func_00123C80()) {
                    scene->substep = 2;
                    fade = 1.0f;
                }
                scene->func_00123B50();
                return;
            case 2:
                fade -= 0.08f;
                if (fade <= 0.0f) {
                    fade = 0.0f;
                    Object_00120420 *menu = (Object_00120420 *)data_0022FCE0->func_000128C0(0x1de2);
                    state = 2;
                    menu->value_bc8 = -482.0f;
                    return;
                }
                scene->func_00123B50();
                return;
            }
            return;
        case 0xe:
            if (scene->busy == 0) {
                scene->func_00123120();
                scene->func_00123060();
            }
            return;
        case 9:
            if (scene->busy == 0) {
                scene->func_00123120();
                scene->func_001226B0();
            }
            return;
        case 0xa:
            if (scene->busy == 0) {
                scene->func_00123120();
                scene->func_00122E20();
            }
            return;
        case 0xb:
            if (scene->busy == 0) {
                scene->func_00123120();
                scene->func_00122B30();
            }
            return;
        case 0xc:
            if (scene->busy == 0) {
                scene->func_00123120();
                scene->func_00122840();
            }
            return;
        case 0xf:
            if (letters == 0) {
                Object_00120420 *menu = (Object_00120420 *)data_0022FCE0->func_000128C0(0x1de2);
                state = 2;
                menu->value_bc8 = -482.0f;
                return;
            }
            if (scene->busy == 0) {
                scene->func_00123120();
                scene->func_00122A50();
            }
            return;
        case 0xd:
            if (scene->busy == 0) {
                scene->func_00122AE0();
            }
            return;
        case 0:
            if (scene->busy == 0) {
                scene->func_001308B0();
                scene->func_0012BE10();
                scene->value_bcc = 1;
            }
            scene->shown[0x16] = 1;
            return;
        case 2:
            if (scene->busy == 0) {
                scene->func_001308B0();
                scene->value_bcc = 2;
            }
            return;
        case 3: {
            scene->shown[0x39] = 1;
            scene->shown[0x3b] = 1;
            scene->shown[0x3c] = 1;
            scene->kinds[0x3c] = 0;
            scene->frames[0x3c] = (float)scene->zoom;
            if (scene->zoomDir != 0) {
                if (scene->zoomDir == 1) {
                    scene->camera.z -= 16.0f;
                    if (scene->camera.z <= data_00227768[scene->zoom * 5 + player].z) {
                        scene->camera.z = data_00227768[scene->zoom * 5 + player].z;
                        scene->zoomDir = 0;
                    }
                } else if (scene->zoomDir == 2) {
                    scene->camera.z += 16.0f;
                    if (scene->camera.z >= data_00227768[scene->zoom * 5 + player].z) {
                        scene->camera.z = data_00227768[scene->zoom * 5 + player].z;
                        scene->zoomDir = 0;
                    }
                }
                return;
            }
            if (scene->busy == 0) {
                if ((data_00251EE8 & 0x4000) && scene->zoom > 0) {
                    ((Object_00070850 *)scene)->func_00070960(3);
                    scene->zoomDir = 2;
                    scene->view[4] *= 0.5f;
                    scene->zoom--;
                    scene->view[5] *= 0.5f;
                    scene->view[0] *= 0.5f;
                    scene->view[1] *= 0.5f;
                    scene->view[2] *= 0.5f;
                    scene->view[3] *= 0.5f;
                }
                if ((data_00251EE8 & 0x8000) && scene->zoom < 2) {
                    ((Object_00070850 *)scene)->func_00070960(3);
                    scene->zoomDir = 1;
                    scene->view[0] *= 2.0f;
                    scene->zoom++;
                    scene->view[1] *= 2.0f;
                    scene->view[2] *= 2.0f;
                    scene->view[3] *= 2.0f;
                    scene->view[4] = scene->view[4] * 2.0f + scene->view[0] * 0.5f;
                    scene->view[5] = scene->view[5] * 2.0f + scene->view[1] * 0.5f;
                }
            }
            float width = data_0022C150[scene->zoom * 5 + scene->slot].right
                - data_0022C150[scene->zoom * 5 + scene->slot].left;
            if (scene->view[4] > width) {
                scene->view[4] = width;
            }
            if (scene->view[4] < 0.0f) {
                scene->view[4] = 0.0f;
            }
            float height = data_0022C150[scene->zoom * 5 + scene->slot].bottom
                - data_0022C150[scene->zoom * 5 + scene->slot].top;
            if (scene->view[5] > height) {
                scene->view[5] = height;
            }
            if (scene->view[5] < 0.0f) {
                scene->view[5] = 0.0f;
            }
            scene->camera.x = data_00227768[scene->zoom * 5 + player].x;
            scene->camera.y = data_00227768[scene->zoom * 5 + player].y;
            scene->camera.z = data_00227768[scene->zoom * 5 + player].z;
            scene->zoomDir = 0;
            if (scene->busy != 0 || !(data_00251EE8 & 5)) {
                return;
            }
            ((Object_00070850 *)scene)->func_00070960(0);
            Object_00120420 *menu = (Object_00120420 *)data_0022FCE0->func_000128C0(0x1de2);
            state = 2;
            menu->value_bc8 = -482.0f;
            return;
        }
        }
        return;
    }
}
