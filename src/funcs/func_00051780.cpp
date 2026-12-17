/* sym: ??0Object_000BAC20@@QAE@PAUNode@@HIH@Z = 0x000BB1A0 */
extern "C" void *memset(void *destination, int value, unsigned int size);

struct Node;
struct Quad_0001DE00;
struct Vector3;
struct Item_0006F7B0;

struct Game {
    void func_000127C0(int index, unsigned int value);
    int func_000127E0(int index);
};

extern Game *data_0022FCE0;

// The sound bank lists (data_001EFFB0).
struct Object_00039BE0 {
    int func_00039D40(int *list, unsigned int count);
    int func_00039D10(unsigned int index);
    void func_00039D80(int *list, unsigned int count);
};

extern Object_00039BE0 data_001EFFB0;

// The 32 entries of the ring that object 0xd's value is looked up in.
extern unsigned int data_001F9808[32];

struct Object_0001DEF0 {
    Item_0006F7B0 *func_0006F7B0(const Quad_0001DE00 *quad, const Vector3 *position);
};

extern Object_0001DEF0 data_0020CC58;

struct Object_00014A80 {
    void func_00014960();
};

extern Object_00014A80 data_001EB938;

struct Object_0006A730 {
    void func_0006A730();
};

// The node class constructed by func_000BB1A0 (0xb0 bytes).
struct Object_000BAC20 {
    Object_000BAC20(Node *owner, int id, unsigned int flags, int value);

    char unknown_00[0xb0];
};

void *func_00025700(unsigned int kind, int area, int first, int second);
void func_000FEB30(unsigned int mask, int on);
void func_00024620(unsigned int channel, float time);

// A stage record (0x20 bytes): kind 2 with a negative value other than -1 names a sound bank (low byte).
struct Record_00051780 {
    int kind;
    int value;
    int *banks;
    unsigned int bankCount;
    int *sounds;
    unsigned int soundCount;
    char unknown_18[8];
};

// An entry of the stage's list at +0x64 (0x20 bytes): kind and value.
struct Entry_00051780 {
    int kind;
    int value;
    char unknown_08[0x18];
};

// A zone of the stage (0x40 bytes): its quad, then its position.
struct Zone_00051780 {
    char unknown_00[0x30];
    float position[3];
    char unknown_3c[4];
};

// The colours per stage (0x10 bytes each).
struct Colour_00051780 {
    int value[4];
};

extern Colour_00051780 data_001FA0E0[];

// The stage data func_00025700 gives for an area: the stage word, the record list (+0x34) and the counts of the
// tables the stage allocates.
struct Info_00051780 {
    int stage;
    char unknown_04[0x4];
    unsigned int mask;
    char unknown_0c[0xc];
    int music;
    char unknown_1c[0x4];
    int colour;
    char unknown_24[0x10];
    Record_00051780 *records;
    unsigned int recordCount;
    char unknown_3c[0xc];
    unsigned int count_48;
    char unknown_4c[0x14];
    unsigned int count_60;
    char unknown_64[0x4];
    unsigned int count_68;
    Zone_00051780 *zones;
    unsigned int zoneCount;
    char unknown_74[0x4];
    unsigned int count_78;
    char unknown_7c[0x4];
    unsigned int count_80;
    char unknown_84[0x4];
    unsigned int count_88;
    char unknown_8c[0x4];
    unsigned int count_90;
    char unknown_94[0x4];
    unsigned int count_98;
    char unknown_9c[0x4];
    unsigned int count_a0;
    char unknown_a4[0x4];
    unsigned int count_a8;
    char unknown_ac[0x4];
    unsigned int count_b0;
    char unknown_b4[0x4];
    unsigned int count_b8;
    char unknown_bc[0xc];
    unsigned int count_c8;
    char unknown_cc[0x4];
    unsigned int count_d0;
    char unknown_d4[0x4];
    unsigned int count_d8;
    char unknown_dc[0x1c];
    unsigned int count_f8;
    char unknown_fc[0x14];
    unsigned int count_110;
};

struct Object_0004ABA0 {
    char unknown_0000[0x48];
    int state;
    char unknown_004c[0xc];
    int area;
    int value_5c;
    char unknown_0060[0x4];
    Entry_00051780 *entries;
    unsigned int entryCount;
    char unknown_006c[0x8];
    Item_0006F7B0 **items;
    int *table_78;
    int *table_7c;
    int *table_80;
    int *table_84;
    int *table_88;
    int *table_8c;
    int *table_90;
    int *table_94;
    char unknown_0098[0x180];
    int *table_218;
    int *table_21c;
    int *table_220;
    int *table_224;
    int *table_228;
    int *table_22c;
    int *table_230;
    int *table_234;
    char unknown_0238[0xda4];
    int value_fdc;
    char unknown_0fe0[0x14];
    int colour[4];
    char unknown_1004[0x3c];
    Info_00051780 *info;
    int *table_1044;
    char unknown_1048[0x4];
    int stage;
    Object_0006A730 *tables;

    void func_0004C200();
    void func_0004C960();
    unsigned int func_0004D5F0(unsigned int *ids);
    int func_00051780(int restart);
};


// Rider from src/funcs/func_0004D5F0.cpp (same source file, Object_0004ABA0).
unsigned int Object_0004ABA0::func_0004D5F0(unsigned int *list)
{
    unsigned int count = 0;
    unsigned int current = data_0022FCE0->func_000127E0(0xd);
    unsigned int start;
    for (start = 0; start < 32; start++) {
        if (data_001F9808[start] == current)
            break;
    }
    unsigned int index = start - 1;
    unsigned int n;
    unsigned int j;
    for (n = 0; n < 5; n++) {
        do {
            index = (index + 1) & 0x1f;
        } while (!data_001EFFB0.func_00039D10(data_001F9808[index]));
        for (j = 0; j < count; j++) {
            if (list[j] == data_001F9808[index])
                break;
        }
        if (j == count)
            list[count++] = data_001F9808[index];
    }
    index = start;
    for (n = 0; n < 4; n++) {
        do {
            index = (index - 1) & 0x1f;
        } while (!data_001EFFB0.func_00039D10(data_001F9808[index]));
        for (j = 0; j < count; j++) {
            if (list[j] == data_001F9808[index])
                break;
        }
        if (j == count)
            list[count++] = data_001F9808[index];
    }
    return count;
}

// Starts (restart != 0) or carries on loading the stage: on a start, loads the stage data for the area at +0x58
// (func_00025700, kept at +0x1040; its first word at +0x104c, the kind-3 block at +0x1050) and copies its records
// into the entry list at +0x64 (records of kind 2 with value -1 become one entry per id func_0004D5F0 gives; the
// sound banks of each record must be loaded), then sets the state at +0x48 to 2. In state 2 the stage goes to 3:
// allocates and clears its tables from the counts of the stage data, makes the items of the quads at +0x6c, starts
// the music, creates the Object_000BAC20 0xeb and takes the stage colour. Returns the state.
int Object_0004ABA0::func_00051780(int restart)
{
    if (restart) {
        info = (Info_00051780 *)func_00025700(0, area, 0, 0);
        stage = info->stage;
        tables = (Object_0006A730 *)func_00025700(3, info->stage, 0, 0);
        entries = (Entry_00051780 *)operator new((info->recordCount + 9) * 0x20);
        entryCount = 0;
        for (unsigned int i = 0; i < info->recordCount; i++) {
            if (!data_001EFFB0.func_00039D40(info->records[i].banks, info->records[i].bankCount)) {
                continue;
            }
            Record_00051780 *first = &info->records[i];
            if (first->kind == 2 && (first->value & 0x80000000) && first->value != -1) {
                int loaded = data_001EFFB0.func_00039D10(first->value & 0xff);
                if (!loaded) {
                    continue;
                }
            }
            int kind = info->records[i].kind;
            if (kind == 2 && info->records[i].value == -1) {
                unsigned int ids[9];
                unsigned int count = func_0004D5F0(ids);
                for (unsigned int j = 0; j < count; j++) {
                    entries[entryCount].kind = 2;
                    entries[entryCount].value = ids[j];
                    entryCount++;
                }
            } else {
                entries[entryCount].kind = kind;
                entries[entryCount].value = info->records[i].value & 0xffff;
                entryCount++;
            }
            data_001EFFB0.func_00039D80(info->records[i].sounds, info->records[i].soundCount);
        }
        state = 2;
    }
    if (state == 2) {
        state = 3;
        value_5c = 0xe;
        func_0004C960();
        func_000FEB30(~info->mask, 0);
        func_000FEB30(info->mask, 1);
        if (info->zoneCount > 0) {
            items = (Item_0006F7B0 **)operator new(info->zoneCount * 4);
            memset(items, 0, info->zoneCount * 4);
            for (unsigned int i = 0; i < info->zoneCount; i++) {
                items[i] = data_0020CC58.func_0006F7B0((Quad_0001DE00 *)&info->zones[i], (Vector3 *)info->zones[i].position);
            }
        }
        if (info->count_68 > 0) {
            table_78 = (int *)operator new(info->count_68 * 4);
            memset(table_78, 0, info->count_68 * 4);
        }
        if (info->count_80 > 0) {
            table_7c = (int *)operator new(info->count_80 * 4);
            memset(table_7c, 0, info->count_80 * 4);
        }
        if (info->count_c8 > 0) {
            table_80 = (int *)operator new(info->count_c8 * 4);
            memset(table_80, 0, info->count_c8 * 4);
        }
        if (info->count_d0 > 0) {
            table_84 = (int *)operator new(info->count_d0 * 4);
            memset(table_84, 0, info->count_d0 * 4);
        }
        if (info->count_d8 > 0) {
            table_88 = (int *)operator new(info->count_d8 * 4);
            memset(table_88, 0, info->count_d8 * 4);
        }
        if (info->count_f8 > 0) {
            table_8c = (int *)operator new(info->count_f8 * 4);
            memset(table_8c, 0, info->count_f8 * 4);
        }
        if (info->count_78 > 0) {
            table_90 = (int *)operator new(info->count_78 * 4);
            memset(table_90, 0, info->count_78 * 4);
        }
        if (info->count_b8) {
            table_94 = (int *)operator new(info->count_b8 * 4);
            memset(table_94, 0, info->count_b8 * 4);
        }
        if (info->count_60) {
            table_218 = (int *)operator new(info->count_60 * 8);
            memset(table_218, 0, info->count_60 * 8);
        }
        if (info->count_90) {
            table_21c = (int *)operator new(info->count_90 * 8);
            memset(table_21c, 0, info->count_90 * 8);
        }
        if (info->count_98) {
            table_220 = (int *)operator new(info->count_98 * 8);
            memset(table_220, 0, info->count_98 * 8);
        }
        if (info->count_88) {
            table_224 = (int *)operator new(info->count_88 * 4);
            memset(table_224, 0, info->count_88 * 4);
        }
        if (info->count_b0) {
            table_228 = (int *)operator new(info->count_b0 * 4);
            memset(table_228, 0, info->count_b0 * 4);
        }
        if (info->count_48) {
            table_22c = (int *)operator new(info->count_48 * 4);
            memset(table_22c, 0, info->count_48 * 4);
        }
        if (info->count_a8) {
            table_1044 = (int *)operator new(info->count_a8 * 4);
            memset(table_1044, 0, info->count_a8 * 4);
        }
        if (info->count_a0) {
            table_230 = (int *)operator new(info->count_a0 * 4);
            memset(table_230, 0, info->count_a0 * 4);
        }
        if (info->count_110) {
            table_234 = (int *)operator new(info->count_110 * 4);
            memset(table_234, 0, info->count_110 * 4);
        }
        data_0022FCE0->func_000127C0(0x19f, info->music);
        data_0022FCE0->func_000127C0(0x19b, 0);
        tables->func_0006A730();
        data_001EB938.func_00014960();
        new Object_000BAC20((Node *)this, 0xeb, 0, -1);
        for (int k = 0; k < 4; k++) {
            colour[k] = data_001FA0E0[info->colour].value[k];
        }
        value_fdc = 0;
        func_0004C200();
        func_00024620(0, 1.0f / 60.0f);
        data_0022FCE0->func_000127C0(10, 0);
    }
    return state;
}
