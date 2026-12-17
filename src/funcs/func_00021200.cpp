// An object of the state's lists at +0x9c: slot 5 takes two values, slot 6 follows another item.
struct Item_00021200 {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5(int first, int second);
    virtual void slot6(Item_00021200 *item);

    char unknown_04[0x70];
    float weight;
    int unknown_78;
    int phase;
};

struct State_00021200 {
    char unknown_00[0x70];
    int *kinds;
    char unknown_74[0x4];
    int *resets;
    char unknown_7c[0x1c];
    int *counts;
    Item_00021200 ***items;
    Item_00021200 **others;
};

struct Info_00021200 {
    int unknown_00;
    int slot;
};

struct Entry_00021200 {
    char unknown_00[0x8];
    Info_00021200 *info;
    char unknown_0c[0x50];
    int value;
    char unknown_60[0x20];
    int key;
};

// Node child with the table at 0x1C4BA8 (destructor 0x22990); 0x21320 runs the member-pointer table at 0x1EBD60
// by each entry's kind.
struct Object_00022990 {
    char unknown_00[0xdc];
    State_00021200 *state;
    Entry_00021200 **entries;

    void func_00021200(int index, int key, int first, int second);
};

// Kinds 1, 7, 8 and 11 of the table at 0x1EBD60: when entry `index` holds `key` (+0x80): for a slot of kind 4, slot 5
// (0, 0) of its other item; otherwise each item of the slot: the first takes the value and the entry's +0x5c (or 0, 0)
// through slot 5, the others follow the first (slot 6); a slot marked at +0x78 also resets the item's +0x7c and +0x74
// (1.0) and has it done again.
void Object_00022990::func_00021200(int index, int key, int first, int second)
{
    State_00021200 *list = state;
    Entry_00021200 *entry = entries[index];
    if (entry->key == key) {
        int slot = entry->info->slot;
        if (list->kinds[slot] == 4) {
            list->others[slot]->slot5(0, 0);
            return;
        }
        for (int i = 0; i < list->counts[slot]; i++) {
            Item_00021200 *item = list->items[slot][i];
            if (item) {
                if (i == 0) {
                    if (first)
                        item->slot5(first, entry->value);
                    else
                        item->slot5(0, 0);
                } else {
                    item->slot6(list->items[slot][0]);
                }
                if (list->resets[slot]) {
                    item->phase = 0;
                    item->weight = 1.0f;
                    if (i == 0) {
                        if (first)
                            item->slot5(first, entry->value);
                        else
                            item->slot5(0, 0);
                    } else {
                        item->slot6(list->items[slot][0]);
                    }
                } else {
                    if (i == 0) {
                        if (first)
                            item->slot5(first, entry->value);
                        else
                            item->slot5(0, 0);
                    } else {
                        item->slot6(list->items[slot][0]);
                    }
                }
            }
        }
    }
}
