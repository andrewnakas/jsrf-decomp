int func_00119540(int a, int b, void *c);

struct Row_00079520 {
    int unknown_00;
    int count;
    int cursor;
    int unknown_0c;
};

struct Item_00079520 {
    int a;
    int unknown_04;
    int shown;
    int b;
    int left;
    int right;
    int up;
    int down;
};

struct Object_000780F0 {
    char unknown_000[0xa0];
    Row_00079520 *rows;
    Item_00079520 *tables[4];
    char unknown_0b4[0x3a4];
    int step;

    void func_00077E40(int a, int b, int c);
    int func_000791C0(int dir, int first, int cursor);
    void func_00079520();
};

// Moves the pause/garage menu cursor left for step 1 (linked grid with fallback func_000791C0) or step 3 (wrapping list),
// updating selection highlight via func_00077E40 and playing sound via func_00119540(8, 8, 0).
void Object_000780F0::func_00079520()
{
    switch (step) {
    case 1: {
        Item_00079520 *table = tables[1];
        Row_00079520 *r = rows;
        int cursor = r[1].cursor;
        int first = table[cursor].left;
        int next = table[cursor].left;
        while (!table[next].shown) {
            next = table[next].left;
            if (next == cursor) {
                next = func_000791C0(1, first, cursor);
                break;
            }
        }
        r[1].cursor = next;
        break;
    }
    case 3: {
        func_00077E40(0, 0, 0);
        int next = rows[step].cursor - 1;
        if (next < 0) {
            next = rows[step].count - 1;
        }
        while (!tables[step][next].shown) {
            next--;
            if (next < 0) {
                next = rows[step].count - 1;
            }
        }
        rows[step].cursor = next;
        func_00077E40(tables[step][next].a, tables[step][next].b, 1);
        break;
    }
    }
    func_00119540(8, 8, 0);
}
