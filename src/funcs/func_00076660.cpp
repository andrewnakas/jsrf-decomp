int func_00119540(int group, int index, void *position);
void func_00024620(unsigned int color, float step);

struct Object_0011F7A0 {
    int func_0011F7A0();
};

struct Game {
    void func_000127C0(int index, unsigned int value);
    void *func_000128C0(int id);
};

extern Game *data_0022FCE0;

struct Object_00039BE0 {
    void func_0003A4A0(int first, int second);
};

extern Object_00039BE0 data_001EFFB0;

// A page's row: the page to go back to (+0xc).
struct Row_00076660 {
    int unknown_00;
    int count;
    int cursor;
    int back;
};

struct Object_00074D60 {
    char unknown_000[0x98];
    int state;
    char unknown_09c[4];
    int page;
    char unknown_0a4[4];
    int unknown_0a8;
    int unknown_0ac;
    Row_00076660 *rows;
    char unknown_0b4[0xbc];
    int node_170;

    void func_00074F10(int page, int show);
    void func_00076660();
};

// Goes back from the current page (+0xa0) to its row's page (func_00074F10 hides the old one and shows the new one),
// with sound 8/2: page 0 instead clears the game's entries 0x1a3, 0x1a4 and 0x1aa and fades out (1/12) to state 7;
// page 5 only when node +0x170 exists and its func_0011F7A0 says so; page 13 first hands +0xa8/+0xac to func_0003A4A0
// of 0x1EFFB0; pages 7 and 16 do not show the new page.
void Object_00074D60::func_00076660()
{
    switch (page) {
    case 0:
        data_0022FCE0->func_000127C0(0x1a3, 0);
        data_0022FCE0->func_000127C0(0x1a4, 0);
        data_0022FCE0->func_000127C0(0x1aa, 0);
        state = 7;
        func_00024620(0xff000000, 0.083333336f);
        break;
    case 16:
        func_00074F10(0x10, 0);
        page = rows[page].back;
        break;
    case 5: {
        Object_0011F7A0 *node = (Object_0011F7A0 *)data_0022FCE0->func_000128C0(node_170);
        if (node && node->func_0011F7A0()) {
            func_00074F10(page, 0);
            page = rows[page].back;
            func_00074F10(page, 1);
        }
        break;
    }
    case 7:
        func_00074F10(7, 0);
        page = rows[page].back;
        break;
    case 13:
        data_001EFFB0.func_0003A4A0(unknown_0a8, unknown_0ac);
        func_00074F10(page, 0);
        page = rows[page].back;
        func_00074F10(page, 1);
        break;
    default:
        func_00074F10(page, 0);
        page = rows[page].back;
        func_00074F10(page, 1);
        break;
    }
    func_00119540(8, 2, 0);
}
