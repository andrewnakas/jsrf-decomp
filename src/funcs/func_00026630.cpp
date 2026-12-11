// A pointer table and its length.
struct Table_00026630 {
    void **entries;
    unsigned int count;
};

struct Item_00026630 {
    int key;
    Table_00026630 tables_04[2];
    char unknown_14[0x18];
    Table_00026630 tables_2c[6];
    Table_00026630 table_5c;
    char unknown_64[8];
    Item_00026630 *next;
};

struct Object_000265A0 {
    char unknown_0000[0x161c];
    Item_00026630 *items;

    void *func_00026630(int key, int kind, unsigned int index);
};

// Entry `index` of table `kind` of the item with this key in the list at +0x161c, or 0 when there is none. The
// index counts from key * 0x400, except for kind 7.
void *Object_000265A0::func_00026630(int key, int kind, unsigned int index)
{
    for (Item_00026630 *item = items; item; item = item->next) {
        if (item->key == key) {
            switch (kind) {
            case 0:
                index -= key * 0x400;
                if (index < item->tables_04[0].count) {
                    return item->tables_04[0].entries[index];
                }
                break;
            case 1:
                index -= key * 0x400;
                if (index < item->tables_04[1].count) {
                    return item->tables_04[1].entries[index];
                }
                break;
            case 4:
                index -= key * 0x400;
                if (index < item->tables_2c[2].count) {
                    return item->tables_2c[2].entries[index];
                }
                break;
            case 2:
                index -= key * 0x400;
                if (index < item->tables_2c[0].count) {
                    return item->tables_2c[0].entries[index];
                }
                break;
            case 3:
                index -= key * 0x400;
                if (index < item->tables_2c[1].count) {
                    return item->tables_2c[1].entries[index];
                }
                break;
            case 5:
                index -= key * 0x400;
                if (index < item->tables_2c[3].count) {
                    return item->tables_2c[3].entries[index];
                }
                break;
            case 6:
                index -= key * 0x400;
                if (index < item->tables_2c[4].count) {
                    return item->tables_2c[4].entries[index];
                }
                break;
            case 7:
                if (index < item->tables_2c[5].count) {
                    return item->tables_2c[5].entries[index];
                }
                break;
            case 8:
                index -= key * 0x400;
                if (index < item->table_5c.count) {
                    return item->table_5c.entries[index];
                }
                break;
            }
            return 0;
        }
    }
    return 0;
}
