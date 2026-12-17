struct Game {
    void func_000126D0(int value);
    void func_000127C0(int index, unsigned int value);
    int func_000127E0(int index);
};

extern Game *data_0022FCE0;

struct Object_00039BE0 {
    int func_00039D40(int *keys, unsigned int count);
    void func_00039D80(int *keys, unsigned int count);
    int func_0003A8C0(unsigned int key);
};

extern Object_00039BE0 data_001EFFB0;
extern unsigned int data_00251EE8;

void func_00107340(void *arguments, int on);

struct Entry_00057DE0 {
    int *checkKeys;
    unsigned int checkCount;
    int *clearKeys;
    unsigned int clearCount;
    int kind;
    unsigned int flagKey;
    int action;
    char unknown_1c[0x38];
};

struct Table_00057DE0 {
    char unknown_000[0x18c];
    Entry_00057DE0 *entries;
    unsigned int count;
};

struct Object_0004ABA0 {
    char unknown_0000[0x50];
    int value_50;
    char unknown_0054[8];
    int value_5c;
    char unknown_0060[0xf58];
    Entry_00057DE0 *selected;
    char unknown_0fbc[0x84];
    Table_00057DE0 *table;

    void func_00053FB0(int action);
    int func_00057DE0();
};

// Scans table->entries for the first entry whose condition (data_001EFFB0.func_00039D40) holds and handles its kind
// (0xe2..0xee, 0xf2..0xf5, 0xf7..0xf8 select it and return its kind; 0xf6 checks Game::func_000127E0(0x1af); 0xf9
// checks data_001EFFB0.func_0003A8C0 and data_00251EE8 & 5 to fire func_00107340, clear keys and call func_00053FB0).
int Object_0004ABA0::func_00057DE0()
{
    int args[16];
    Entry_00057DE0 *entries = table->entries;
    for (unsigned int i = 0; i < table->count; i++) {
        if (!data_001EFFB0.func_00039D40(entries[i].checkKeys, entries[i].checkCount)) {
            continue;
        }
        switch (entries[i].kind) {
        case 0xe2:
        case 0xe3:
        case 0xe4:
        case 0xe5:
        case 0xe6:
        case 0xe7:
        case 0xe8:
        case 0xe9:
        case 0xea:
        case 0xeb:
        case 0xec:
        case 0xed:
        case 0xee:
        case 0xf2:
        case 0xf3:
        case 0xf4:
        case 0xf5:
        case 0xf7:
        case 0xf8:
            selected = &entries[i];
            return entries[i].kind;
        case 0xf6: {
            int value = data_0022FCE0->func_000127E0(0x1af);
            if (value == 0) {
                break;
            }
            if (value == 2) {
                if (value_50 == 0x61) {
                    data_0022FCE0->func_000126D0(0);
                    data_0022FCE0->func_000127C0(0x199, 0xe);
                    value_5c = 0x63;
                    return -1;
                } else {
                    data_0022FCE0->func_000126D0(0);
                    data_0022FCE0->func_000127C0(0x199, 0x14);
                    value_5c = 0x63;
                    return -1;
                }
            }
            selected = &entries[i];
            return entries[i].kind;
        }
        case 0xf9:
            if (data_001EFFB0.func_0003A8C0(entries[i].flagKey) && (data_00251EE8 & 5)) {
                args[0] = 0;
                args[1] = 1;
                args[2] = 0;
                func_00107340(args, 0);
                data_001EFFB0.func_00039D80(entries[i].clearKeys, entries[i].clearCount);
                func_00053FB0(entries[i].action);
            }
            break;
        }
    }
    return -1;
}
