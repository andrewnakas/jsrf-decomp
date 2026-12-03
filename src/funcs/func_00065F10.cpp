extern "C" void *memset(void *to, int value, unsigned int size);

// A built shape (0x1d8 bytes): its kind, whether it is negative and the 32 ids it holds (-1 for none) at +0xc8.
struct Shape_00065F10 {
    unsigned int kind;
    int negative;
    char unknown_008[0xc0];
    int ids[32];
    char unknown_148[0x90];
};

// What func_00065F10 checks against: the asking slot, its key and the shapes.
struct Table_00065F10 {
    int index;
    int key;
    Shape_00065F10 *shapes;
};

struct Object_00039A10 {
    char unknown_00[0x14];
    int keys[32];

    int func_00065F10(Table_00065F10 *table, int *indices, unsigned int count);
};

// Whether the `count` shapes of the table named by `indices` allow the 32 slots' keys (+0x14): a kind 2 shape fails
// at once when a slot it holds has a key it does not allow (negative shapes: the table's key, other than the asking
// slot; others: any other key); kind 0 and 1 shapes mark such slots, and every slot of those keys must then be marked.
// Returns 0 without shapes.
int Object_00039A10::func_00065F10(Table_00065F10 *table, int *indices, unsigned int count)
{
    if (!count)
        return 0;
    int marks[32];
    memset(marks, 0, sizeof(marks));
    int same = 0;
    int other = 0;
    unsigned int i;
    for (i = 0; i < count; i++) {
        Shape_00065F10 *shape = &table->shapes[indices[i]];
        unsigned int j;
        if (shape->negative) {
            if (shape->kind > 1) {
                if (shape->kind == 2) {
                    for (j = 0; j < 32; j++) {
                        if (keys[j] >= 0 && keys[j] == table->key && j != table->index && shape->ids[j] >= 0)
                            return 0;
                    }
                }
            } else {
                for (j = 0; j < 32; j++) {
                    if (!marks[j] && keys[j] >= 0 && keys[j] == table->key && j != table->index && shape->ids[j] >= 0)
                        marks[j] = 1;
                }
                same = 1;
            }
        } else {
            if (shape->kind > 1) {
                if (shape->kind == 2) {
                    for (j = 0; j < 32; j++) {
                        if (keys[j] >= 0 && keys[j] != table->key && shape->ids[j] >= 0)
                            return 0;
                    }
                }
            } else {
                for (j = 0; j < 32; j++) {
                    if (!marks[j] && keys[j] >= 0 && keys[j] != table->key && shape->ids[j] >= 0)
                        marks[j] = 1;
                }
                other = 1;
            }
        }
    }
    for (unsigned int j = 0; j < 32; j++) {
        int marked = 0;
        int needed = 0;
        if (other && keys[j] >= 0 && keys[j] != table->key) {
            if (marks[j])
                marked = 1;
            needed = 1;
        }
        if (same && keys[j] >= 0 && keys[j] == table->key && j != table->index) {
            if (marks[j])
                marked = 1;
            needed = 1;
        }
        if (needed && !marked)
            return 0;
    }
    return 1;
}
