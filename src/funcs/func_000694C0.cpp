/* sym: ??0Object_000694A0@@QAE@XZ = 0x000694C0 */
extern "C" void *memset(void *destination, int value, unsigned int size);
void *operator new(unsigned int size);
void *__stdcall func_00145A2F(void *address, unsigned long size, unsigned long type, unsigned long protect);

// One of the 95 entries of the table at 0x1FBCC0 (0x1c bytes): hidden when +0x0 is set, a value at +0x14 and its own
// index at +0x18.
struct Entry_000694C0 {
    int hidden;
    char unknown_04[0x10];
    int value;
    int index;
};

extern Entry_000694C0 data_001FBCC0[95];

// The table's working copy (the global at 0x251F5C, destructor 0x694A0).
struct Object_000694A0 {
    int *values;
    unsigned int size;
    int unknown_08;
    int unknown_0c;
    int count;
    Entry_000694C0 **shown;
    int *runs;

    Object_000694A0();
    ~Object_000694A0();
};

// Copies the 95 values of the table at 0x1FBCC0 into a cleared block (func_00145A2F), numbers the entries, counts the
// shown ones and lists them (operator new), and for each shown entry after the first records how many entries the
// previous one spans (the last run goes in the final slot).
Object_000694A0::Object_000694A0()
{
    size = 95 * sizeof(int);
    values = (int *)func_00145A2F(0, size, 0x3000, 4);
    memset(values, 0, size);
    unsigned int i;
    for (i = 0; i < 95; i++) {
        values[i] = data_001FBCC0[i].value;
    }
    int total = 0;
    for (i = 0; i < 95; i++) {
        if (!data_001FBCC0[i].hidden) {
            total++;
        }
        data_001FBCC0[i].index = i;
    }
    count = total;
    shown = (Entry_000694C0 **)operator new(total * sizeof(Entry_000694C0 *));
    runs = (int *)operator new(total * sizeof(int));
    int n = 0;
    for (i = 0; i < 95; i++) {
        if (!data_001FBCC0[i].hidden) {
            shown[n++] = &data_001FBCC0[i];
        }
    }
    int run = 0;
    n = 0;
    for (i = 0; i < 95; i++) {
        if (!data_001FBCC0[i].hidden && i != 0) {
            runs[n] = run;
            run = 0;
            n++;
        }
        run++;
    }
    runs[n] = run;
    unknown_08 = 0;
    unknown_0c = 0;
}
