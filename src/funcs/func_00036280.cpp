/* sym: ??0Object_0006A720@@QAE@PAX@Z = 0x0006AF00 */
int __stdcall func_00145A5D(void *address, unsigned long size, unsigned long type);
int func_00145CCB(char *buffer, const char *format, ...);

extern char data_001C78EF[];

struct Pack_0006A300;

// A stage's motion and model data (0xc4c bytes, constructor 0x6AF00).
struct Info_00036280 {
    char unknown_00[0x1c];
    unsigned int first;
    unsigned int last;
};

struct Object_0006A720 {
    Object_0006A720(void *file);

    void func_0006A300(Pack_0006A300 *pack);
    void func_0006A3C0(void *data);
    void func_0006B390(unsigned int index, void *data);

    char unknown_000[0xc48];
    Info_00036280 *info;
};

// A loaded stage (from +0x1cc of object 7): its key, its data object, its .bin file and its links in the list at
// +0x1c4 of object 7.
struct Stage_00036280 {
    unsigned int key;
    Object_0006A720 *target;
    void *file;
    Stage_00036280 **link;
    Stage_00036280 *next;
};

// Object 7.
struct Object_000265A0 {
    char unknown_0000[0x1c8];
    Stage_00036280 **tail;
    Stage_00036280 *stage;
    int state;
    unsigned int key;
    void *data;
    unsigned int index;
    unsigned int count;

    int func_00025400();
    int func_00025DD0(const char *path, void **data);
    void func_00036210(char *path, const char *suffix);
    int func_00036280();
};

// Loads the stage at +0x1cc a step at a time (+0x1d0): its .bin (into the stage, then its data object, 0xc4c bytes),
// its t.bin (func_0006A300) and t.dat (func_0006A3C0, then freed), then the files "<stage path>NN.dat" from the
// data's first to its last index (func_0006B390, each freed); then appends the stage with the key at +0x1d4 to the
// list whose tail is at +0x1c8. Returns 1 once done, else 0.
int Object_000265A0::func_00036280()
{
    char path[0x104];
    switch (state) {
    case 0:
        func_00036210(path, ".bin");
        if (!func_00025DD0(path, &stage->file))
            break;
        state = 1;
    case 1:
        if (!func_00025400())
            break;
        stage->target = new Object_0006A720(stage->file);
        state = 2;
    case 2:
        func_00036210(path, "t.bin");
        if (!func_00025DD0(path, &data))
            break;
        state = 3;
    case 3:
        if (!func_00025400())
            break;
        stage->target->func_0006A300((Pack_0006A300 *)data);
        data = 0;
        state = 4;
    case 4:
        func_00036210(path, "t.dat");
        if (!func_00025DD0(path, &data))
            break;
        state = 5;
    case 5:
        if (!func_00025400())
            break;
        stage->target->func_0006A3C0(data);
        func_00145A5D(data, 0, 0x8000);
        data = 0;
        state = 6;
        index = stage->target->info->first;
        count = stage->target->info->last;
    case 6:
        if (index < count) {
            func_00036210(path, data_001C78EF);
            func_00145CCB(path, "%s%02d.dat", path, index);
            if (!func_00025DD0(path, &data))
                break;
            state = 7;
        } else {
            stage->link = tail;
            *tail = stage;
            tail = &stage->next;
            stage->key = key;
            stage = 0;
            state = 8;
            return 1;
        }
    case 7:
        if (!func_00025400())
            break;
        stage->target->func_0006B390(index, data);
        func_00145A5D(data, 0, 0x8000);
        data = 0;
        index++;
        state = 6;
        break;
    case 8:
        return 1;
    }
    return 0;
}
