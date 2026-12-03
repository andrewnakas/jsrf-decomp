int func_000256C0(unsigned int index, int argument);

struct Object_00039BE0 {
    void func_00039D80(int *values, unsigned int count);
};

extern Object_00039BE0 data_001EFFB0;

struct Object_0004D8C0 {
    void func_0004D8C0(int first, int second);
};

extern Object_0004D8C0 data_001FA05C;

struct Entry_0005BA00 {
    int unknown_00;
    int unknown_04;
    int *values;
    unsigned int count;
    int kind;
    int argument;
    char unknown_18[0x3c];
};

struct Object_0004ABA0 {
    char unknown_000[0x238];
    int loading;
    int loadIndex;

    void func_000585E0(Entry_0005BA00 *entries, unsigned int index);
    void func_0005B570(int *values, unsigned int count);
};

// Polls the active async load (kinds 0x2c..0x39 -> channels 1..2, 5..16) via func_000256C0, committing its
// flag values and registering it in data_001FA05C when ready, then executes func_000585E0 for all `count` entries.
void Object_0004ABA0::func_0005B570(int *values, unsigned int count)
{
    Entry_0005BA00 *entries = (Entry_0005BA00 *)values;
    if (loading) {
        switch (entries[loadIndex].kind) {
        case 0x2c:
            if (func_000256C0(1, entries[loadIndex].argument)) {
                data_001EFFB0.func_00039D80(entries[loadIndex].values, entries[loadIndex].count);
                data_001FA05C.func_0004D8C0(1, 0);
                loading = 0;
                loadIndex = 0;
            }
            break;
        case 0x2d:
            if (func_000256C0(2, entries[loadIndex].argument)) {
                data_001EFFB0.func_00039D80(entries[loadIndex].values, entries[loadIndex].count);
                data_001FA05C.func_0004D8C0(2, entries[loadIndex].argument);
                loading = 0;
                loadIndex = 0;
            }
            break;
        case 0x2e:
            if (func_000256C0(5, entries[loadIndex].argument)) {
                data_001EFFB0.func_00039D80(entries[loadIndex].values, entries[loadIndex].count);
                data_001FA05C.func_0004D8C0(5, entries[loadIndex].argument);
                loading = 0;
                loadIndex = 0;
            }
            break;
        case 0x2f:
            if (func_000256C0(6, entries[loadIndex].argument)) {
                data_001EFFB0.func_00039D80(entries[loadIndex].values, entries[loadIndex].count);
                data_001FA05C.func_0004D8C0(6, entries[loadIndex].argument);
                loading = 0;
                loadIndex = 0;
            }
            break;
        case 0x30:
            if (func_000256C0(7, entries[loadIndex].argument)) {
                data_001EFFB0.func_00039D80(entries[loadIndex].values, entries[loadIndex].count);
                data_001FA05C.func_0004D8C0(7, entries[loadIndex].argument);
                loading = 0;
                loadIndex = 0;
            }
            break;
        case 0x31:
            if (func_000256C0(8, entries[loadIndex].argument)) {
                data_001EFFB0.func_00039D80(entries[loadIndex].values, entries[loadIndex].count);
                data_001FA05C.func_0004D8C0(8, entries[loadIndex].argument);
                loading = 0;
                loadIndex = 0;
            }
            break;
        case 0x32:
            if (func_000256C0(9, entries[loadIndex].argument)) {
                data_001EFFB0.func_00039D80(entries[loadIndex].values, entries[loadIndex].count);
                data_001FA05C.func_0004D8C0(9, entries[loadIndex].argument);
                loading = 0;
                loadIndex = 0;
            }
            break;
        case 0x33:
            if (func_000256C0(0xa, entries[loadIndex].argument)) {
                data_001EFFB0.func_00039D80(entries[loadIndex].values, entries[loadIndex].count);
                data_001FA05C.func_0004D8C0(0xa, entries[loadIndex].argument);
                loading = 0;
                loadIndex = 0;
            }
            break;
        case 0x34:
            if (func_000256C0(0xb, entries[loadIndex].argument)) {
                data_001EFFB0.func_00039D80(entries[loadIndex].values, entries[loadIndex].count);
                data_001FA05C.func_0004D8C0(0xb, entries[loadIndex].argument);
                loading = 0;
                loadIndex = 0;
            }
            break;
        case 0x35:
            if (func_000256C0(0xc, entries[loadIndex].argument)) {
                data_001EFFB0.func_00039D80(entries[loadIndex].values, entries[loadIndex].count);
                data_001FA05C.func_0004D8C0(0xc, entries[loadIndex].argument);
                loading = 0;
                loadIndex = 0;
            }
            break;
        case 0x36:
            if (func_000256C0(0xd, entries[loadIndex].argument)) {
                data_001EFFB0.func_00039D80(entries[loadIndex].values, entries[loadIndex].count);
                data_001FA05C.func_0004D8C0(0xd, entries[loadIndex].argument);
                loading = 0;
                loadIndex = 0;
            }
            break;
        case 0x37:
            if (func_000256C0(0xe, entries[loadIndex].argument)) {
                data_001EFFB0.func_00039D80(entries[loadIndex].values, entries[loadIndex].count);
                data_001FA05C.func_0004D8C0(0xe, entries[loadIndex].argument);
                loading = 0;
                loadIndex = 0;
            }
            break;
        case 0x38:
            if (func_000256C0(0xf, entries[loadIndex].argument)) {
                data_001EFFB0.func_00039D80(entries[loadIndex].values, entries[loadIndex].count);
                data_001FA05C.func_0004D8C0(0xf, entries[loadIndex].argument);
                loading = 0;
                loadIndex = 0;
            }
            break;
        case 0x39:
            if (func_000256C0(0x10, entries[loadIndex].argument)) {
                data_001EFFB0.func_00039D80(entries[loadIndex].values, entries[loadIndex].count);
                data_001FA05C.func_0004D8C0(0x10, 0);
                loading = 0;
                loadIndex = 0;
            }
            break;
        }
    }
    for (unsigned int i = 0; i < count; i++) {
        func_000585E0(entries, i);
    }
}
