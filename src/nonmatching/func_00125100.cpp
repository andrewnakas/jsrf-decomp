/* fuzzy: 96.3 */
/* sym: ?func_00011C90@Object_00124700@@UAEXXZ = 0x00125100 */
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

struct Object_00070850 {
    void func_00070960(int index);
};

// Object 0x1de2, the graffiti menu.
struct Object_00120420 {
    char unknown_0000[0x1d8];
    float fade;
    int slot;
    int busy;
    unsigned int mode;
    int results[0xe];
    int used;
    int piece;
    char unknown_0228[0x23c];
    float cameraX;
    float cameraY;
    float cameraZ;
    char unknown_0470[0x49e];
    unsigned char marks_90e[0x118];
    unsigned char slots_a26[0x11a];
    int page;
    int stage;
    int column;
    int row;
    char unknown_0b50[0x5e8];
    int chosen;
    char unknown_113c[0x20b2];
    unsigned char shown[0x89];
    char unknown_3277[0xe11];
    int saved[5];
    int pieces[5];
    char unknown_40b0[0x78];
    int savedPiece;
    char unknown_412c[0xc];
    int savedUsed;
    char unknown_413c[0x14];
    float time;
    unsigned char held;
    char unknown_4155[3];
    float alpha;

    void func_00120510();
    void func_001205D0();
    void func_00120C70(int index);
    void func_001248C0();
    void func_00124910();
    void func_00124B20();
    void func_001223B0();
    void func_00122490(int player);
    void func_001225F0(int player);
    int func_0012CAA0();
    int func_0012EEF0(int used, int piece);
    int func_0012F1D0(int mode);
    int func_0012F2B0(int state);
    void func_00132580();
    int func_00132D60();
    void func_00132F60();
    int func_00132FB0();
};

struct Object_00039BE0 {
    int func_0003A2B0(int group, int item);
    void func_0003A7F0(int row, int column, int value, int page);
    void func_0003A840(int row, int column, int value, int page);
};

struct Game {
    int func_000127E0(int id);
    void *func_000128C0(int id);
};

struct Object_000667D0 {
    void func_000666F0(int first, int second);
    void func_000667D0();
};

// The class whose table is at 0x1DA2C0: overrides slots 1, 3 of Node.
struct Object_00124700 : Node {
    virtual void func_00011C90();

    int state;
    char unknown_48[4];
    int step;
    int result;
    unsigned int timer;
    char unknown_58[0xa0];
    int pieceMode;

    int func_001247F0(int index);
};

// The surface helpers at +0xB60 of the same object (src/funcs/func_00120EA0.cpp).
struct Object_00120EA0 {
    void func_00120EA0(int value);
    void func_00120EF0(int value);
};

extern "C" void *memset(void *destination, int value, unsigned int size);

int func_00024650();
void func_00024620(unsigned int mode, float rate);
int func_000256A0(unsigned int index, int argument);
int func_000256C0(unsigned int index, int argument);
void func_00025740(unsigned int index, int argument);

extern Game *data_0022FCE0;
extern Object_00039BE0 data_001EFFB0;
extern Object_000667D0 *data_00251F24;
extern unsigned int data_00251EE8;
extern int data_002273B8[5];
extern void *data_00258F74;
extern void *data_00258F78;
extern void *data_00258F7C;
extern void *data_00258F80;
extern void *data_00258F84;

// Slot 1: steps the graffiti menu (object 0x1de2) through its states at +0x44: opening, loading the five saved
// pieces one by one (+0x4c), choosing a piece (func_00132FB0) and fading it in and out (+0x1d8), the camera move
// (+0x4150), saving the pieces back to data_001EFFB0 and freeing the buffers, and closing.
void Object_00124700::func_00011C90()
{
    // func_001248C0 / func_00124910 / func_00124B20 never read this; they are declared on the menu class.
    Object_00120420 *menu = (Object_00120420 *)this;
    Object_00120420 *scene = (Object_00120420 *)data_0022FCE0->func_000128C0(0x1de2);
    scene->cameraX = -6.0f;
    scene->cameraY = 5.4f;
    scene->cameraZ = 100.0f;
    memset(scene->shown, 0, sizeof(scene->shown));
    scene->shown[10] = 1;
    scene->shown[0] = 1;
    scene->shown[1] = 1;
    scene->shown[5] = 1;
    scene->shown[4] = 1;
    scene->shown[3] = 1;
    scene->shown[2] = 1;
    scene->shown[6] = 1;
    int loaded;
    int piece;
    switch (state) {
    case 0:
        state = 1;
        timer = 0;
        scene->stage = 0;
        scene->alpha = 0.0f;
        scene->func_001223B0();
        scene->mode = 8;
        scene->func_00132F60();
        return;
    case 1:
        if (data_0022FCE0->func_000127E0(0x1c8)) {
            state = 0x16;
            step = 0;
        }
        return;
    case 0x16:
        switch (step) {
        case 0:
            if (scene->saved[0]) {
                scene->slot = 0;
                loaded = scene->func_0012EEF0(1, scene->pieces[scene->slot]);
                result = 1;
                if (loaded == 0) {
                    piece = data_002273B8[0];
                    func_000256A0(0x18, data_002273B8[0]);
                    scene->saved[0] = 0;
                    scene->pieces[0] = piece;
                    result = 0;
                }
            } else {
                func_000256A0(0x18, scene->pieces[0]);
                result = 0;
            }
            step = 1;
        case 1:
            if (func_000256C0(0x18, 0) == 0 && result != 1) {
                return;
            }
            if (result == 0) {
                scene->func_00120C70(0);
            }
            step = 2;
            if (scene->saved[1]) {
                scene->slot = 1;
                loaded = scene->func_0012EEF0(1, scene->pieces[scene->slot]);
                result = 1;
                if (loaded == 0) {
                    piece = data_002273B8[1];
                    func_000256A0(0x18, data_002273B8[1]);
                    scene->saved[1] = 0;
                    scene->pieces[1] = piece;
                    result = 0;
                }
            } else {
                func_000256A0(0x18, scene->pieces[1]);
                result = 0;
            }
        case 2:
            if (func_000256C0(0x18, 0) == 0 && result != 1) {
                return;
            }
            if (result == 0) {
                scene->func_00120C70(1);
            }
            step = 3;
            if (scene->saved[2]) {
                scene->slot = 2;
                loaded = scene->func_0012EEF0(1, scene->pieces[scene->slot]);
                result = 1;
                if (loaded == 0) {
                    piece = data_002273B8[2];
                    func_000256A0(0x18, data_002273B8[2]);
                    scene->saved[2] = 0;
                    scene->pieces[2] = piece;
                    result = 0;
                }
            } else {
                func_000256A0(0x18, scene->pieces[2]);
                result = 0;
            }
        case 3:
            if (func_000256C0(0x18, 0) == 0 && result != 1) {
                return;
            }
            if (result == 0) {
                scene->func_00120C70(2);
            }
            step = 4;
            if (scene->saved[3]) {
                scene->slot = 3;
                loaded = scene->func_0012EEF0(1, scene->pieces[scene->slot]);
                result = 1;
                if (loaded == 0) {
                    piece = data_002273B8[3];
                    func_000256A0(0x18, data_002273B8[3]);
                    scene->saved[3] = 0;
                    scene->pieces[3] = piece;
                    result = 0;
                }
            } else {
                func_000256A0(0x18, scene->pieces[3]);
                result = 0;
            }
        case 4:
            if (func_000256C0(0x18, 0) == 0 && result != 1) {
                return;
            }
            if (result == 0) {
                scene->func_00120C70(3);
            }
            step = 5;
            if (scene->saved[4]) {
                scene->slot = 4;
                loaded = scene->func_0012EEF0(1, scene->pieces[scene->slot]);
                result = 1;
                if (loaded == 0) {
                    piece = data_002273B8[4];
                    func_000256A0(0x18, data_002273B8[4]);
                    scene->saved[4] = 0;
                    scene->pieces[4] = piece;
                    result = 0;
                }
            } else {
                func_000256A0(0x18, scene->pieces[4]);
                result = 0;
            }
        case 5:
            if (func_000256C0(0x18, 0) == 0 && result != 1) {
                return;
            }
            if (result == 0) {
                scene->func_00120C70(4);
            }
            step = 6;
            state = 8;
            return;
        }
        return;
    case 8:
        if (func_00024650()) {
            func_00024620(0, 1.0f / 60.0f);
            state = 0x14;
            scene->time = 0.0f;
            scene->held = 0;
        }
        return;
    case 0x14:
        scene->time += 1.0f;
        if (scene->time > 299.0f) {
            scene->time = 299.0f;
            scene->alpha = 0.0f;
            state = 0x15;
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
    case 0x15:
        scene->alpha += 0.08f;
        if (scene->alpha >= 1.0f || scene->held) {
            scene->held = 0;
            scene->alpha = 1.0f;
            state = 2;
            scene->func_00132D60();
        }
        return;
    case 2:
        if (scene->busy != 0) {
            scene->func_00132D60();
            return;
        }
        loaded = scene->func_00132D60();
        if (loaded < 0) {
            timer = 10;
            state = 5;
            return;
        }
        if (loaded > 0) {
            state = scene->stage == 5 ? 10 : 3;
            scene->column = 0;
            scene->row = 0;
        }
        return;
    case 10:
        scene->results[scene->mode] = scene->func_0012F2B0(scene->mode);
        state = 0xb;
        return;
    case 0xb:
        if (data_0022FCE0->func_000127E0(0x1c8)) {
            menu->func_00124910();
            state = 3;
        }
        scene->func_00132F60();
        return;
    case 0x13:
        scene->results[scene->mode] = scene->func_0012F1D0(scene->mode);
        scene->func_00132F60();
        menu->func_00124910();
        state = 2;
        menu->func_00124B20();
        return;
    case 3:
        menu->func_001248C0();
        if (scene->busy == 0) {
            loaded = scene->func_00132FB0();
            if (loaded < 0) {
                state = 2;
            }
            if (loaded > 0) {
                if (scene->stage == 5) {
                    if (scene->column >= 0 && scene->column <= 6) {
                        scene->piece = (scene->row + scene->page * 4) * 7 + scene->column;
                        scene->used = 1;
                        if (scene->marks_90e[scene->piece] == 0) {
                            menu->func_00124B20();
                            return;
                        }
                    } else {
                        if (scene->mode == 8) {
                            if (scene->column == -1 && --scene->page < 0) {
                                scene->page = 0;
                            }
                            if (scene->column == 7 && ++scene->page > 9) {
                                scene->page = 9;
                            }
                        }
                        menu->func_00124B20();
                        return;
                    }
                } else {
                    scene->piece = scene->row * 7 + scene->column;
                    scene->used = 1;
                    if (data_001EFFB0.func_0003A2B0(scene->stage, scene->piece) == 0) {
                        menu->func_00124B20();
                        return;
                    }
                    scene->piece += scene->stage * 0x1c;
                }
                scene->chosen = 1;
                if (scene->stage == 5) {
                    int piece = scene->piece;
                    scene->slot = scene->slots_a26[piece];
                } else {
                    scene->slot = scene->stage;
                }
                if (scene->stage == 5) {
                    pieceMode = 0;
                } else {
                    pieceMode = 2;
                }
                if ((unsigned int)scene->slot >= 4) {
                    pieceMode++;
                }
                scene->func_00122490(scene->slot);
                ((Object_00120EA0 *)scene)->func_00120EA0(pieceMode);
                state = 0xc;
                if (scene->stage == 5) {
                    scene->savedPiece = scene->pieces[scene->slot];
                    scene->savedUsed = scene->saved[scene->slot];
                    scene->pieces[scene->slot] = scene->piece;
                    scene->saved[scene->slot] = 1;
                } else {
                    scene->savedPiece = scene->pieces[scene->stage];
                    scene->savedUsed = scene->saved[scene->stage];
                    scene->pieces[scene->stage] = scene->row * 7 + scene->column;
                    scene->pieces[scene->stage] += scene->stage * 0x1c;
                    scene->saved[scene->slot] = 0;
                }
            }
        }
        menu->func_00124B20();
        return;
    case 0x12:
        if (data_00251EE8 & 5) {
            ((Object_00070850 *)scene)->func_00070960(0);
            state = 0x11;
        }
        menu->func_00124B20();
        return;
    case 0xc:
        if (scene->stage == 5) {
            if (scene->func_0012EEF0(scene->used, scene->piece) == 0) {
                state = 0x12;
                return;
            }
            state = 0x10;
            scene->fade = 0.0f;
        } else {
            func_000256A0(0x18, scene->piece);
            state = 0xd;
        }
        menu->func_00124B20();
        return;
    case 0x10:
        scene->fade += 0.08f;
        if (scene->fade >= 1.0f) {
            scene->fade = 1.0f;
            state = 4;
        }
        menu->func_00124B20();
        return;
    case 0x11:
        scene->fade -= 0.08f;
        if (scene->fade <= 0.0f) {
            scene->fade = 0.0f;
            scene->pieces[scene->slot] = scene->savedPiece;
            scene->saved[scene->slot] = scene->savedUsed;
            scene->func_001225F0(scene->slot);
            if (scene->saved[scene->slot]) {
                scene->func_0012EEF0(scene->saved[scene->slot], scene->pieces[scene->slot]);
            }
            ((Object_00120EA0 *)scene)->func_00120EF0(pieceMode);
            state = 3;
        }
        menu->func_00124B20();
        return;
    case 0xe:
        if (func_000256C0(0x18, 0)) {
            scene->func_00120C70(scene->slot);
            state = 3;
        }
        menu->func_00124B20();
        return;
    case 0xd:
        if (func_000256C0(0x18, 0)) {
            scene->func_00120C70(scene->stage);
            state = 0x10;
            scene->fade = 0.0f;
        }
        menu->func_00124B20();
        return;
    case 4:
        if (scene->busy != 0) {
            menu->func_00124B20();
            return;
        }
        loaded = scene->func_0012CAA0();
        if (loaded == 1) {
            state = 2;
        } else if (loaded == -1) {
            state = 0x11;
        }
        menu->func_00124B20();
        return;
    case 5:
        state = 6;
        return;
    case 6: {
        for (int i = 0; i < 5; i++) {
            int value = scene->pieces[i];
            int saved = scene->saved[i];
            data_001EFFB0.func_0003A7F0(0, i, value, 0);
            data_001EFFB0.func_0003A840(0, i, saved, 0);
            if (saved) {
                func_001247F0(i);
            }
        }
        state = 0x17;
        if (data_00258F74) {
            operator delete(data_00258F74);
            data_00258F74 = 0;
        }
        if (data_00258F78) {
            operator delete(data_00258F78);
            data_00258F78 = 0;
        }
        if (data_00258F7C) {
            operator delete(data_00258F7C);
            data_00258F7C = 0;
        }
        if (data_00258F80) {
            operator delete(data_00258F80);
            data_00258F80 = 0;
        }
        if (data_00258F84) {
            operator delete(data_00258F84);
            data_00258F84 = 0;
        }
        data_00251F24->func_000666F0(0, 1);
        return;
    }
    case 0x17:
        state = 0x18;
        scene->func_00120510();
        scene->func_00132580();
        scene->func_001205D0();
        return;
    case 0x18:
        if (func_000256A0(0x19, 4) == 1) {
            state = 0x19;
        }
        return;
    case 0x19:
        if (func_000256C0(0x19, 0)) {
            state = 0x1a;
        }
        return;
    case 0x1a:
        data_00251F24->func_000667D0();
        func_00011BE0(this);
        func_00011C20(child);
        func_00025740(0x19, 0);
        return;
    case 7:
        if (timer++ > 10 && func_00024650()) {
            func_00011BE0(this);
            func_00011C20(child);
        }
        return;
    case 9:
        scene->shown[20] = 1;
        scene->shown[19] = 1;
        scene->shown[17] = 1;
        scene->shown[15] = 1;
        scene->shown[23] = 1;
        scene->shown[11] = 1;
        if (func_00024650()) {
            func_00011BE0(this);
            func_00011C20(child);
        }
        return;
    }
}
