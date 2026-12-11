/* fuzzy: 99.2 */
void *operator new(unsigned int size);

struct Object_00039BE0 {
    int func_00039D10(unsigned int index);
    int func_00039D40(int *values, unsigned int count);
    void func_00039D80(int *values, unsigned int count);
};

extern Object_00039BE0 data_001EFFB0;

// A wanted registration (0x20 bytes).
struct Want_0004D970 {
    int first;
    int second;
    char unknown_08[0x18];
};

struct Object_0004D8C0 {
    void func_0004D970(Want_0004D970 *wants, unsigned int count);
};

extern Object_0004D8C0 data_001FA05C;

// One entry of the set (0x20 bytes): its kind and value, the values it needs and the values it loads.
struct Entry_000521B0 {
    int kind;
    int value;
    int *needs;
    unsigned int needCount;
    int *loads;
    unsigned int loadCount;
    char unknown_18[8];
};

// What +0x1040 points at: its entries at +0x34.
struct Set_000521B0 {
    char unknown_00[0x34];
    Entry_000521B0 *entries;
    unsigned int count;
};

struct Object_0004ABA0 {
    char unknown_0000[0x5c];
    int state;
    char unknown_0060[4];
    Want_0004D970 *wants;
    unsigned int wantCount;
    int unknown_6c;
    int unknown_70;
    char unknown_0074[0xfcc];
    Set_000521B0 *set;

    unsigned int func_0004D5F0(unsigned int *list);
    void func_000521B0();
};

inline int Usable_000521B0(Entry_000521B0 *entry)
{
    if (entry->kind == 2 && (entry->value & 0x80000000) && entry->value != -1) {
        return data_001EFFB0.func_00039D10(entry->value & 0xff);
    }
    return 1;
}

// Builds the wanted registrations for the set at +0x1040 (room for its entries plus nine) at +0x64 with their count at
// +0x68: each entry whose needs are there (func_00039D40) and, for kind 2 with a negative value other than -1, whose
// value's low byte is there (func_00039D10) adds its kind and the low half of its value; kind 2 with -1 adds a kind 2
// for each value func_0004D5F0 picks. Then the entry's loads go to func_00039D80. The registrations go to
// func_0004D970 of the list at 0x1FA05C, +0x6c and +0x70 are cleared and the state becomes 8.
void Object_0004ABA0::func_000521B0()
{
    wants = (Want_0004D970 *)operator new((set->count + 9) * sizeof(Want_0004D970));
    wantCount = 0;
    for (unsigned int i = 0; i < set->count; i++) {
        if (!data_001EFFB0.func_00039D40(set->entries[i].needs, set->entries[i].needCount)) {
            continue;
        }
        if (!Usable_000521B0(&set->entries[i])) {
            continue;
        }
        if (set->entries[i].kind == 2 && set->entries[i].value == -1) {
            unsigned int list[9];
            unsigned int picked = func_0004D5F0(list);
            for (unsigned int j = 0; j < picked; j++) {
                wants[wantCount].first = 2;
                wants[wantCount].second = list[j];
                ++wantCount;
            }
        } else {
            wants[wantCount].first = set->entries[i].kind;
            wants[wantCount].second = set->entries[i].value & 0xffff;
            wantCount++;
        }
        data_001EFFB0.func_00039D80(set->entries[i].loads, set->entries[i].loadCount);
    }
    data_001FA05C.func_0004D970(wants, wantCount);
    unknown_6c = 0;
    unknown_70 = 0;
    state = 8;
}
