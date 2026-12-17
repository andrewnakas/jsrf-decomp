int func_00119540(int group, int index, void *position);
void func_00024620(unsigned int color, float step);
void func_000681C0(int value, int info);
void func_0006F520(int value);

struct Object_0011F740 {
    void func_0011F740();
};

struct Game {
    void func_000127C0(int index, unsigned int value);
    void *func_000128C0(int id);
};

extern Game *data_0022FCE0;

struct Object_00039BE0 {
    void func_0003A4A0(int first, int second);
    void func_0003A4E0(int value);
    void func_0003A500(int value);
    int func_0003A510();
};

extern Object_00039BE0 data_001EFFB0;

struct Slot_00047080 {
    int unknown_00[2];
    int unknown_08;
    int unknown_0c;
    char unknown_10[0x40];
};

struct Info_00047080 {
    Slot_00047080 slots[9];
};

struct Object_00047110 {
    int func_000470C0(Info_00047080 *info);
};

extern Object_00047110 data_001F97A8;
extern int data_00251F20;

// A page's row: how many items it has (+0x4), the one picked (+0x8) and the page to go back to (+0xc).
struct Row_00075E90 {
    int unknown_00;
    int count;
    int cursor;
    int back;
};

// An item of a page's list (0x10 bytes): the page it opens (+0x4), whether it can be picked (+0x8), its value (+0xc).
struct Item_00075E90 {
    int unknown_00;
    int page;
    int enabled;
    int value;
};

struct Object_00074D60 {
    char unknown_000[0x98];
    int state;
    int stay;
    int page;
    char unknown_0a4[0xc];
    Row_00075E90 *rows;
    Item_00075E90 *items[14];
    char unknown_0ec[0x84];
    int node_170;
    char unknown_174[4];
    unsigned int itemCount;

    void func_00074F10(int page, int show);
    void func_00075560();
    void func_00075E90();
};

// Picks the current item of the current page (+0xa0), with sound 8/0. On the main page (0) the picked row opens
// another page, starts the game (state 7 after setting the game's entries 0x1a3, 0x1a4 and 0x1aa) or fades out;
// a page opened with +0x9c clear starts the game at once, otherwise it is shown. Page 1 loads (0, through
// func_000470C0 of 0x1F97A8, page 12) or resets the settings (1, page 13); pages 3 and 8 to 11 start the game with
// the picked item's value and page in entries 5 and 6; page 5 hands the value to node +0x170; page 13 applies the
// settings and goes back.
void Object_00074D60::func_00075E90()
{
    switch (page) {
    case 0:
        switch (rows[0].cursor) {
        case 3:
            data_0022FCE0->func_000127C0(0x1a3, 0);
            data_0022FCE0->func_000127C0(0x1a4, rows[page].cursor);
            data_0022FCE0->func_000127C0(0x1aa, 1);
            data_0022FCE0->func_000127C0(0x1a7, 1);
            state = 7;
            func_00024620(0xff000000, 0.083333336f);
            break;
        case 4: {
            func_00074F10(0, 0);
            page = items[0][rows[0].cursor].page;
            int current = data_001EFFB0.func_0003A510();
            for (unsigned int i = 0; i < itemCount; i++) {
                if (current == items[page][i].value) {
                    rows[page].cursor = i;
                    break;
                }
            }
            if (!stay) {
                data_0022FCE0->func_000127C0(0x1a3, page);
                data_0022FCE0->func_000127C0(0x1a4, rows[page].cursor);
                data_0022FCE0->func_000127C0(0x1aa, 1);
                state = 7;
            } else {
                func_00074F10(page, 1);
            }
            break;
        }
        case 1:
            func_00074F10(0, 0);
            data_0022FCE0->func_000127C0(0x1a3, 0);
            if (stay)
                data_0022FCE0->func_000127C0(0x1a4, 1);
            else
                data_0022FCE0->func_000127C0(0x1a4, 0);
            data_0022FCE0->func_000127C0(0x1aa, 2);
            state = 7;
            break;
        case 5:
            func_00074F10(0, 0);
            page = items[0][rows[0].cursor].page;
            rows[page].cursor = 0;
            while (!items[page][rows[page].cursor].enabled) {
                rows[page].cursor++;
                if (rows[page].cursor > rows[page].count - 1)
                    rows[page].cursor = 0;
            }
            if (!stay) {
                data_0022FCE0->func_000127C0(0x1a3, page);
                data_0022FCE0->func_000127C0(0x1a4, rows[page].cursor);
                data_0022FCE0->func_000127C0(0x1aa, 1);
                state = 7;
            } else {
                func_00074F10(page, 1);
            }
            break;
        case 2:
            func_00074F10(0, 0);
            page = items[0][rows[0].cursor].page;
            rows[page].cursor = 0;
            while (!items[page][rows[page].cursor].enabled) {
                rows[page].cursor++;
                if (rows[page].cursor > rows[page].count - 1)
                    rows[page].cursor = 0;
            }
            func_00074F10(page, 1);
            break;
        default:
            func_00074F10(0, 0);
            page = items[0][rows[0].cursor].page;
            rows[page].cursor = 0;
            func_00074F10(page, 1);
            break;
        }
        break;
    case 6:
        func_00074F10(6, 0);
        page = items[6][rows[6].cursor].page;
        rows[page].cursor = 0;
        while (!items[page][rows[page].cursor].enabled) {
            rows[page].cursor++;
            if (rows[page].cursor > rows[page].count - 1)
                rows[page].cursor = 0;
        }
        func_00074F10(page, 1);
        break;
    case 1:
        switch (rows[1].cursor) {
        case 0: {
            Info_00047080 info;
            if (data_001F97A8.func_000470C0(&info)) {
                func_00074F10(page, 0);
                page = 12;
                func_000681C0(0, (int)&info);
            } else {
                state = 5;
                func_0006F520(data_00251F20);
            }
            rows[page].cursor = 0;
            break;
        }
        case 1:
            func_00075560();
            func_00074F10(page, 0);
            page = 13;
            rows[13].cursor = 0;
            if (!stay) {
                data_0022FCE0->func_000127C0(0x1a3, page);
                data_0022FCE0->func_000127C0(0x1a4, rows[page].cursor);
                data_0022FCE0->func_000127C0(0x1aa, 1);
                state = 7;
            } else {
                func_00074F10(page, 1);
            }
            break;
        }
        break;
    case 13:
        data_001EFFB0.func_0003A4E0(items[13][0].value);
        data_001EFFB0.func_0003A4A0(items[13][1].value, items[13][2].value);
        func_00074F10(page, 0);
        page = rows[page].back;
        func_00074F10(page, 1);
        break;
    case 5: {
        Object_0011F740 *node = (Object_0011F740 *)data_0022FCE0->func_000128C0(node_170);
        if (node) {
            data_001EFFB0.func_0003A500(items[5][rows[page].cursor].value);
            node->func_0011F740();
        }
        break;
    }
    case 7:
        func_00074F10(7, 0);
        page = rows[page].back;
        break;
    case 8:
    case 9:
    case 10:
    case 11:
        data_0022FCE0->func_000127C0(0x1a3, page);
        data_0022FCE0->func_000127C0(0x1a4, rows[page].cursor);
        data_0022FCE0->func_000127C0(5, items[page][rows[page].cursor].value);
        data_0022FCE0->func_000127C0(6, items[page][rows[page].cursor].page);
        data_0022FCE0->func_000127C0(0x1aa, 1);
        state = 7;
        break;
    case 3:
        data_0022FCE0->func_000127C0(0x1a3, 3);
        data_0022FCE0->func_000127C0(0x1a4, rows[page].cursor);
        data_0022FCE0->func_000127C0(5, 0x22);
        data_0022FCE0->func_000127C0(6, rows[page].cursor);
        data_0022FCE0->func_000127C0(0x1aa, 3);
        state = 7;
        break;
    }
    func_00119540(8, 0, 0);
}
