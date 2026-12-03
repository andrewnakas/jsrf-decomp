struct Object_0011F7A0 {
    int func_0011F7A0();
};

struct Game {
    void *func_000128C0(int id);
};

extern Game *data_0022FCE0;

// A page's row: how many items it has (+0x4) and the one picked (+0x8).
struct Row_00076850 {
    int unknown_00;
    int count;
    int cursor;
    int unknown_0c;
};

// An item of a page's list (0x10 bytes): whether it can be picked (+0x8).
struct Item_00076850 {
    char unknown_00[8];
    int enabled;
    int unknown_0c;
};

struct Object_00074D60 {
    char unknown_000[0xa0];
    int page;
    char unknown_0a4[0xc];
    Row_00076850 *rows;
    Item_00076850 *items[14];
    char unknown_0ec[0x84];
    int node_170;

    void func_00076850();
};

// Moves the current page's pick (+0xa0 page, rows at +0xb0) back one, wrapping to the last: page 13 always, page 5
// when node +0x170 exists and its func_0011F7A0 says so, pages 8 to 11 past the items that cannot be picked.
void Object_00074D60::func_00076850()
{
    switch (page) {
    case 13:
        rows[page].cursor--;
        if (rows[page].cursor < 0)
            rows[page].cursor = rows[page].count - 1;
        break;
    case 5: {
        Object_0011F7A0 *node = (Object_0011F7A0 *)data_0022FCE0->func_000128C0(node_170);
        if (node && node->func_0011F7A0()) {
            rows[page].cursor--;
            if (rows[page].cursor < 0)
                rows[page].cursor = rows[page].count - 1;
        }
        break;
    }
    case 8:
    case 9:
    case 10:
    case 11:
        rows[page].cursor--;
        if (rows[page].cursor < 0)
            rows[page].cursor = rows[page].count - 1;
        while (!items[page][rows[page].cursor].enabled) {
            rows[page].cursor--;
            if (rows[page].cursor < 0)
                rows[page].cursor = rows[page].count - 1;
        }
        break;
    }
}
