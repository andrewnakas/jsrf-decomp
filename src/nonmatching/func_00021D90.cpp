/* fuzzy: 87.6 */
// What +0xc of an entry points at.
struct Object_000800D0 {
    void func_00080150(int first, int second, int third);
    void func_000801A0(int first, int second, int third);
};

extern int data_001EBDCC[3][4];

// What +0x8 of an entry points at: per key at +0xec a slot of the entry's +0x90 and the value it takes.
struct Info_00021D90 {
    int unknown_00;
    int slot;
    int unknown_08;
    char unknown_0c[0xdc];
    unsigned int count;
    unsigned int *keys;
    int *slots;
    int *values;
};

// The three values of an entry (-1: none).
struct Values_00021D90 {
    int values[3];
};

struct Entry_00021D90 {
    char unknown_00[8];
    Info_00021D90 *info;
    Object_000800D0 *object;
    char unknown_10[0x6c];
    int unknown_7c;
    char unknown_80[0x10];
    Values_00021D90 values;
};

struct State_00021D90 {
    char unknown_000[0x64];
    unsigned int count;
    int *active;
    char unknown_06c[0x1c];
    int *modes;
    char unknown_08c[0x30];
    int *firsts;
    int *seconds;
    int *thirds;
};

// Node child with the table at 0x1C4BA8.
struct Object_00022990 {
    char unknown_00[0x94];
    unsigned int key;
    char unknown_98[0x44];
    State_00021D90 *state;
    Entry_00021D90 **entries;

    void func_00021D90(unsigned int index);
};

// Called by func_00023790 for every entry: with any slots and the entry's slot active, sets the entry's three values
// (+0x90) whose key is +0x94; then, when the entry's kind has +0x8 set and its slot's mode is 2, passes the values
// below 4 through the tables at 0x1EBDCC (the first one 0 becomes 1 with +0x7c positive) to the object's
// func_00080150, and the values from 4 up through the block's tables at +0xbc, +0xc0 and +0xc4 to its func_000801A0.
void Object_00022990::func_00021D90(unsigned int index)
{
    Entry_00021D90 *entry = entries[index];
    Info_00021D90 *info = entry->info;
    if (state->count > 0 && state->active[info->slot]) {
        for (unsigned int i = 0; i < info->count; i++) {
            if (info->keys[i] == key)
                entry->values.values[info->slots[i]] = info->values[i];
        }
        if (entry->info->unknown_08 && state->modes[entry->info->slot] == 2) {
            Values_00021D90 copy = entry->values;
            for (unsigned int j = 0; j <= 2; j++) {
                if (copy.values[j] >= 4)
                    copy.values[j] = -1;
            }
            if (copy.values[0] == 0 && entry->unknown_7c > 0)
                copy.values[0] = 1;
            for (int k = 0; k < 3; k++) {
                if (copy.values[k] >= 0)
                    copy.values[k] = data_001EBDCC[k][copy.values[k]];
            }
            entry->object->func_00080150(copy.values[0], copy.values[1], copy.values[2]);
            int first = 0;
            int second = 0;
            int third = 0;
            if (entry->values.values[0] >= 4)
                first = state->firsts[entry->values.values[0] - 4];
            if (entry->values.values[1] >= 4)
                second = state->seconds[entry->values.values[1] - 4];
            if (entry->values.values[2] >= 4)
                third = state->thirds[entry->values.values[2] - 4];
            entry->object->func_000801A0(first, second, third);
        }
    }
}
