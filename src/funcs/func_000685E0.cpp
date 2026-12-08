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

    void func_000685E0();
};

// Moves the menu cursor up in Object_00067980 for step 0 (grid graph with fallback scan) or step 1 (wrapping list).
void Object_00067980::func_000685E0()
{
    switch (step) {
    case 1: {
        int next = settings->rows[1].cursor - 1;
        if (next < 0) {
            next = settings->rows[1].count - 1;
        }
        while (!listItems[next].shown) {
            next--;
            if (next < 0) {
                next = settings->rows[1].count - 1;
            }
        }
        settings->rows[1].cursor = next;
        break;
    }
    case 0: {
        Item_000687D0 *table = items;
        int cursor = settings->rows[step].cursor;
        int first = table[cursor].up;
        int index = table[cursor].up;
        while (!table[index].shown) {
            index = table[index].up;
        }
        if (index == cursor) {
            int other = table[index ? first : 2].right;
            while (!table[other].shown) {
                other = table[other].right;
                if ((index && other == first) || (!index && other == table[2].right)) {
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
