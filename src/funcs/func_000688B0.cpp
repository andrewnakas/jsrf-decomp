struct Row_000687D0 {
    int unknown_00;
    int count;
    int cursor;
    int unknown_0c;
};

struct Settings_000676A0 {
    Row_000687D0 rows[3];
};

struct Item_000687D0 {
    char unknown_00[8];
    int shown;
    char unknown_0c[4];
    int left;
    int right;
    int up;
    int down;
};

struct Object_00067980 {
    char unknown_000[0xa8];
    int step;
    char unknown_0ac[0x290];
    Settings_000676A0 *settings;
    Item_000687D0 *items;
    Item_000687D0 *listItems;

    void func_000688B0();
};

// Moves the menu cursor right in Object_00067980 for step 0 (grid graph with fallback scan) or step 2 (wrapping counter).
void Object_00067980::func_000688B0()
{
    switch (step) {
    case 2:
        settings->rows[2].cursor++;
        if (settings->rows[step].cursor > settings->rows[step].count - 1) {
            settings->rows[step].cursor = 0;
        }
        break;
    case 0: {
        Item_000687D0 *table = items;
        int cursor = settings->rows[step].cursor;
        int index = table[cursor].right;
        while (!table[index].shown) {
            index = table[index].right;
        }
        if (index == cursor) {
            int other = table[index ? table[cursor].up : 8].right;
            while (!table[other].shown) {
                other = table[other].right;
                if ((index && other == table[cursor].up) || (!index && other == table[8].right)) {
                    settings->rows[step].cursor = index;
                    return;
                }
            }
            if (other != -1) {
                settings->rows[step].cursor = other;
                return;
            }
        }
        settings->rows[step].cursor = index;
        break;
    }
    }
}
