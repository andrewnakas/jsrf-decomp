struct Object_00067030 {
    void func_00067030(int slot, int mode, int value);
};

extern Object_00067030 data_00251F2C;
extern int data_00251F20;

struct Object_00039BE0 {
    void func_0003A4A0(int first, int second);
};

extern Object_00039BE0 data_001EFFB0;

// A page's row: how many items it has (+0x4) and the one picked (+0x8).
struct Row_00076DC0 {
    int unknown_00;
    int count;
    int cursor;
    int back;
};

// An item of a page's list (0x10 bytes): whether it can be picked (+0x8) and its setting (+0xc).
struct Item_00076DC0 {
    char unknown_00[8];
    int enabled;
    union {
        int value;
        float level;
    };
};

struct Object_00074D60 {
    char unknown_000[0xa0];
    int page;
    char unknown_0a4[0xc];
    Row_00076DC0 *rows;
    Item_00076DC0 *items[14];

    void func_00076DC0();
};

// Right on the current page (+0xa0): page 1 moves its pick on (wrapping); pages 0, 3 and 6 move on past the items that
// cannot be picked; page 13 changes the picked setting: item 0 one up (above 1 it becomes 0; at 1 calls
// func_00067030(0x251F20, 1, 0) of 0x251F2C), items 1 and 2 0.05 up (no higher than 1) and handed with each other to
// func_0003A4A0 of 0x1EFFB0.
void Object_00074D60::func_00076DC0()
{
    switch (page) {
    case 1:
        rows[1].cursor++;
        if (rows[page].cursor > rows[page].count - 1)
            rows[page].cursor = 0;
        break;
    case 0:
    case 3:
    case 6:
        rows[page].cursor++;
        if (rows[page].cursor > rows[page].count - 1)
            rows[page].cursor = 0;
        while (!items[page][rows[page].cursor].enabled) {
            rows[page].cursor++;
            if (rows[page].cursor > rows[page].count - 1)
                rows[page].cursor = 0;
        }
        break;
    case 13:
        switch (rows[13].cursor) {
        case 0:
            items[13][0].value++;
            if (items[page][rows[page].cursor].value > 1)
                items[page][rows[page].cursor].value = 0;
            if (items[page][rows[page].cursor].value == 1)
                data_00251F2C.func_00067030(data_00251F20, 1, 0);
            break;
        case 1: {
            float level = items[13][1].level + 0.05f;
            if (level > 1.0f)
                level = 1.0f;
            items[13][1].level = level;
            data_001EFFB0.func_0003A4A0(items[13][1].value, items[13][2].value);
            break;
        }
        case 2: {
            float level = items[13][2].level + 0.05f;
            if (level > 1.0f)
                level = 1.0f;
            items[13][2].level = level;
            data_001EFFB0.func_0003A4A0(items[13][1].value, items[13][2].value);
            break;
        }
        }
        break;
    }
}
